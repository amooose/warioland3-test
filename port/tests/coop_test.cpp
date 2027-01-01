// Two copies of the game played together (docs/COOP.md), in step, so that
// they play the same way every time: what happens in one has to be so in the
// other.
//
//   wl3_coop_test WL3 ROM INPUTS_DIR WORK_DIR
#include "constants.h"
#include "gb.h"
#include "savestate.h"
#include "syms.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <future>
#include <memory>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::string wl3, rom, inputs, work;
int failures = 0;

void check(bool ok, const std::string &what)
{
	std::printf("%s: %s\n", ok ? "ok" : "FAILED", what.c_str());
	failures += !ok;
}

// ---- A game's state ----

class State {
public:
	explicit State(const std::string &name) : gb_(std::make_unique<GB>())
	{
		framebuffer_.resize(GB_SCREEN_W * GB_SCREEN_H);
		gb_->ppu.framebuffer = framebuffer_.data();
		check(savestate_load_file(gb_.get(), (work + "/" + name + ".state").c_str()), "the state " + name);
	}
	int byte(uint16_t addr, int bank = 1) const { return addr < 0xd000 ? gb_->wram[0][addr - 0xc000] : gb_->wram[bank][addr - 0xd000]; }
	int state() const { return byte(wState); }
	int sub_state() const { return byte(wSubState); }
	int coins() const { return byte(wNumCoins) << 8 | byte(wNumCoins + 1); }
	bool has_treasure(int treasure) const { return byte(static_cast<uint16_t>(wTreasuresCollected + treasure / 8), BANK_wTreasuresCollected) >> (treasure % 8) & 1; }
	// the level's block at row and column (less whether its object's spawned)
	int block(int row, int column) const { return gb_->sram[1 + row / 0x20][(row % 0x20) << 8 | column] & 0x7f; }
	// the object that came from this block of the level, or -1
	int object_from(int spot) const
	{
		for (int n = 0; n < NUM_OBJECTS; n++) {
			const uint8_t *object = &gb_->wram[1][n * OBJ_STRUCT_LENGTH];
			if (object[OBJ_FLAGS] & OBJFLAG_ACTIVE && (object[OBJ_UNK_02] << 8 | object[OBJ_UNK_01]) == spot)
				return n;
		}
		return -1;
	}
	int object_x(int n) const { return gb_->wram[1][n * OBJ_STRUCT_LENGTH + OBJ_X_POS] | gb_->wram[1][n * OBJ_STRUCT_LENGTH + OBJ_X_POS + 1] << 8; }
	// makes that object another, on the ground, so far to Wario's left
	struct Kind {
		uint8_t id, interaction, top;
		uint16_t oam, function;
	};
	void make(int n, const Kind &kind, int distance)
	{
		uint8_t *object = &gb_->wram[1][n * OBJ_STRUCT_LENGTH];
		auto word = [object](int field, int value) {
			object[field] = static_cast<uint8_t>(value);
			object[field + 1] = static_cast<uint8_t>(value >> 8);
		};
		word(OBJ_X_POS, wario_x() - distance);
		word(OBJ_Y_POS, wario_y());
		object[OBJ_ID] = kind.id;
		object[OBJ_INTERACTION_TYPE] = kind.interaction;
		object[OBJ_COLLBOX_TOP] = kind.top;
		word(OBJ_OAM_PTR, kind.oam);
		object[OBJ_SUBSTATE] |= OBJSUBFLAG_UNINITIALISED;
		object[OBJ_STATE] = OBJSTATE_00;
		object[OBJ_ACTION] = OBJACTION_NONE;
		word(OBJ_UPDATE_FUNCTION, kind.function);
	}
	int object_with(int id) const
	{
		for (int n = 0; n < NUM_OBJECTS; n++)
			if (gb_->wram[1][n * OBJ_STRUCT_LENGTH] & OBJFLAG_ACTIVE && object(n, OBJ_ID) == id)
				return n;
		return -1;
	}
	uint8_t &object(int n, int field) const { return gb_->wram[1][n * OBJ_STRUCT_LENGTH + field]; }
	int function_of(int id) const // what the object does, or -1: it isn't there
	{
		const int n = object_with(id);
		return n < 0 ? -1 : object(n, OBJ_UPDATE_FUNCTION) | object(n, OBJ_UPDATE_FUNCTION + 1) << 8;
	}
	void put(uint16_t addr, int value) { (addr < 0xd000 ? gb_->wram[0][addr - 0xc000] : gb_->wram[1][addr - 0xd000]) = static_cast<uint8_t>(value); }
	void put_wario(int x, int y)
	{
		put(wWarioXPos, x >> 8);
		put(wWarioXPos + 1, x);
		put(wWarioYPos, y >> 8);
		put(wWarioYPos + 1, y);
	}
	int action(int n) const { return gb_->wram[1][n * OBJ_STRUCT_LENGTH + OBJ_ACTION]; }
	bool save(const std::string &name) const { return savestate_save_file(gb_.get(), (work + "/" + name + ".state").c_str()); }
	int wario_x() const { return byte(wWarioXPos) << 8 | byte(wWarioXPos + 1); }
	int wario_y() const { return byte(wWarioYPos) << 8 | byte(wWarioYPos + 1); }
	int blocks_unlike(const State &other) const
	{
		int count = 0;
		for (int row = 0; row < 0x30; row++)
			for (int column = 0; column < LEVEL_WIDTH; column++)
				count += block(row, column) != other.block(row, column);
		return count;
	}

private:
	std::unique_ptr<GB> gb_;
	std::vector<uint32_t> framebuffer_;
};

