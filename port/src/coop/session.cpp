// Two games played together: finding the other player, where each of them is,
// and passing on what happens. See docs/COOP.md.
#include "coop.h"
#include "coop.hpp"
#include "chat.hpp"
#include "messages.hpp"
#include "network.hpp"
#include "objects.hpp"
#include "player.hpp"
#include "world.hpp"
#include "game.h"
#include "savestate.h"
#include "../native/data/named.hpp"
#include "../native/level/wario/transitions.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>
#include <thread>

namespace wl3::coop {

namespace {

using Clock = std::chrono::steady_clock;
using namespace std::chrono_literals;

constexpr auto RETRY_AFTER = 1s;
constexpr auto SILENT_AFTER = 1s; // their game's standing still (its window's being moved, say)
constexpr auto LOST_AFTER = 15s;
constexpr size_t LONGEST_BACKLOG = 0x400000;
constexpr uint8_t PLAY = 3, ON_MAP = 11, MAP_ON_LEVEL = 5; // sub-states, and the map's step

// Where a player is
struct Place {
	enum Kind : uint8_t { NOWHERE, IN_LEVEL, ON_THE_MAP };
	uint8_t kind = NOWHERE;
	uint8_t number = 0; // the level, or the map's side
	uint32_t room = 0; // which part of the level, whichever way they came in
	bool playing = false; // in a level, and its objects are moving

	bool in_level(uint8_t level) const { return kind == IN_LEVEL && number == level; }
	bool same_level(const Place &other) const { return kind == IN_LEVEL && other.in_level(number); }
	bool same_room(const Place &other) const { return same_level(other) && room == other.room; }
	bool can_see(const Place &other) const { return kind != NOWHERE && kind == other.kind && number == other.number; }
};

// A room has a number for each of the ways in, but they all have the same
// edges, and the same kinds of objects
uint32_t room_of(GB *gb)
{
	const uint8_t level = state::Progress(gb).level(), number = state::Room(gb).level_room_id();
	const uint16_t rooms = RomPtr(gb, rom::LEVEL_HEADERS.bank, static_cast<uint16_t>(rom::LEVEL_HEADERS.addr + level * 2)).word();
	const uint8_t bank = level < THE_GRASSLANDS_NIGHT_1 ? 0x30 : 0x31;
	const uint16_t header = RomPtr(gb, bank, static_cast<uint16_t>(rooms + static_cast<uint8_t>(number * 2))).word();
	if (rooms >> 8 == 0xff || header >> 8 == 0xff)
		return number; // (there's none)
	const RomPtr room(gb, bank, header);
	return 1u << 24 | static_cast<uint32_t>(room[1] << 16 | room[2] << 8 | room[4]);
}

class Session {
public:
	bool host(int port);
	bool join(const std::string &address);
	void stop();
	void go_to_partner() { wants_to_go_ = together_; }
	void play_in_step(int lag)
	{
		in_step_ = true;
		lag_ = static_cast<uint32_t>(lag);
	}
	bool active() const { return listener_ || joining_; }
	bool together() const { return together_; }
	const char *status();
	void say(const std::string &text);
	Chat &chat() { return chat_; }

	void frame(GB *gb);

	void level_loaded(GB *gb);
	uint8_t agree_on_level(GB *gb, uint8_t level) const;
	void objects_cleared(GB *gb);
	bool keep_objects(GB *gb);
	bool hand_over_battle() { return together_ && objects_.hand_over(); }
	bool is_partners(GB *gb, int slot) const { return together_ && objects_.is_partners(gb, slot); }
	std::optional<PartnerWario> partner_wario(GB *gb) const;
	bool partner_has(uint16_t spot) const { return together_ && objects_.partner_has(spot); }
	void drew(int first, int end, int x, int y, std::optional<OwnPicture::Anchor> wario)
	{
		if (together_)
			own_picture_.drawn(first, end, x, y, wario);
	}
	const PlayerPicture *partner_picture() const { return partner_shown_ ? &partner_picture_.picture() : nullptr; }
	bool in_second_colours(int sprite) const { return together_ && joining_ && own_picture_.has_sprite(sprite); }
	bool is_second() const { return joining_; }

private:
	// -- Finding each other --
	void find_partner();
	void greet();
	void answer(Reader &message);
	void welcomed(Reader &message);
	void begin(GB *gb);
	void lose(const char *why, GB *gb);

