// Who moves which of the level's objects.
//
// Every object belongs to one of the players: whose game spawned it, until
// the other one touches it. Its owner's game runs it as always, and tells the
// other what it's like after every frame; there it's only drawn and touched.
// When its owner leaves it behind, the other game goes on with it.
#pragma once

#include "../native/native.hpp"
#include "network.hpp"

#include <array>
#include <map>
#include <vector>

namespace wl3::coop {

class Objects {
public:
	// first: which player this is, for the numbers it gives its objects and
	// for who gives way when both have the same one
	void start(bool first);
	void clear(); // another level, or none

	// After a frame of the game: what became of the objects, in messages
	void look(GB *gb, uint8_t level, Connection *to);
	void write(GB *gb, Writer &frame) const; // this player's
	void read(Reader &frame, bool in_same_level); // the other's
	void take_end(GB *gb, Reader &message);
	void take_touch(GB *gb, Reader &message);

	// Puts the other player's in their places. in_room: they're in the same
	// room; playing: their game's running, else this one takes them over.
	void apply(GB *gb, bool in_room, bool playing);
	// This player's off to somewhere else at once: leaves theirs to the other
	void leave(uint8_t level, Connection &to);
	// The other player's gone from the level (or altogether): what's here of
	// theirs is this player's
	void partner_left(GB *gb);
	// The level's map is the other player's now: gives up what's gone in it
	void adopt_map(GB *gb);

	bool is_partners(GB *gb, int slot) const;
	bool partner_has(uint16_t spot) const;

	// Which object is in which slot, for a copy of the whole game
	void write_slots(Writer &message) const;
	void read_slots(GB *gb, Reader &message);

private:
	using Fields = std::array<uint8_t, OBJ_STRUCT_LENGTH>;
	struct Tracked {
		bool used = false, mine = false, transient = false;
		uint16_t id = 0;
		uint16_t turn = 0; // how many times it's changed hands
		uint16_t spot = 0; // its block in the level
		int held = 0; // its owner's using it, for so many frames yet
		bool stood_on = false; // by this player, while it's the other's
		int missing = 0; // frames since the other player last told of it
		Fields fields{};
	};
	struct Theirs {
		uint16_t id, turn;
		bool held;
		Fields fields;
		uint16_t spot() const { return static_cast<uint16_t>(fields[OBJ_UNK_02] << 8 | fields[OBJ_UNK_01]); }
		bool transient() const { return fields[OBJ_FLAGS] & OBJFLAG_TRANSIENT; }
	};
	struct Battle {
		bool known = false;
		uint8_t fighting = 0, boss_state = 0;
		uint16_t music = 0;
		std::array<uint8_t, w1d162 + 1 - w1d140> vars{};
		std::array<uint8_t, wc08d + 1 - wHiddenFigureSCYShake> figure{}; // the Hidden Figure's place on the screen
	};
	struct End {
		uint16_t id, turn;
		bool released;
	};

	static ObjectSlot slot(GB *gb, int n) { return state::Object(gb).slot(n); }
	static Fields fields_of(ObjectSlot object);
	static bool in_reach(GB *gb, const Fields &fields);
	static bool is_carried(uint8_t state);
	Tracked *find(uint16_t id);
	void touched(GB *gb, int n, Connection *to);
	void take(GB *gb, Tracked &object);
	void end(GB *gb, const Tracked &object, uint8_t level, Connection &to);
	void drop(GB *gb, int n);
	bool is_over(uint16_t id, uint16_t turn) const;
	int place_for(GB *gb, const Theirs &object);
	void put(GB *gb, int n, const Theirs &object);
	void apply_ends(GB *gb);
	void apply_battle(GB *gb);
	bool own_any() const;

	bool first_ = true;
	uint16_t next_id_ = 0;
	std::array<Tracked, NUM_OBJECTS> tracked_;
	std::vector<Theirs> theirs_;
	std::map<uint16_t, uint16_t> over_; // objects that ended, on which turn
	std::vector<End> ends_; // told, and not done here yet
	Battle battle_;
};

} // namespace wl3::coop