// ---- Running it ----

constexpr int START = 1900; // the frame of the recording they start from
constexpr int ENEMY_SPOT = 0xcc0e; // an enemy by the start

std::string quoted(const std::string &path) { return "\"" + path + "\""; }

bool run(const std::string &name, const std::string &options)
{
	std::string command = quoted(wl3) + " --rom " + quoted(rom) + " --headless " + options + " > " + quoted(work + "/" + name + ".txt") + " 2>&1";
#ifdef _WIN32
	command = "\"" + command + "\""; // (cmd takes the outer ones off)
#endif
	return std::system(command.c_str()) == 0;
}

struct Player {
	std::string keys; // an input script's lines, by frames since the start
	std::string options;
	std::vector<int> saves = {};
};

std::string start_state = "start"; // the host's
int start_frame = START; // and its frame

// Both from there, the second player's frames counted from 0. The states
// saved are NAME_host_N and NAME_guest_N, N counted from the start.
bool play(const std::string &name, int port, int frames, int lag, const Player &host, const Player &guest)
{
	auto options = [&](const Player &player, const std::string &who, int from) {
		const std::string script = work + "/" + name + "_" + who + ".input";
		std::ofstream out(script);
		std::istringstream lines(player.keys);
		int at;
		std::string rest;
		while (lines >> at && std::getline(lines, rest))
			out << at + from << rest << "\n";
		out << "end " << from + frames + 1000 << "\n";
		std::string all = "--coop-step " + std::to_string(lag) + " --input " + quoted(script) + player.options;
		for (int save : player.saves)
			all += " --save-state " + quoted(std::to_string(save + from) + ":" + work + "/" + name + "_" + who + "_" + std::to_string(save) + ".state");
		return all;
	};
	const std::string host_options = options(host, "host", start_frame) + " --load-state " + quoted(work + "/" + start_state + ".state")
		+ " --host " + std::to_string(port) + " --frames " + std::to_string(frames);
	const std::string guest_options = options(guest, "guest", 0) + " --join 127.0.0.1:" + std::to_string(port)
		+ " --frames " + std::to_string(frames);
	auto other = std::async(std::launch::async, [&] { return run(name + "_host", host_options); });
	const bool ok = run(name + "_guest", guest_options);
	return other.get() && ok;
}