	// -- The messages --
	void receive(GB *gb);
	void handle(GB *gb, const Bytes &bytes);
	void take_frame(GB *gb, Reader &message);
	void send_frame(GB *gb);
	void send_level(GB *gb);
	void take_level(GB *gb, Reader &message);
	void send_state(GB *gb);
	void take_state(GB *gb, Reader &message);

	// -- The game --
	void look_where(GB *gb);
	bool is_in_game(GB *gb) const;
	bool can_be_copied(GB *gb) const;
	void look_for_the_end(GB *gb);
	void share_musical_coins(GB *gb);
	void end_level(GB *gb);
	void show_new_treasure(GB *gb);
	void apply(GB *gb);

	std::unique_ptr<Listener> listener_;
	std::unique_ptr<Connection> partner_;
	bool joining_ = false, in_step_ = false;
	uint32_t lag_ = 0; // frames, in step
	std::string address_;
	int port_ = COOP_DEFAULT_PORT;
	Clock::time_point retry_at_{}, heard_at_{};
	bool greeted_ = false;
	std::string trouble_, status_;

	bool together_ = false; // both games are the same one
	bool waiting_for_state_ = false; // joining
	bool owes_state_ = false; // the other player's waiting for it
	bool wants_to_go_ = false;
	uint32_t frames_ = 0, their_frames_ = 0;

	Place here_, there_;
	PartnerWario their_wario_{};
	bool level_known_ = false; // the level's map is loaded
	uint8_t level_ = 0;
	bool was_in_level_ = false; // in the last frame
	uint8_t their_end_ = 0; // how it ended for the other player
	uint8_t musical_coins_ = 0;
	uint8_t their_switch_ = 0;
	int new_treasure_ = 0; // to be shown on the map

