#include "objects.hpp"
#include "messages.hpp"
#include "world.hpp"
#include "../native/home/wario.hpp"

#include <algorithm>
#include <cstdlib>

namespace wl3::coop {

namespace {

constexpr int HELD_FRAMES = 20;
constexpr int MISSING_FRAMES = 120;
constexpr size_t MOST_OBJECTS = 2 * NUM_OBJECTS;
constexpr int FASTEST_RIDE = 8; // pixels a frame; more: it's another place

// Its block's place in the level's map, or -1
int map_place(uint16_t spot)
{
	const int at = spot - 0xa000;
	return at >= 0 && at < LevelMap::SIZE && (at & 0xff) < LEVEL_WIDTH ? at : -1;
}

void set_unspawned(GB *gb, uint16_t spot, bool unspawned)
{
	const int at = map_place(spot);
	if (at < 0)
		return;
	uint8_t &block = LevelMap(gb)[at];
	block = static_cast<uint8_t>(unspawned ? block | 0x80 : block & 0x7f);
}

bool is_unspawned(GB *gb, uint16_t spot)
{
	const int at = map_place(spot);
	return at >= 0 && LevelMap(gb)[at] & 0x80;
}

// A key, a coin and so on that's been taken, and goes the next time its
// owner's game updates it. (A key stops that game for a moment first.)
bool is_taken(uint8_t action) { return action == OBJACTION_07; }

// What a game works out for itself: where it is on its own screen
bool is_local(int field)
{
	return field == OBJ_SCREEN_Y_POS || field == OBJ_SCREEN_X_POS || field == OBJ_UNK_1D;
}

} // namespace

// ---- What's in the slots ----

Objects::Fields Objects::fields_of(ObjectSlot object)
{
	Fields fields;
	for (int i = 0; i < OBJ_STRUCT_LENGTH; i++)
		fields[i] = object.field(i);
	fields[OBJ_FLAGS] &= static_cast<uint8_t>(~OBJFLAG_ON_SCREEN);
	return fields;
}

// As far from the screen as the game keeps its own (CurrentObject's
// unload_off_screen)
bool Objects::in_reach(GB *gb, const Fields &fields)
{
	const state::Camera camera(gb);
	const int x = (fields[OBJ_X_POS] | fields[OBJ_X_POS + 1] << 8) - camera.scx();
	const int y = (fields[OBJ_Y_POS] | fields[OBJ_Y_POS + 1] << 8) - camera.scy();
	return x >= -111 && x < SCREEN_WIDTH_PX + 111 && y >= -92 && y < SCREEN_HEIGHT_PX + 111;
}

// In Wario's hands, or just being picked up
bool Objects::is_carried(uint8_t state)
{
	const uint8_t left = state & 0xfe;
	return left == OBJSTATE_48 || left == OBJSTATE_4A || left == OBJSTATE_PICKED_UP_LEFT || left == OBJSTATE_PICKED_UP_LEFT_START;
}

void Objects::start(bool first)
{
	first_ = first;
	next_id_ = 0;
	clear();
	over_.clear();
}

void Objects::clear()
{
	tracked_ = {};
	theirs_.clear();
	ends_.clear();
	battle_ = {};
}

Objects::Tracked *Objects::find(uint16_t id)
{
	for (Tracked &object : tracked_)
		if (object.used && object.id == id)
			return &object;
	return nullptr;
}

bool Objects::own_any() const
{
	return std::any_of(tracked_.begin(), tracked_.end(), [](const Tracked &object) { return object.used && object.mine; });
}

bool Objects::is_partners(GB *gb, int n) const
{
	const Tracked &object = tracked_[n];
	if (!object.used || object.mine)
		return false;
	const ObjectSlot now = slot(gb, n); // (not another that's just taken its slot)
	return (now.map_spot_hi() << 8 | now.map_spot_lo()) == object.spot;
}

bool Objects::partner_has(uint16_t spot) const
{
	return std::any_of(theirs_.begin(), theirs_.end(), [&](const Theirs &object) {
		return !object.transient() && object.spot() == spot && !is_over(object.id, object.turn);
	});
}

bool Objects::is_over(uint16_t id, uint16_t turn) const
{
	const auto it = over_.find(id);
	return it != over_.end() && turn <= it->second;
}

// ---- What this player's game did ----

void Objects::look(GB *gb, uint8_t level, Connection *to)
{
	for (int n = 0; n < NUM_OBJECTS; n++) {
		Tracked &object = tracked_[n];
		const ObjectSlot now = slot(gb, n);
		const uint16_t spot = static_cast<uint16_t>(now.map_spot_hi() << 8 | now.map_spot_lo());
		const bool transient = now.flags() & OBJFLAG_TRANSIENT;
		if (object.used && (!now.active() || spot != object.spot || transient != object.transient)) {
			if (object.mine && to)
				end(gb, object, level, *to);
			object = {};
		}
		if (!now.active())
			continue;
		if (!object.used) {
			object = {};
			object.used = object.mine = true;
			object.transient = transient;
			object.spot = spot;
			object.id = static_cast<uint16_t>((next_id_++ & 0x7fff) | (first_ ? 0 : 0x8000));
			over_.erase(object.id); // (they've gone all the way round)
		}
		object.stood_on = false;
		if (!object.mine) {
			const Fields fields = fields_of(now);
			for (int i = 0; i < OBJ_STRUCT_LENGTH; i++) {
				if (is_local(i) || fields[i] == object.fields[i])
					continue;
				touched(gb, n, to);
				break;
			}
		} else if ((now.action() && !(now.action() & 0x80)) || is_carried(now.state()) || now.flags() & OBJFLAG_GRABBED) {
			object.held = HELD_FRAMES;
		} else if (object.held) {
			--object.held;
		}
	}
	for (int n = 0; n < NUM_OBJECTS; n++)
		if (tracked_[n].used)
			tracked_[n].fields = fields_of(slot(gb, n));
}

// This player's done something to one of the other's
void Objects::touched(GB *gb, int n, Connection *to)
{
	Tracked &object = tracked_[n];
	const ObjectSlot now = slot(gb, n);
	const uint8_t action = now.action();
	const bool only_action = now.state() == object.fields[OBJ_STATE];
	if (object.held && only_action && action == OBJACTION_STEP_ON) {
		object.stood_on = true; // it carries them both
		return;
	}
	if (object.held && only_action && action != OBJACTION_PICK_UP) {
		if (to)
			to->send(Writer(OBJECT_TOUCHED).u16(object.id).u8(action).u8(now.touched_side()));
		return;
	}
	// with all that belongs to it: what an object makes keeps its block
	const bool battle = state::Room(gb).is_boss_battle();
	for (Tracked &other : tracked_)
		if (other.used && !other.mine && (battle || other.spot == object.spot))
			take(gb, other);
}

void Objects::take(GB *gb, Tracked &object)
{
	object.mine = true;
	object.held = HELD_FRAMES;
	object.stood_on = false;
	++object.turn;
	if (!object.transient)
		set_unspawned(gb, object.spot, false);
}

// It's gone: for good, or only from this player's reach. (The game marks the
// block of one that's to come back; what one made just goes.)
void Objects::end(GB *gb, const Tracked &object, uint8_t level, Connection &to)
{
	const bool released = object.transient ? !in_reach(gb, object.fields) : is_unspawned(gb, object.spot);
	over_[object.id] = object.turn;
	to.send(Writer(OBJECT_ENDED).u8(level).u16(object.id).u16(object.turn).u16(object.spot).u8(object.transient).u8(released));
}

void Objects::drop(GB *gb, int n)
{
	slot(gb, n).flags() = 0;
	tracked_[n] = {};
}

// ---- Between the players ----

void Objects::write(GB *gb, Writer &frame) const
{
	const state::Bosses bosses(gb);
	frame.u8(own_any()).u8(state::Room(gb).is_boss_battle()).u8(bosses.boss_state());
	frame.u16(state::Sound(gb).music_id_backup());
	frame.raw(&gb->wram[1][w1d140 - 0xd000], battle_.vars.size());
	frame.raw(&gb->wram[0][wHiddenFigureSCYShake - 0xc000], battle_.figure.size());
	frame.u8(static_cast<unsigned>(std::count_if(tracked_.begin(), tracked_.end(),
		[](const Tracked &object) { return object.used && object.mine; })));
	for (const Tracked &object : tracked_)
		if (object.used && object.mine)
			frame.u16(object.id).u16(object.turn).u8(object.held > 0).raw(object.fields.data(), object.fields.size());
}

void Objects::read(Reader &frame, bool in_same_level)
{
	battle_.known = frame.u8();
	battle_.fighting = frame.u8() ? TRUE : FALSE;
	battle_.boss_state = frame.u8();
	battle_.music = frame.u16();
	frame.raw(battle_.vars.data(), battle_.vars.size());
	frame.raw(battle_.figure.data(), battle_.figure.size());
	theirs_.clear();
	const size_t count = std::min<size_t>(frame.u8(), MOST_OBJECTS);
	for (size_t i = 0; i < count; i++) {
		Theirs object;
		object.id = frame.u16();
		object.turn = frame.u16();
		object.held = frame.u8();
		frame.raw(object.fields.data(), object.fields.size());
		if (frame.ok() && in_same_level && object.fields[OBJ_FLAGS] & OBJFLAG_ACTIVE)
			theirs_.push_back(object);
	}
}

void Objects::take_end(GB *gb, Reader &message)
{
	const uint16_t id = message.u16(), turn = message.u16(), spot = message.u16();
	const bool transient = message.u8(), released = message.u8();
	if (!message.ok())
		return;
	const Tracked *object = find(id);
	if (object && object->mine && object->turn > turn)
		return; // this player's had it since
	std::erase_if(theirs_, [&](const Theirs &other) { return other.id == id && other.turn <= turn; });
	over_[id] = turn;
	if (!transient)
		set_unspawned(gb, spot, released);
	ends_.push_back({id, turn, released});
}

void Objects::apply_ends(GB *gb)
{
	for (const End &end : ends_) {
		for (int n = 0; n < NUM_OBJECTS; n++) {
			Tracked &object = tracked_[n];
			if (!object.used || object.id != end.id || object.turn > end.turn)
				continue;
			if (end.released) {
				object.turn = end.turn;
				take(gb, object);
				object.held = 0;
			} else {
				drop(gb, n);
			}
		}
	}
	ends_.clear();
}

void Objects::take_touch(GB *gb, Reader &message)
{
	const uint16_t id = message.u16();
	const uint8_t action = message.u8(), side = message.u8();
	const Tracked *object = find(id);
	if (!message.ok() || !object || !object->mine || !action || action > OBJACTION_13)
		return;
	const ObjectSlot now = slot(gb, static_cast<int>(object - tracked_.data()));
	if (!now.active() || now.action())
		return; // it's busy
	now.action() = action;
	now.touched_side() = side;
}

// The slot for one of theirs, or -1: it isn't to be here
int Objects::place_for(GB *gb, const Theirs &object)
{
	if (is_over(object.id, object.turn))
		return -1;
	int free = -1;
	for (int n = 0; n < NUM_OBJECTS; n++) {
		const Tracked &here = tracked_[n];
		if (!here.used) {
			if (free < 0 && !slot(gb, n).active())
				free = n;
			continue;
		}
		if (here.id == object.id) {
			if (here.mine && (object.turn < here.turn || (object.turn == here.turn && first_)))
				return -1;
			return n;
		}
		// both games spawned it, before either told the other
		if (here.mine && !here.transient && !object.transient() && here.spot == object.spot())
			return first_ ? -1 : n;
	}
	return in_reach(gb, object.fields) ? free : -1;
}

void Objects::put(GB *gb, int n, const Theirs &object)
{
	Tracked &here = tracked_[n];
	const ObjectSlot now = slot(gb, n);
	const state::Wario wario(gb);
	if (here.used && here.mine) {
		if (is_carried(now.state()) && wario.grab_state())
			wario.grab_state() = GRAB_NONE; // out of his hands
		if (here.id != object.id) { // and what this game's own made
			const uint16_t spot = here.spot;
			for (int other = 0; other < NUM_OBJECTS; other++)
				if (other != n && tracked_[other].used && tracked_[other].mine && tracked_[other].spot == spot)
					drop(gb, other);
		}
	}
	if (!in_reach(gb, object.fields)) {
		drop(gb, n);
		return;
	}
	const uint16_t x = now.x(), y = now.y();
	for (int i = 0; i < OBJ_STRUCT_LENGTH; i++)
		now.field(i) = object.fields[i];
	if (now.action() && !(now.action() & 0x80) && !is_taken(now.action()))
		now.action() = OBJACTION_NONE; // for its owner's game: here it can be touched
	if (here.used && !here.mine && here.stood_on) {
		const int dx = static_cast<int16_t>(now.x() - x), dy = static_cast<int16_t>(now.y() - y);
		if (dx && std::abs(dx) <= FASTEST_RIDE)
			home::move_wario_x(gb, dx);
		if (dy && std::abs(dy) <= FASTEST_RIDE)
			home::move_wario_y(gb, dy);
	}
	const bool stood_on = here.used && !here.mine && here.stood_on;
	here = {};
	here.used = true;
	here.id = object.id;
	here.turn = object.turn;
	here.held = object.held;
	here.spot = object.spot();
	here.transient = object.transient();
	here.stood_on = stood_on;
	here.fields = fields_of(now);
}

void Objects::apply(GB *gb, bool in_room, bool playing)
{
	apply_ends(gb);
	for (Tracked &object : tracked_)
		++object.missing;
	if (in_room) {
		for (const Theirs &object : theirs_) {
			const int n = place_for(gb, object);
			if (n >= 0)
				put(gb, n, object);
		}
		apply_battle(gb);
	}
	for (int n = 0; n < NUM_OBJECTS; n++) {
		Tracked &object = tracked_[n];
		if (!object.used || object.mine)
			continue;
		if (!in_room || (!playing && !is_taken(object.fields[OBJ_ACTION]))) {
			take(gb, object);
			object.held = 0;
		} else if (object.missing > MISSING_FRAMES) {
			drop(gb, n);
		}
	}
}

// The bosses keep some of their battle outside of the objects
void Objects::apply_battle(GB *gb)
{
	if (!battle_.known || own_any())
		return;
	const state::Room room(gb);
	state::Bosses(gb).boss_state() = battle_.boss_state;
	uint8_t &power_up = state::Bosses(gb).effective_power_up(); // (among them, but each player's own)
	const uint8_t own_power_up = power_up;
	std::copy(battle_.vars.begin(), battle_.vars.end(), &gb->wram[1][w1d140 - 0xd000]);
	power_up = own_power_up;
	if (state::Progress(gb).level() == THE_TEMPLE)
		std::copy(battle_.figure.begin(), battle_.figure.end(), &gb->wram[0][wHiddenFigureSCYShake - 0xc000]);
	if (room.is_boss_battle() != battle_.fighting) {
		room.is_boss_battle() = battle_.fighting;
		if (!state::Wario(gb).transformation())
			state::Sound(gb).music() = battle_.music;
	}
}

void Objects::leave(uint8_t level, Connection &to)
{
	for (const Tracked &object : tracked_)
		if (object.used && object.mine)
			to.send(Writer(OBJECT_ENDED).u8(level).u16(object.id).u16(object.turn).u16(object.spot).u8(object.transient).u8(true));
}

void Objects::partner_left(GB *gb)
{
	// Those only they had can come back here
	for (const Theirs &object : theirs_) {
		const Tracked *here = find(object.id);
		if (!object.transient() && !here && !is_over(object.id, object.turn))
			set_unspawned(gb, object.spot(), true);
	}
	theirs_.clear();
	battle_ = {};
	for (Tracked &object : tracked_) {
		if (object.used && !object.mine) {
			take(gb, object);
			object.held = 0;
		}
	}
}

void Objects::adopt_map(GB *gb)
{
	for (int n = 0; n < NUM_OBJECTS; n++) {
		const Tracked object = tracked_[n];
		if (!object.used || !object.mine || object.transient)
			continue;
		if (is_unspawned(gb, object.spot)) {
			set_unspawned(gb, object.spot, false);
			continue;
		}
		for (int other = 0; other < NUM_OBJECTS; other++)
			if (tracked_[other].used && tracked_[other].mine && tracked_[other].spot == object.spot)
				drop(gb, other);
	}
}

// ---- A copy of the whole game ----

void Objects::write_slots(Writer &message) const
{
	for (const Tracked &object : tracked_)
		message.u8(object.used).u8(object.mine).u16(object.id).u16(object.turn);
}

// (from the other player, so what's theirs is this one's)
void Objects::read_slots(GB *gb, Reader &message)
{
	clear();
	for (int n = 0; n < NUM_OBJECTS; n++) {
		Tracked &object = tracked_[n];
		const ObjectSlot now = slot(gb, n);
		object.used = message.u8() && now.active();
		object.mine = !message.u8();
		object.id = message.u16();
		object.turn = message.u16();
		object.spot = static_cast<uint16_t>(now.map_spot_hi() << 8 | now.map_spot_lo());
		object.transient = now.flags() & OBJFLAG_TRANSIENT;
		object.fields = fields_of(now);
	}
}

} // namespace wl3::coop