std::string poke(int frame, const std::string &what) { return " --poke " + std::to_string(frame) + ":" + what; }

std::string press_a(int from, int to)
{
	std::string keys;
	for (int at = from; at < to; at += 70)
		keys += std::to_string(at) + " 5 a\n";
	return keys;
}

// Nothing reported but the co-op's status
bool quiet(const std::string &name)
{
	std::ifstream in(work + "/" + name + ".txt");
	std::string line;
	while (std::getline(in, line))
		if (line.find("shouldn't get here") != std::string::npos)
			return false;
	return true;
}

// ---- The tests ----

// The second player plays on as in the recording: breaks blocks, takes a
// coin, beats an enemy
void test_world()
{
	std::ifstream in(inputs + "/n1_full_clear.input");
	std::string line, keys;
	while (std::getline(in, line)) {
		int at, length;
		char buttons[64];
		if (std::sscanf(line.c_str(), "%d %d %63s", &at, &length, buttons) == 3 && at >= START)
			keys += std::to_string(at - START + 1) + " " + std::to_string(length) + " " + buttons + "\n";
	}
	check(play("world", 27201, 4300, 0, {"", "", {100, 900, 4200}}, {keys, "", {100, 900, 4200}}), "world: both ran");
	const State start("start");
	{
		const State host("world_host_100"), guest("world_guest_100");
		const int a = host.object_from(ENEMY_SPOT), b = guest.object_from(ENEMY_SPOT);
		check(a >= 0 && b >= 0 && std::abs(host.object_x(a) - guest.object_x(b)) <= 2, "world: the enemy's in the same place");
	}
	{
		const State host("world_host_900"), guest("world_guest_900");
		check(host.object_from(ENEMY_SPOT) < 0 && guest.object_from(ENEMY_SPOT) < 0, "world: the beaten enemy's gone from both");
		check(guest.blocks_unlike(start) >= 3, "world: the second player's broken blocks");
		check(host.blocks_unlike(guest) == 0, "world: and they're broken for both");
	}
	const State host("world_host_4200"), guest("world_guest_4200");
	check(guest.coins() > start.coins(), "world: the second player's taken a coin");
	check(host.coins() == guest.coins(), "world: and it's both players'");
	check(host.blocks_unlike(guest) == 0 && guest.blocks_unlike(start) >= 10, "world: more blocks, in other rooms");
	check(quiet("world_host") && quiet("world_guest"), "world: nothing went wrong");
}

const std::string FINISH = "wLevelEndScreen=1", TREASURE = "wKeyAndTreasureFlags=0x10", LEAVE = "wLevelEndScreen=5";

void test_treasure()
{
	check(play("treasure", 27202, 900, 0, {press_a(300, 900), poke(START + 50, TREASURE) + poke(START + 50, FINISH), {60, 840}},
		      {press_a(300, 900), "", {60, 840}}), "treasure: both ran");
	for (const std::string who : {"host", "guest"}) {
		check(State("treasure_" + who + "_60").state() == ST_CLEAR, "treasure: the level's ended for the " + who);
		const State after("treasure_" + who + "_840");
		check(after.state() == ST_OVERWORLD, "treasure: back on the map, the " + who);
	}
	const State start("start"), host("treasure_host_840"), guest("treasure_guest_840");
	int found = 0, same = 0;
	for (int treasure = 1; treasure < NUM_TREASURES; treasure++) {
		found += host.has_treasure(treasure) && !start.has_treasure(treasure);
		same += host.has_treasure(treasure) == guest.has_treasure(treasure);
	}
	check(found == 1 && same == NUM_TREASURES - 1, "treasure: both have it");
}

