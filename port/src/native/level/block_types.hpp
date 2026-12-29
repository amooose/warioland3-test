// What each kind of block does when Wario or an object touches it: solid,
// free, water and currents, slopes, ladders, spikes, doors and pipes, and
// the blocks that break (alone, or four together as one big block).
//
// A level's wBlockFunctionTable has each block's function in the asm;
// touch() finds its kind by that address (block_table.cpp).
#pragma once

#include "level_part.hpp"

namespace wl3::level {

// Which point of his box, or an object's, touches the block
// (wCollisionPoints)
enum Point : uint8_t {
	FEET = COLLISION_DOWN,
	LANDING = COLLISION_UNK1,
	FEET_SIDE = COLLISION_UNK2,
	HEAD_SIDE = COLLISION_UNK3,
	FRONT = COLLISION_UNK4,
	HEAD = COLLISION_UNK5,
	LANDING_SIDE = COLLISION_UNK6,
	BODY = COLLISION_UNK7,
};

class BlockTypes : public LevelPart {
public:
	// What touching a block does: nothing, or something that stops him.
	// Fire has a result of its own.
	using Touch = uint8_t;
	enum : Touch { FREE = 0, SOLID = 1, SLOPED = 0x10 };

	struct Kind {
		uint16_t address; // of the asm's function
		int16_t replacement; // the block it becomes, or KEEP: as it was
		Touch (*touch)(BlockTypes &);
	};
	enum : int16_t { KEEP = -1 };
	static const Kind *find(uint16_t address); // null if there's none

	// replacement: for the kinds that don't have their own
	BlockTypes(GB *gb, uint8_t replacement) : LevelPart(gb, BANK_ProcessBlock), replacement_(replacement) {}

	Touch touch(); // the block at wBlockPtr
	Touch touch_as(uint16_t address);
	uint8_t replacement() const { return replacement_; }

	// -- Free and solid --
	Touch free(uint8_t kind = 0); // (kind: wUnused_c18d)
	Touch free_block() { return free(); }
	Touch solid();
	Touch floor(); // from above
	Touch floor_for_objects();
	Touch slippery(Touch (BlockTypes::*ground)());
	Touch cloud(bool there) { return there ? floor() : free(); }
	uint8_t cloud_frame() const { return animation_.pal_cycle_index(); }
	Touch small_gap();
	bool wario() const { return blocks_state_.block_func_wario_flag(); }

	// -- Slopes --
	enum Rise { RISES_RIGHT, RISES_LEFT };
	Touch slope(Rise rise);
	Touch above_slope(Rise rise);
	Touch below_slope(Rise rise);
	Touch on_slope(Rise rise);

	// -- What he's in --
	Touch water();
	Touch current(uint8_t direction);
	Touch water_surface();
	Touch sand() { return in(wario_.is_in_sand(), TRUE); }
	Touch shallow_water() { return in(blocks_state_.water_interaction(), NON_SUBMERSIBLE_WATER); }
	Touch fence();
	Touch air_current();
	Touch ladder();
	Touch ladder_to_room(uint8_t transition);
	Touch on_ladder_top(); // the floor over a ladder

	// -- What hurts or changes him --
	Touch spike(Touch (BlockTypes::*block)());
	Touch water_spike();
	Touch fire();
	Touch light();
	Touch vampire_wall();
	Touch invisibility_ends();

	// -- Ways out --
	Touch down_pipe(bool left_half);
	Touch up_pipe(bool left_half);
	Touch enter_pipe(bool down);
	Touch door(uint8_t transition, bool even_slipping);
	Touch underwater_door(uint8_t transition);
	Touch swimming_exit(uint8_t transition);
	Touch enter_door();
	Touch treasure_door();
	Touch way_out(uint8_t transition, Touch (BlockTypes::*block)());

	// -- What breaks --
	Touch toggle_switch();
	Touch cracked();
	Touch cracked_with_coin();
	Touch strong(); // takes garlic
	Touch doughnut(); // Fat Wario lands on it
	Touch enemy_block(); // a thrown enemy hits it
	Touch bonfire(); // Hot Wario burns it
	Touch yarn(); // Ball o' String Wario rolls into it

	// A quarter of a big block. Breaking one breaks the others: `other` is
	// where the next one is (LevelFrame::step_to_next_block).
	Touch big_cracked(uint8_t other);
	Touch big_strong(uint8_t other);
	Touch big_snow(uint8_t other, bool whole_snowball);
	Touch big_yarn(uint8_t other);

	// The steps of breaking
	Touch break_free();
	Touch break_and_stop();
	Touch break_first(); // of a big block's quarters
	Touch break_first_strong();
	Touch break_next();
	Touch break_by_object();
	void spill(uint16_t block, bool colour_coin); // debris, and maybe a coin

private:
	static uint16_t in_block(uint16_t pos) { return pos & 0x0f; }
	bool at(uint8_t points) const { return blocks_state_.collision_points() & points; }
	bool wario_in() const { return wario() && at(BODY); }
	uint8_t become() const { return wario_.transformation(); }
	bool pressed_up() const { return input_.pressed() & PAD_UP; }

	Touch in(Byte var, uint8_t value);
	Touch use_pipe(bool down, bool left_half);
	void stand_facing_away(uint16_t frameset);
	void set_slope(uint8_t slope);
	void put_on_slope(uint8_t height);

	bool attacks_side() const { return wario_.attack_counter() || wario_.is_rolling(); }
	bool smashes_head() const
	{
		return progress_.power_up_level() >= HEAD_SMASH_HELMET && (wario_.jump_vel_table() || wario_.swim_vel_index());
	}
	bool breaks_cracked() const;
	bool breaks_strong(bool rolls_through) const;
	Touch break_cracked(bool colour_coin);
	Touch stop_unless_strong();

	void remember();
	uint16_t replace();
	void replace_and_spill() { spill(replace(), false); }
	enum Broken { NO, TOUCHED, NEXT };
	Broken breaking_big(uint8_t other);
	bool robo_mouse_passes() const { return blocks_state_.block_func_special_collision() == COLLISION_ROBO_MOUSE_FREE; }
	bool robo_mouse_breaks() const { return blocks_state_.block_func_special_collision() == COLLISION_ROBO_MOUSE_BREAK; }

	uint8_t replacement_;
	state::Sound sound_{gb_};
};

// The block at wBlockPtr. b: see BlockTypes' constructor
uint8_t process_block(GB *gb, uint8_t b);

} // namespace wl3::level
