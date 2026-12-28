// The states every object shares: falling, being bumped, knocked away, held
// and thrown by Wario, vanishing.
//
// They work on the object being updated (wCurObj), as its own class does.
// wCurObjVar2 is its sideways speed, wCurObjVar3 its place in a table of y
// speeds; a table ends in $80, after which its last speed goes on. Heavy
// objects have tables of their own.
#pragma once

#include "../object.hpp"

namespace wl3::level {

constexpr uint8_t TABLE_END = 0x80;
constexpr uint8_t OBJECT_FUNCTIONS_1_BANK = 0x10; // BANK("Object Functions 1"): an object's id counts on from it

class SharedStates : public Object {
public:
	explicit SharedStates(GB *gb) : Object(gb, BANK_UpdateObjects) {}

	enum Side { LEFT, RIGHT };

	// -- Falling (falling.cpp) --
	void fall(); // to its feet
	void fall_standing(); // slower
	void fall_wobbling();
	void rise();
	void start_hop();
	void hop(); // up for a moment, then down
	void start_wobbling(); // to a random side
	void fall_if_no_floor(uint8_t state); // on to it
	// Knocked off a slope, or dropped by Wario
	void start_tumbling(Side side);
	void tumble(Side side);
	// To a side, along an arc; `attacked` by a Wario with garlic, faster
	void fly_in_arc(Side side, bool attacked);

	// -- Bumped by Wario (falling.cpp) --
	void bumped(Side side); // slides, then turns round
	void slide(Side side);

	// -- Bounced off after a throw (throwing.cpp) --
	enum Height { LOW, MIDDLE, HIGH };
	void start_bouncing_off(Side side, Height height);
	void bounce_off(Side side, Height height);
	void bounce_off_by(Side side, uint16_t speeds); // the speeds of its height

	// -- Held and thrown (throwing.cpp) --
	void picked_up(Side facing);
	void held(Side facing);
	void held_for_throw(Side facing); // Wario charges it
	void thrown(Side side);
	void fully_thrown(Side side); // it breaks on what it hits

	// -- Vanishing (falling.cpp) --
	void vanish(bool sfx); // for as long as he's in the room
	void vanish_for_good();

	// -- Movement by tables (movement.cpp) --
	void move_y_by(uint16_t table, bool loop);
	void move_x_by(uint16_t table, bool loop);
	void move_platform_y_by(uint16_t table);
	void move_by_steps(uint16_t start);

protected:
	// y speeds for light and heavy objects, in one page of the ROM
	struct Speeds {
		uint16_t light, heavy;
	};

	// A half of the state pairs
	static uint8_t by_side(Side side, uint8_t left, uint8_t right) { return side == LEFT ? left : right; }
	static Side other(Side side) { return side == LEFT ? RIGHT : LEFT; }

	bool is_heavy() const { return interaction() & HEAVY_OBJ; }
	void no_actions_for(uint8_t frames) { mem_.cur_obj_action() = 1 << NO_ACTIONS_F | frames; }
	void let_go() { flags() &= ~OBJFLAG_GRABBED; }
	void let_go_off_screen(Side side);
	void move_by_var2(Side side);
	void move_y(uint8_t distance) { y() = static_cast<uint16_t>(y() + static_cast<int8_t>(distance)); }
	uint8_t next_y_speed(Speeds speeds);
	uint8_t next_distance(Byte index, uint16_t table, bool loop);
	// The tables are in the engine's bank, whichever the object's is
	uint8_t table_byte(uint16_t addr) const { return RomPtr(gb_, BANK_UpdateObjects, addr)[0]; }

	// Where it is
	uint16_t top() const { return static_cast<uint16_t>(y() - static_cast<uint8_t>(-mem_.cur_obj_coll_box_top())); }
	uint16_t edge(Side side, uint16_t from_x) const;
	uint16_t edge(Side side) const { return edge(side, x()); }

	// The block at a position; what's nonzero is solid, one way or another
	void look_at(uint16_t at_y, uint16_t at_x);
	uint8_t floor() { return hpos_block_down(); }
	uint8_t landing_floor() { return hpos_block_unk1(); }
	uint8_t ground_ahead() { return hpos_block_unk2(); }
	uint8_t ceiling() { return hpos_block_unk3(); }
	bool wall() { return hpos_block_unk4() & 0x0f; }

private:
	void fall_and_land(uint8_t land_state);
	void land_tumbling(Side side);
	void stun(Side side); // by how fast it fell
	void slow_down();
	void become_stars(uint16_t update);

	void drop_held(Side facing);
	void hold_above_wario(Side facing);
	void hold_at(uint16_t at_y, uint16_t at_x);
	void throw_it(Side side);
	void fly_thrown(Side side, bool fully);
	void move_y_thrown(uint16_t steep, uint16_t flat);
	struct Step {
		uint8_t frames, dy, dx;
	};
};

} // namespace wl3::level