// Whoever takes a key stops for a moment, while the other plays on. (There's
// none by the start, so the enemy's made one.)
void test_key()
{
	State made("start");
	const int key = made.object_from(ENEMY_SPOT);
	check(key >= 0, "key: an object to make one of");
	if (key < 0)
		return;
	made.make(key, {GREY_KEY_O, OBJ_INTERACTION_GREY_KEY, static_cast<uint8_t>(-24), ADDR_OAM_18c000, ADDR_KeyFunc}, 0x28);
	check(made.save("key"), "key: made");
	start_state = "key";
	const std::string walk = "30 40 left\n";
	const std::vector<int> saves = {20, 100, 230, 400};
	auto hosts = std::async(std::launch::async, [&] { return play("key1", 27207, 420, 0, {walk, "", saves}, {"", "", saves}); });
	auto guests = std::async(std::launch::async, [&] { return play("key2", 27208, 420, 3, {"", "", saves}, {walk, "", saves}); });
	const bool ok = play("key3", 27209, 420, 0, {walk, "", saves}, {walk, "", saves}); // both at once
	check(hosts.get() && guests.get() && ok, "key: all ran");
	start_state = "start";
	for (const std::string name : {"key1", "key2", "key3"}) {
		for (const std::string who : {"_host_", "_guest_"}) {
			check(State(name + who + "20").object_from(ENEMY_SPOT) >= 0, name + who + ": it's there");
			for (const std::string when : {"230", "400"}) {
				const State after(name + who + when);
				check(after.object_from(ENEMY_SPOT) < 0 && after.state() == ST_LEVEL, name + who + when + ": it's gone, and the game's going on");
				check(after.byte(wKeyAndTreasureFlags) & 1 << GREY_KEY_F, name + who + when + ": they have it");
			}
		}
	}
	check(State("key1_host_100").state() == ST_COLLECT_KEY && State("key2_guest_100").state() == ST_COLLECT_KEY, "key: they stop for it");
	check(State("key1_guest_100").state() == ST_LEVEL && State("key2_host_100").state() == ST_LEVEL, "key: the other doesn't");
}

// The eye door's shut to whoever it sees close by: only when it sees neither
// of them does it stay open
void test_eye_door()
{
	State made("start");
	const int door = made.object_from(ENEMY_SPOT);
	check(door >= 0, "eye door: an object to make one of");
	if (door < 0)
		return;
	made.make(door, {SEEING_EYE_DOOR, OBJ_INTERACTION_SOLID | HEAVY_OBJ, static_cast<uint8_t>(-24), ADDR_OAM_184ab2, ADDR_SeeingEyeDoorFunc}, 0x28);
	check(made.save("door"), "eye door: made");
	start_state = "door";
	const std::string walk = "60 60 left\n", invisible = "wTransformation=" + std::to_string(TRANSFORMATION_INVISIBLE_WARIO);
	const std::string host_hides = poke(START + 5, invisible), guest_hides = poke(5, invisible);
	const std::vector<int> saves = {55, 200};
	auto run_one = [&](int number, const std::string &host, const std::string &guest) {
		return std::async(std::launch::async, [&, number, host, guest] {
			return play("door" + std::to_string(number), 27209 + number, 220, 0, {"", host, saves}, {walk, guest, saves});
		});
	};
	auto one = run_one(1, host_hides, ""), two = run_one(2, "", guest_hides), three = run_one(3, host_hides, guest_hides);
	const bool ok1 = one.get(), ok2 = two.get(), ok3 = three.get();
	check(ok1 && ok2 && ok3, "eye door: all ran");
	start_state = "start";
	for (const int number : {1, 2, 3}) {
		const std::string name = "door" + std::to_string(number);
		const bool open = number == 3;
		for (const std::string who : {"_host_55", "_guest_55"}) {
			const State now(name + who);
			const int n = now.object_from(ENEMY_SPOT);
			check(n >= 0 && (now.action(n) != OBJACTION_NONE) == open, name + who + (open ? ": it's open" : ": it's shut"));
		}
		const State after(name + "_guest_200");
		const int n = after.object_from(ENEMY_SPOT);
		check(n >= 0 && (after.wario_x() < after.object_x(n)) == open, name + (open ? ": the second player's through" : ": the second player isn't through"));
	}
}

// ---- Boss battles ----

constexpr int ARENA = START + 210;