	World world_;
	bool in_game_ = false;
	Objects objects_;
	OwnPicture own_picture_;
	PartnerPicture partner_picture_;
	Chat chat_;
	bool partner_shown_ = false;
};

Session session;

// ---- Finding each other ----

bool Session::host(int port)
{
	listener_ = Listener::on(port);
	port_ = port;
	return listener_ != nullptr;
}

bool Session::join(const std::string &address)
{
	const size_t colon = address.rfind(':');
	address_ = address.substr(0, colon);
	if (colon != std::string::npos)
		port_ = std::atoi(address.c_str() + colon + 1);
	joining_ = !address_.empty() && port_ > 0 && port_ < 0x10000;
	return joining_;
}

void Session::stop()
{
	if (partner_) {
		partner_->send(Writer(GOODBYE));
		partner_->update();
	}
	partner_.reset();
	listener_.reset();
	joining_ = together_ = partner_shown_ = false;
}

void Session::find_partner()
{
	if (listener_) {
		while (auto other = listener_->accept()) {
			if (partner_) { // there are only two
				other->send(Writer(WELCOME).u8(FULL));
				other->update();
				continue;
			}
			partner_ = std::move(other);
			greeted_ = false;
			heard_at_ = Clock::now();
		}
		return;
	}
	if (partner_ || Clock::now() < retry_at_)
		return;
	retry_at_ = Clock::now() + RETRY_AFTER;
	partner_ = Connection::to(address_, port_);
	greeted_ = false;
	heard_at_ = Clock::now();
}

// Joining: says who this is, once
void Session::greet()
{
	if (!joining_ || !partner_->connected() || greeted_ || waiting_for_state_)
		return;
	waiting_for_state_ = true;
	partner_->send(Writer(HELLO).u32(MAGIC).u16(VERSION).u32(WL3_ROM_CRC32));
}

// Host: whoever's come in says who they are
void Session::answer(Reader &message)
{
	const uint32_t magic = message.u32();
	const uint16_t version = message.u16();
	const uint32_t rom = message.u32();
	if (!message.ok() || magic != MAGIC) {
		partner_.reset();
		return;
	}
	const bool fits = version == VERSION && rom == WL3_ROM_CRC32;
	partner_->send(Writer(WELCOME).u8(fits ? COME_IN : OTHER_VERSION));
	if (!fits) {
		partner_->update();
		partner_.reset();
		trouble_ = "the other player has another version";
		return;
	}
	greeted_ = owes_state_ = true;
}

void Session::welcomed(Reader &message)
{
	const uint8_t answer = message.u8();
	if (answer == COME_IN && message.ok()) {
		greeted_ = waiting_for_state_ = true;
		return;
	}
	trouble_ = answer == FULL ? "two are playing there already" : "the host has another version";
	partner_.reset();
}

// Both games are the same from here on
void Session::begin(GB *gb)
{
	together_ = true;
	trouble_.clear();
	frames_ = their_frames_ = 0;
	there_ = {};
	their_end_ = 0;
	objects_.start(!joining_);
	own_picture_.start();
	partner_picture_.start();
	world_ = {};
	in_game_ = is_in_game(gb);
	if (in_game_)
		world_.enter_game(gb);
	look_where(gb);
	if (level_known_)
		world_.enter_level(gb);
	musical_coins_ = state::Progress(gb).num_musical_coins();
}

void Session::lose(const char *why, GB *gb)
{
	if (together_ && level_known_)
		objects_.partner_left(gb);
	if (together_)
		in_step_ = false;
	partner_.reset();
	together_ = greeted_ = owes_state_ = waiting_for_state_ = wants_to_go_ = partner_shown_ = false;
	there_ = {};
	trouble_ = why;
	retry_at_ = Clock::now() + RETRY_AFTER;
}

const char *Session::status()
{
	if (!active())
		return "";
	if (together_) {
		status_ = here_.can_see(there_) ? "co-op" : "co-op, F8: go to the other player";
	} else {
		status_ = listener_ ? "co-op, waiting for the other player on port " + std::to_string(port_)
			: "co-op, looking for " + address_ + " port " + std::to_string(port_);
		if (!trouble_.empty())
			status_ += " (" + trouble_ + ")";
	}
	return status_.c_str();
}

// It's for wherever they are, so it's no part of the game's frames
void Session::say(const std::string &utf8)
{
	const std::string text = Chat::readable(utf8);
	if (text.find_first_not_of(' ') == std::string::npos)
		return;
	if (!together_) {
		chat_.add(Chat::NOTICE, "(not sent: the other player's gone)");
		return;
	}
	Writer message(CHAT);
	for (const char c : text)
		message.u8(static_cast<uint8_t>(c));
	partner_->send(message);
	chat_.add(joining_ ? Chat::GUEST : Chat::HOST, text);
}

// ---- The messages ----

void Session::receive(GB *gb)
{
	Bytes bytes;
	for (;;) {
		// In step, their frame has to be here, and nothing later
		if (in_step_ && together_ && their_frames_ + lag_ >= frames_)
			return;
		if (partner_ && partner_->next(bytes)) {
			heard_at_ = Clock::now();
			if (bytes.empty())
				lose("that isn't the game", gb);
			else
				handle(gb, bytes);
			continue;
		}
		if (in_step_) {
			find_partner();
			if (partner_) {
				if (!partner_->connected() || !greeted_) {
					if (!partner_->update()) {
						lose("", gb);
						continue;
					}
					greet();
				}
				if (owes_state_ && greeted_)
					return; // it's for this game to go on, until it can be copied
				partner_->wait(20);
				if (!partner_->update()) {
					lose("the other player's gone", gb);
					return;
				}
			}
			else
				std::this_thread::sleep_for(5ms);
			continue;
		}
		return;
	}
}

void Session::handle(GB *gb, const Bytes &bytes)
{
	Reader message(bytes);
	const uint8_t type = message.u8();
	if (!greeted_) {
		if (type == HELLO && listener_)
			answer(message);
		else if (type == WELCOME && joining_)
			welcomed(message);
		return;
	}
	switch (type) {
	case STATE: take_state(gb, message); return;
	case GOODBYE: lose("the other player's gone", gb); return;
	}
	if (!together_)
		return;
	switch (type) {
	case FRAME: take_frame(gb, message); return;
	case TILES: partner_picture_.take_tiles(message); return;
	case BLOCKS:
		if (level_known_)
			world_.take_blocks(message, level_);
		return;
	case ASK_FOR_LEVEL:
		if (level_known_ && message.u8() == level_)
			send_level(gb);
		return;
	case LEVEL: take_level(gb, message); return;
	case COINS: world_.take_coins(gb, static_cast<int16_t>(message.u16()), in_game_); return;
	case MUSICAL_COINS:
		if (level_known_ && message.u8() == level_) {
			uint8_t &coins = state::Progress(gb).num_musical_coins();
			coins = musical_coins_ = static_cast<uint8_t>(std::min(coins + message.u8(), NUM_LEVEL_MUSICAL_COINS));
		}
		return;
	case PROGRESS: world_.take_progress(message); return;
	case OBJECT_ENDED:
		if (level_known_ && message.u8() == level_)
			objects_.take_end(gb, message);
		return;
	case OBJECT_TOUCHED:
		if (here_.playing)
			objects_.take_touch(gb, message);
		return;
	case LEVEL_ENDED:
		if (level_known_ && message.u8() == level_)
			their_end_ = message.u8();
		return;
	case ASK_TO_COME: owes_state_ = true; return;
	case CHAT: {
		std::string text(std::min<size_t>(message.left(), 4 * Chat::LONGEST), ' ');
		for (char &c : text)
			c = static_cast<char>(message.u8());
		chat_.add(joining_ ? Chat::HOST : Chat::GUEST, Chat::readable(text));
		return;
	}
	case BATTLE_RESTARTS:
		if (level_known_ && message.u8() == level_ && message.u32() == here_.room)
			objects_.clear_lost_battle(gb);
		return;
	}
}

// Where they are, what's the level's for both, their picture, their objects
void Session::send_frame(GB *gb)
{
	const state::Progress progress(gb);
	const state::Bosses bosses(gb);
	const state::Wario wario(gb);
	Writer frame(FRAME);
	frame.u8(here_.kind).u8(here_.number).u32(here_.room).u8(here_.playing);
	frame.u16(wario.x()).u16(wario.y()).u8(wario.transformation());
	frame.u8(progress.key_and_treasure_flags()).u8(progress.is_minigame_cleared()).u8(bosses.switch_state());
	own_picture_.write(*partner_, frame);
	objects_.write(frame);
	partner_->send(frame);
	++frames_;
}

void Session::take_frame(GB *gb, Reader &message)
{
	++their_frames_;
	const Place before = there_;
	there_.kind = message.u8();
	there_.number = message.u8();
	there_.room = message.u32();
	there_.playing = message.u8();
	their_wario_.x = message.u16();
	their_wario_.y = message.u16();
	their_wario_.transformation = message.u8();
	const uint8_t keys = message.u8(), minigame = message.u8(), blocks_switch = message.u8();
	const bool same_level = level_known_ && there_.in_level(level_);
	if (level_known_ && before.in_level(level_) && !same_level)
		objects_.partner_left(gb);
	if (same_level) {
		const state::Progress progress(gb);
		progress.key_and_treasure_flags() |= keys;
		progress.is_minigame_cleared() |= minigame;
		if (before.in_level(level_) && blocks_switch != their_switch_)
			state::Bosses(gb).switch_state() = blocks_switch;
	}
	their_switch_ = blocks_switch;
	partner_picture_.read(message);
	objects_.read(message, same_level, here_.same_room(there_));
}

void Session::send_level(GB *gb)
{
	Writer message(LEVEL);
	message.u8(level_).u8(state::Progress(gb).num_musical_coins());
	world_.write_map(gb, message);
	partner_->send(message);
}

void Session::take_level(GB *gb, Reader &message)
{
	if (!level_known_ || message.u8() != level_)
		return;
	musical_coins_ = std::min<uint8_t>(message.u8(), NUM_LEVEL_MUSICAL_COINS);
	state::Progress(gb).num_musical_coins() = musical_coins_;
	world_.read_map(gb, message);
	objects_.adopt_map(gb);
}

// ---- A copy of the game ----

// Whether there's a save being played, with its coins and treasures
bool Session::is_in_game(GB *gb) const
{
	switch (state::Game(gb).state()) {
	case ST_TITLE:
	case ST_LANGUAGE_SELECTION:
	case ST_CREDITS:
	case ST_GB_INCOMPATIBLE: return false;
	case ST_ACTION_HELP: return !(state::Progress(gb).power_up_level() & ACTION_HELP_TITLE_SCREEN);
	}
	return true;
}

// Whether the game's somewhere another player can go on from
bool Session::can_be_copied(GB *gb) const
{
	const state::Game game(gb);
	switch (game.state()) {
	case ST_TITLE: return true;
	case ST_LEVEL:
		return game.sub_state() == PLAY && !state::Progress(gb).level_end_screen() && !state::Room(gb).is_floor_transition()
			&& !state::Room(gb).transition_param();
	case ST_OVERWORLD: return game.sub_state() == ON_MAP && state::Map(gb).scene_step() == MAP_ON_LEVEL;
	}
	return false;
}

void Session::send_state(GB *gb)
{
	Writer message(STATE);
	objects_.write_slots(message);
	size_t size;
	uint8_t *state = savestate_save(gb, &size);
	message.raw(state, size);
	std::free(state);
	partner_->send(message);
}

void Session::take_state(GB *gb, Reader &message)
{
	const bool moving = together_;
	if (!waiting_for_state_)
		return;
	const Reader slots = message;
	for (int n = 0; n < NUM_OBJECTS; n++)
		message.u16(), message.u32(); // (theirs' slots, read once the state's in)
	message.u8(), message.u16();
	Bytes state(message.left());
	message.raw(state.data(), state.size());

	size_t size;
	uint8_t *before = savestate_save(gb, &size);
	const auto frame_count = gb->frame_count;
	const auto joypad = gb->joypad;
	static uint8_t sram[2][0x2000]; // the player's own save, if they had one
	std::memcpy(sram[0], gb->sram[0], sizeof(sram[0]));
	std::memcpy(sram[1], gb->sram[3], sizeof(sram[1]));
	if (!savestate_load(gb, state.data(), state.size()) || !game_can_play(gb)) {
		savestate_load(gb, before, size);
		std::free(before);
		lose("their game can't be read", gb);
		return;
	}
	std::free(before);
	gb->frame_count = frame_count;
	gb->joypad = joypad;
	if (moving) {
		if (level_known_)
			objects_.leave(level_, *partner_);
		std::memcpy(gb->sram[0], sram[0], sizeof(sram[0]));
		std::memcpy(gb->sram[3], sram[1], sizeof(sram[1]));
	}
	gb->sram_dirty = true;

	level_ = state::Progress(gb).level();
	level_known_ = state::Game(gb).state() == ST_LEVEL;
	if (!moving)
		begin(gb);
	waiting_for_state_ = wants_to_go_ = false;
	look_where(gb);
	world_.enter_level(gb);
	musical_coins_ = state::Progress(gb).num_musical_coins();
	Reader again = slots;
	objects_.read_slots(gb, again);
	// What the other player's carrying stays in their hands
	const state::Wario wario(gb);
	if (level_known_ && wario.grab_state()) {
		wario.grab_state() = GRAB_NONE;
		level::wario::go(gb, level::wario::FALL);
	}
	if (moving)
		world_.enter_game(gb);
}

// ---- The game ----

void Session::look_where(GB *gb)
{
	const state::Game game(gb);
	switch (game.state()) {
	case ST_LEVEL:
		if (!level_known_ && game.sub_state() >= PLAY) { // in a state that was loaded
			level_known_ = true;
			level_ = state::Progress(gb).level();
			if (together_)
				world_.enter_level(gb);
		}
		break;
	case ST_PAUSE_MENU:
	case ST_COLLECT_KEY:
	case ST_GOLF:
	case ST_ACTION_HELP:
		break;
	default:
		if (level_known_)
			objects_.clear();
		level_known_ = false;
		their_end_ = 0;
	}
	here_ = {};
	if (level_known_) {
		here_.kind = Place::IN_LEVEL;
		here_.number = level_;
		here_.room = room_of(gb);
		here_.playing = game.state() == ST_LEVEL && (game.sub_state() == PLAY || game.sub_state() == SST_LEVEL_MULTI_BLOCK);
	} else if (game.state() == ST_OVERWORLD) {
		here_.kind = Place::ON_THE_MAP;
		here_.number = state::MapPath(gb).cur_map_side();
	}
}

// The level that ends with a treasure ends for both; and the battle against
// the Hidden Figure, won or lost
void Session::look_for_the_end(GB *gb)
{
	const state::Game game(gb);
	if (game.state() == ST_LEVEL && level_known_) {
		was_in_level_ = true;
		return;
	}
	// (the Hidden Figure's ends in the frame that says how)
	const uint8_t end = state::Progress(gb).level_end_screen() & 0x7f;
	if (was_in_level_ && (game.state() == ST_CLEAR || game.state() == ST_EPILOGUE) && end && end != LVLEND_NO_TREASURE)
		partner_->send(Writer(LEVEL_ENDED).u8(level_).u8(end));
	was_in_level_ = false;
}

void Session::end_level(GB *gb)
{
	const state::Progress progress(gb);
	if (!their_end_ || state::Game(gb).sub_state() != PLAY || progress.level_end_screen())
		return;
	if (their_end_ >= LVLEND_GREY_TREASURE && their_end_ <= LVLEND_BLUE_TREASURE)
		progress.key_and_treasure_flags() |= static_cast<uint8_t>(1 << (GREY_TREASURE_F + their_end_ - LVLEND_GREY_TREASURE));
	if (their_end_ <= LVLEND_EPILOGUE)
		progress.level_end_screen() = their_end_;
	their_end_ = 0;
}

void Session::share_musical_coins(GB *gb)
{
	const uint8_t coins = state::Progress(gb).num_musical_coins();
	if (coins > musical_coins_)
		partner_->send(Writer(MUSICAL_COINS).u8(level_).u8(coins - musical_coins_));
	musical_coins_ = coins;
}

// One the other player found while this one's on the map: what it opens is
// shown here too, as if it were this player's
void Session::show_new_treasure(GB *gb)
{
	if (!new_treasure_)
		return;
	const state::Game game(gb);
	if (game.state() != ST_OVERWORLD) {
		new_treasure_ = 0; // the map will have it
		return;
	}
	if (game.sub_state() != ON_MAP || state::Map(gb).scene_step() != MAP_ON_LEVEL || state::MapBars(gb).ow_bars_state())
		return;
	game.transition_param() = static_cast<uint8_t>(new_treasure_);
	game.sub_state() = 0;
	new_treasure_ = 0;
}

void Session::apply(GB *gb)
{
	const state::Game game(gb);
	if (here_.playing) {
		world_.apply_blocks(gb);
		const bool silent = !in_step_ && Clock::now() - heard_at_ > SILENT_AFTER;
		objects_.apply(gb, here_.same_room(there_), there_.playing && !silent);
		end_level(gb);
	}
	switch (game.state()) {
	case ST_LEVEL:
	case ST_PAUSE_MENU:
	case ST_OVERWORLD:
		if (const int found = world_.apply_progress(gb))
			new_treasure_ = found;
		break;
	}
	show_new_treasure(gb);
	partner_shown_ = own_picture_.shown() && here_.can_see(there_);
	if (partner_shown_)
		partner_picture_.place(own_picture_.screen_x(), own_picture_.screen_y());
}

// ---- A frame ----

void Session::frame(GB *gb)
{
	if (!active())
		return;
	const Place before = here_;
	look_where(gb);
	if (!here_.can_see(before))
		own_picture_.clear();
	own_picture_.look(gb);
	if (together_) {
		if (level_known_) {
			objects_.look(gb, level_, here_.playing, partner_.get());
			world_.collect_blocks(gb, level_, *partner_);
			share_musical_coins(gb);
		}
		look_for_the_end(gb);
		const bool in_game = is_in_game(gb);
		if (in_game && !in_game_)
			world_.enter_game(gb);
		if (in_game)
			world_.collect_progress(gb, *partner_, !in_game_);
		in_game_ = in_game;
		if (wants_to_go_ && !waiting_for_state_) {
			partner_->send(Writer(ASK_TO_COME));
			waiting_for_state_ = true;
		}
		send_frame(gb);
	}

	find_partner();
	if (partner_) {
		const bool was = partner_->connected();
		if (!partner_->update())
			lose(was ? "the other player's gone" : "", gb);
		else if (((together_ || !greeted_) && Clock::now() - heard_at_ > LOST_AFTER) || partner_->backlog() > LONGEST_BACKLOG)
			lose("lost the other player", gb);
		else
			greet();
	}
	receive(gb);
	if (!partner_)
		return;
	if (owes_state_ && can_be_copied(gb)) {
		if (!together_)
			begin(gb);
		if (level_known_) // (each object has its number)
			objects_.look(gb, level_, here_.playing, partner_.get());
		owes_state_ = false;
		send_state(gb);
	}
	if (together_)
		apply(gb);
	if (partner_)
		partner_->update();
}

// ---- What the game asks ----

void Session::level_loaded(GB *gb)
{
	const uint8_t level = state::Progress(gb).level();
	const bool again = level_known_ && level_ == level && state::Game(gb).state() == ST_LEVEL
		&& state::Save(gb).restored_save_copies() & 0x3c; // back from a golf game: it's as it was
	level_ = level;
	level_known_ = true;
	if (again || !together_)
		return;
	objects_.clear();
	world_.enter_level(gb);
	was_in_level_ = false;
	their_end_ = 0;
	musical_coins_ = state::Progress(gb).num_musical_coins();
	if (there_.in_level(level) && partner_)
		partner_->send(Writer(ASK_FOR_LEVEL).u8(level));
}

uint8_t Session::agree_on_level(GB *gb, uint8_t level) const
{
	(void)gb;
	const bool same_place = there_.kind == Place::IN_LEVEL && there_.number / 8 == level / 8 && level < NUM_LEVELS * 8;
	return together_ && same_place ? there_.number : level;
}

void Session::objects_cleared(GB *gb)
{
	if (together_ && level_known_) {
		objects_.look(gb, level_, false, partner_.get());
		objects_.left_room();
	}
}

std::optional<PartnerWario> Session::partner_wario(GB *gb) const
{
	if (!together_ || !level_known_ || !there_.in_level(level_) || there_.room != room_of(gb))
		return std::nullopt;
	return their_wario_;
}

bool Session::keep_objects(GB *gb)
{
	const uint32_t room = room_of(gb);
	if (!together_ || !there_.in_level(level_) || there_.room != room)
		return false;
	if (!objects_.partner_lost())
		return true;
	partner_->send(Writer(BATTLE_RESTARTS).u8(level_).u32(room));
	objects_.forget_lost_battle();
	return false;
}

} // namespace

void level_loaded(GB *gb) { session.level_loaded(gb); }
uint8_t agree_on_level(GB *gb, uint8_t level) { return session.agree_on_level(gb, level); }
void objects_cleared(GB *gb) { session.objects_cleared(gb); }
bool keep_objects(GB *gb) { return session.keep_objects(gb); }
std::optional<PartnerWario> partner_wario(GB *gb) { return session.partner_wario(gb); }
bool hand_over_battle(GB *) { return session.hand_over_battle(); }
bool is_partners(GB *gb, int slot) { return session.is_partners(gb, slot); }
bool partner_has(uint8_t spot_hi, uint8_t spot_lo) { return session.partner_has(static_cast<uint16_t>(spot_hi << 8 | spot_lo)); }

void drew_wario(GB *gb, uint8_t first)
{
	const state::Wario wario(gb);
	const state::Camera camera(gb);
	// where the screen is, from where he is on it: the camera may have moved
	// a little since (off the screen, a position wraps)
	auto screen_at = [](int pos, uint8_t on_screen, int offset, int now) {
		return now + static_cast<int8_t>(pos - on_screen + offset - now);
	};
	const int x = wario.x(), y = wario.y();
	session.drew(first, state::Sprites(gb).virtual_oam_byte_size(), screen_at(x, wario.screen_x_pos(), OAM_X_OFS, camera.scx()),
		screen_at(y, wario.screen_y_pos(), OAM_Y_OFS, camera.scy()), OwnPicture::Anchor{x, y, wario.screen_x_pos(), wario.screen_y_pos()});
}

void drew_map_wario(GB *gb, uint8_t first)
{
	const state::Screen screen(gb);
	session.drew(first, state::Sprites(gb).virtual_oam_byte_size(), screen.scx(), static_cast<int8_t>(screen.scy()), std::nullopt);
}

const PlayerPicture *partner_picture(const GB *) { return session.partner_picture(); }
bool in_second_colours(const GB *, int sprite) { return session.in_second_colours(sprite); }
bool partner_is_second() { return !session.is_second(); }

// His white and his yellow, in green
uint16_t second_colour(uint16_t colour)
{
	const int red = colour & 31, green = colour >> 5 & 31, blue = colour >> 10 & 31;
	const bool white = std::min({red, green, blue}) >= 24;
	const bool yellow = std::abs(red - green) <= 6 && std::min(red, green) >= blue + 8;
	if (!white && !yellow)
		return colour;
	return static_cast<uint16_t>(red * 2 / 5 | green * 9 / 10 << 5 | blue * 2 / 5 << 10);
}

} // namespace wl3::coop

using wl3::coop::session;

bool coop_host(int port) { return session.host(port); }
bool coop_join(const char *address) { return session.join(address); }
bool coop_active(void) { return session.active(); }
bool coop_connected(void) { return session.together(); }
void coop_frame(GB *gb) { session.frame(gb); }
void coop_go_to_partner(void) { session.go_to_partner(); }
const char *coop_status(void) { return session.status(); }
void coop_play_in_step(int lag) { session.play_in_step(lag); }
void coop_chat_open(void)
{
	if (session.together())
		session.chat().open();
}
bool coop_chat_typing(void) { return session.chat().typing(); }
void coop_chat_type(const char *utf8) { session.chat().type(utf8); }
void coop_chat_erase(void) { session.chat().erase(); }
void coop_chat_close(bool send)
{
	const std::string text = session.chat().close();
	if (send)
		session.say(text);
}
void coop_say(const char *utf8) { session.say(utf8); }
bool coop_chat_draw(uint32_t *pixels, int width, int height) { return session.chat().draw(pixels, width, height); }
void coop_stop(void) { session.stop(); }