// The state NAME: in this level's room, entered by this block
void make_arena(const std::string &name, int level, int row, int column)
{
	const int enter = START + 5, move = START + 150;
	auto set = [](const std::string &label, int value) { return label + "=" + std::to_string(value); };
	check(run(name, "--load-state " + quoted(work + "/start.state") + " --frames 220" + poke(enter, set("wPowerUpLevel", 8)) + poke(enter, set("wLevel", level))
			  + poke(enter, set("wSubState", 1)) + (row + column ? poke(move, set("wWarioYPos", row)) + poke(move, set("wWarioXPos", column)) + poke(move, set("wSubState", 6)) : "")
			  + " --save-state " + quoted(std::to_string(ARENA) + ":" + work + "/" + name + ".state")), name + ": made");
}

// Back into Doll Boy's room, as himself
std::string comes_back(int frame)
{
	std::string all;
	for (const std::string what : {"wIsBossBattle=0", "wBossState=0", "wWarioYPos=2", "wWarioXPos=6", "wRoomTransitionParam=65", "wSubState=6",
		     "wTransformation=0", "wWarioState=0", "wTouchState=0"})
		all += poke(frame, what);
	return all;
}

void test_bosses()
{
	make_arena("doll_boy", THE_VOLCANOS_BASE_DAY_1, 2, 6);
	make_arena("wormwould", THE_GRASSLANDS_DAY_1, 0, 4);
	make_arena("figure", THE_TEMPLE, 0, 0);
	{
		State made("doll_boy");
		made.put_wario(0x694, 0x1f0);
		made.put(wWarioScreenXPos, 0x6c);
		made.save("doll_boy");
		// down from his barrels, walking, by the two players
		for (int n = 0; n < NUM_OBJECTS; n++)
			if (made.object(n, OBJ_ID) != DOLL_BOY)
				made.object(n, OBJ_FLAGS) = 0;
		const int boss = made.object_with(DOLL_BOY);
		check(boss >= 0, "Doll Boy: there");
		const std::pair<int, int> fields[] = {{OBJ_Y_POS, 0xf0}, {OBJ_Y_POS + 1, 1}, {OBJ_X_POS, 0x50}, {OBJ_STATE_DURATION, 0}, {OBJ_VAR_1, 0}, {OBJ_STATE, 0},
			{OBJ_UPDATE_FUNCTION, ADDR_DollBoyFunc__WalkingPhase & 0xff}, {OBJ_UPDATE_FUNCTION + 1, ADDR_DollBoyFunc__WalkingPhase >> 8}};
		for (const auto &[field, value] : fields)
			made.object(boss, field) = static_cast<uint8_t>(value);
		made.object(boss, OBJ_SUBSTATE) = (made.object(boss, OBJ_SUBSTATE) & 0xf0) | 1; // a hit from the end
		made.put(wDollBoyActiveBarrels, 0);
		made.put(wBossState, BOSS_REGULAR);
		made.save("walking");
	}
	{
		State made("wormwould");
		made.put_wario(0x6f0, 0xd8);
		made.save("wormwould");
	}
	struct Fight {
		std::string name, state;
		int frames;
		Player host, guest;
	};
	// (the host's go through to his other side: what the boss does comes later there)
	const std::string turning = "5 30 left+b\n60 40 left+b\n110 40 right+b\n160 40 right+b\n210 40 right+b\n";
	const std::string charge = "5 30 left+b\n60 40 left+b\n110 40 left+b\n160 40 left+b\n210 40 left+b\n", dodge = "5 400 right\n"; // from the hammer
	const std::vector<Fight> fights = {
		{"beat1", "walking", 410, {turning, "", {400}}, {"", "", {400}}},
		{"beat2", "walking", 410, {"", "", {400}}, {charge, "", {400}}},
		{"out1", "doll_boy", 410, {"", "", {400}}, {dodge, "", {400}}},
		{"out2", "doll_boy", 410, {dodge, "", {400}}, {"", "", {400}}},
		{"again1", "doll_boy", 810, {"", comes_back(ARENA + 500), {490, 700}}, {"", "", {490, 700}}},
		{"again2", "doll_boy", 810, {"", "", {490, 700}}, {"", comes_back(500), {490, 700}}},
		{"fell1", "wormwould", 610, {"5 80 left\n", "", {600}}, {"", "", {600}}},
		{"fell2", "wormwould", 610, {"", "", {600}}, {"5 80 left\n", "", {600}}},
		{"caught", "figure", 410, {"", "", {400}}, {"", "", {400}}}, // (by the hands, one of them)
	};
	start_frame = ARENA;
	int port = 27214;
	for (const Fight &fight : fights) {
		start_state = fight.state;
		check(play(fight.name, port++, fight.frames, 2, fight.host, fight.guest), fight.name + ": both ran");
	}
	start_state = "start";
	start_frame = START;
	for (const std::string who : {"_host_", "_guest_"}) {
		for (const std::string number : {"1", "2"}) {
			const State beaten("beat" + number + who + "400");
			check(beaten.byte(wBossState) == BOSS_DEFEATED && !beaten.byte(wIsBossBattle), "Doll Boy " + number + who + ": beaten");
			const State alone("out" + number + who + "400");
			check((alone.byte(wTransformation) != 0) == ((who == "_host_") == (number == "1")), "Doll Boy " + number + who + ": one's out of it");
			check(alone.byte(wBossState) == BOSS_REGULAR && alone.function_of(DOLL_BOY) != ADDR_DollBoyFunc__DoNothing, "Doll Boy " + number + who + ": and he fights on");
			check(State("again" + number + who + "490").byte(wBossState) == NONE, "Doll Boy " + number + who + ": both are out of it");
			check(State("again" + number + who + "700").byte(wBossState) == BOSS_REGULAR, "Doll Boy " + number + who + ": and he starts again");
			const State worm("fell" + number + who + "600");
			check(worm.byte(wBossState) == BOSS_REGULAR && worm.function_of(WORMWOULD) != ADDR_WormwouldFunc__DoNothing, "Wormwould " + number + who + ": fights on");
		}
		check(State("caught" + who + "400").state() == ST_EPILOGUE, "Hidden Figure " + who + ": over for both");
	}
}

// One in the level, one gone to the map; and something no keyboard sends
void test_chat()
{
	auto say = [](int frame, const std::string &text) { return " --say " + quoted(std::to_string(frame) + ":" + text); };
	const std::string odd = "odd\x01\x1b[2J!", longest(300, 'x');
	check(play("chat", 27213, 500, 2, {"", say(START + 400, "over here") + say(START + 410, "   ") + say(START + 420, longest), {450}},
		      {press_a(150, 480), poke(50, LEAVE) + say(60, "hello, host") + say(430, odd), {450}}), "chat: both ran");
	check(State("chat_host_450").state() == ST_LEVEL && State("chat_guest_450").state() != ST_LEVEL, "chat: they're in different places");
	for (const std::string who : {"host", "guest"}) {
		std::ifstream in(work + "/chat_" + who + ".txt");
		std::vector<std::string> said;
		for (std::string line; std::getline(in, line);)
			if (line.starts_with("P1: ") || line.starts_with("P2: "))
				said.push_back(line);
		std::sort(said.begin(), said.end());
		const std::vector<std::string> expected = {"P1: over here", "P1: " + std::string(120, 'x'), "P2: hello, host", "P2: odd[2J!"};
		check(said == expected, "chat: the " + who + " has all of it, as text");
	}
}

// The second player leaves and comes back, while the host breaks blocks;
// then leaves for the map, where the host's treasure opens a level
void test_coming_and_going()
{
	const std::string breaks = "100 30 left\n140 60 right\n150 5 b\n250 5 b\n";
	std::string again;
	for (int at = 150; at < 1500; at += 90)
		again += std::to_string(at) + " 5 a\n";
	auto back = std::async(std::launch::async, [&] {
		return play("back", 27203, 1000, 0, {breaks, "", {900}}, {again, poke(50, LEAVE), {300, 900}});
	});
	const bool ok = play("map", 27204, 1500, 0, {press_a(1000, 1500), poke(START + 800, TREASURE) + poke(START + 800, FINISH), {700}},
		{press_a(150, 480), poke(50, LEAVE), {700, 1450}});
	check(back.get() && ok, "coming and going: all ran");
	{
		const State start("start"), away("back_guest_300"), host("back_host_900"), guest("back_guest_900");
		check(away.state() != ST_LEVEL && guest.state() == ST_LEVEL, "coming back: the second player left and is back");
		check(host.blocks_unlike(start) >= 2 && host.blocks_unlike(guest) == 0, "coming back: the level's as the host has it");
		const int a = host.object_from(ENEMY_SPOT), b = guest.object_from(ENEMY_SPOT);
		check(a >= 0 && b >= 0 && std::abs(host.object_x(a) - guest.object_x(b)) <= 2, "coming back: and its enemy");
	}
	const State before("map_guest_700"), after("map_guest_1450");
	check(before.state() == ST_OVERWORLD && after.state() == ST_OVERWORLD, "on the map: the second player's there");
	int found = 0;
	for (int treasure = 1; treasure < NUM_TREASURES; treasure++)
		found += after.has_treasure(treasure) && !before.has_treasure(treasure);
	check(found == 1, "on the map: the host's treasure is there too");
	check(after.byte(wLastTransitionParam, 2) && after.byte(wLastTransitionParam, 2) < NUM_TREASURES, "on the map: and what it opens was shown");
}

// Anything they press, over a slow network; at the end the second player
// goes to the host
void test_lag(int port, unsigned seed)
{
	const std::string name = "lag" + std::to_string(seed);
	std::mt19937 random(seed);
	auto keys = [&] {
		static const char *const BUTTONS[] = {"left", "right", "left+a", "right+a", "right+b", "left+b", "a", "b", "down", "up", "down+a"};
		std::string all;
		for (int at = 20; at < 3000;) {
			const int length = 4 + static_cast<int>(random() % 46);
			all += std::to_string(at) + " " + std::to_string(length) + " " + BUTTONS[random() % 11] + "\n";
			at += length + static_cast<int>(random() % 6);
		}
		return all;
	};
	const std::string host_keys = keys(), guest_keys = keys();
	check(play(name, port, 3400, 6, {host_keys, "", {3390}}, {guest_keys, " --go-at 3200", {3390}}), name + ": both ran");
	const State host(name + "_host_3390"), guest(name + "_guest_3390");
	check(host.coins() == guest.coins(), name + ": as many coins");
	check(host.state() == ST_LEVEL && guest.state() == ST_LEVEL && host.byte(wLevelRoomID) == guest.byte(wLevelRoomID)
		&& std::abs(host.wario_x() - guest.wario_x()) < 0x40, name + ": together again");
	check(host.blocks_unlike(guest) == 0, name + ": in the same level");
	check(quiet(name + "_host") && quiet(name + "_guest"), name + ": nothing went wrong");
}

} // namespace

int main(int argc, char **argv)
{
	if (argc != 5) {
		std::fprintf(stderr, "usage: %s WL3 ROM INPUTS_DIR WORK_DIR\n", argv[0]);
		return 2;
	}
	wl3 = argv[1];
	rom = argv[2];
	inputs = argv[3];
	work = argv[4];
	check(run("start", "--game --input " + quoted(inputs + "/n1_full_clear.input") + " --frames " + std::to_string(START + 10)
		  + " --save-state " + quoted(std::to_string(START) + ":" + work + "/start.state")), "a level to play in");
	test_world();
	test_treasure();
	test_key();
	test_eye_door();
	test_bosses();
	test_chat();
	test_coming_and_going();
	test_lag(27205, 1);
	test_lag(27206, 2);
	std::printf("%d failed\n", failures);
	return failures != 0;
}
