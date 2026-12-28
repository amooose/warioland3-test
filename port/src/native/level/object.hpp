// The levels' objects (src/engine/level/objects), as C++.
//
// The object being updated is copied to wCurObj (an obj_struct) by
// UpdateObject, which calls its update function (wCurObjUpdateFunction)
// and copies it back. Each object is a class over `Object`, which has
// wCurObj's fields and the tools objects share: where Wario is, the ground
// and walls, moving, animating, making other objects.
//
// An update function is still the asm's address, so save states and the
// rest of the game see the same bytes; each is a hook calling the class.
// After one, UpdateObject loads every register before reading it, so the
// hooks clobber them all.
#pragma once

#include "../native.hpp"
#include "../ram.hpp"
#include "../routines.hpp"
#include "../home/object_mechanics.hpp"
#include "../home/pals.hpp"
#include "../home/memory.hpp"
#include "../home/floor_transition.hpp"
#include "../home/sprites.hpp"
#include "../home/system.hpp"
#include "../home/wario.hpp"
#include <initializer_list>

namespace wl3::level {

// A homejp state wrapper (Func_3173 to Func_3407, ObjState_*) run plain:
// false if `wrapper` isn't one (object_engine/hooks.cpp)
bool object_state(GB *gb, uint16_t wrapper);
// A particle (PARTICLE_*) at hPos, or in a block of the map (particles.hpp)
void create_particle(GB *gb, uint8_t id);
void create_particle_in_block(GB *gb, uint16_t block, uint8_t id);
// _CreateObjectFromCurObjPos: an object from its creation data, at wCurObj's position
void create_object_from_cur_obj_pos(GB *gb, uint16_t params);
// _CreateObjectAtRelativePos: the same, at the data's offset from wCurObj
void create_object_at_relative_pos(GB *gb, uint16_t params);
// collisions.cpp's block checks (see collisions.hpp)
uint8_t check_block(GB *gb, uint8_t points);
uint8_t check_block_beside(GB *gb, bool right);
uint8_t check_wario_bottom(GB *gb, bool right);
// SpawnObject: index = its wObjDataPointers entry, at = its object map entry
void spawn_object(GB *gb, uint8_t index, uint16_t at);
// The object's place in the level map, from its OBJ_UNK_02 at `at`:
void despawn_object(GB *gb, uint16_t at); // DespawnObject
void set_object_block(GB *gb, uint16_t at, uint8_t nybble); // Func_ba42
void clear_object_block(GB *gb, uint16_t at); // Func_bb2d
// The object engine's movement tables and counts (object_engine/):
// _ApplyObjX/YMovement(_Loop) (by OBJ_VAR_2 / OBJ_VAR_3), _ApplyObjSet-
// Movement, Func_63209 (a platform's y movement, carrying Wario),
// _CountActiveTransientObjects and Func_632ac (the transient objects
// with the current one's id)
void apply_obj_movement(GB *gb, bool x, uint16_t table, bool loop);
void apply_obj_set_movement(GB *gb, uint16_t start);
void move_platform_y(GB *gb, uint16_t table);
uint8_t count_active_transient_objects(GB *gb);
uint8_t count_same_transient_objects(GB *gb);

// For a hook entered partway through an update function, where the asm finds
// the object through h (or a field of it through hl): always wCurObj's in
// play, so a sample with another isn't one.
inline void through_h(GB *gb)
{
	if (gb->test.active && gb->cpu.h != wCurObj >> 8)
		gb->test.unrealistic = true;
}
inline void through_h(GB *gb, uint16_t field)
{
	if (gb->test.active && REG_HL(gb) != field)
		gb->test.unrealistic = true;
}

class Object {
public:
	explicit Object(GB *gb) : gb_(gb), mem_(gb), wram_(gb), routines_(gb) {}
	// an object whose code is in code_bank: its ROM data read from there
	// (the bank the asm has mapped as it runs), whatever is mapped
	Object(GB *gb, uint8_t code_bank) : gb_(gb), mem_(gb, code_bank), wram_(gb), routines_(gb, code_bank) {}

protected:
	// an input the game never gives (a state out of a jumptable's range)
	void unrealistic()
	{
		if (gb_->test.active)
			gb_->test.unrealistic = true;
	}

	// wCurObj's fields
	uint8_t &flags() const { return mem_.cur_obj_flags(); }
	uint8_t &substate() const { return mem_.cur_obj_sub_state(); }
	uint8_t &state() const { return mem_.cur_obj_state(); }
	uint8_t &state_duration() const { return mem_.cur_obj_state_duration(); }
	uint8_t &frame() const { return mem_.cur_obj_frame(); }
	uint8_t &frame_duration() const { return mem_.cur_obj_frame_duration(); }
	uint8_t &interaction() const { return mem_.cur_obj_interaction_type(); }
	uint8_t &screen_x() const { return mem_.cur_obj_screen_x_pos(); }
	uint8_t &screen_y() const { return mem_.cur_obj_screen_y_pos(); }
	uint8_t &var1() const { return mem_.cur_obj_var1(); }
	uint8_t &var2() const { return mem_.cur_obj_var2(); }
	uint8_t &var3() const { return mem_.cur_obj_var3(); }
	Little16 &y() const { return mem_.cur_obj_y(); }
	Little16 &x() const { return mem_.cur_obj_x(); }

	// -- Sides --
	enum Side { LEFT, RIGHT };
	static Side other(Side side) { return side == LEFT ? RIGHT : LEFT; }
	// (states mostly come in pairs)
	static uint8_t by_side(Side side, uint8_t left, uint8_t right) { return side == LEFT ? left : right; }

	bool facing_right() const { return substate() & OBJSUBFLAG_HDIR; }
	Side facing() const { return facing_right() ? RIGHT : LEFT; }
	void face(Side side)
	{
		if (side == RIGHT)
			substate() |= OBJSUBFLAG_HDIR;
		else
			substate() &= ~OBJSUBFLAG_HDIR;
	}
	void turn_round() { substate() ^= OBJSUBFLAG_HDIR; }

	// -- Where Wario is, on the screen --
	bool left_of_wario() const { return on_screen(screen_x()) < on_screen(mem_.wario_screen_x_pos()); }
	bool right_of_wario() const { return on_screen(screen_x()) > on_screen(mem_.wario_screen_x_pos()); }
	bool above_wario() const { return on_screen(screen_y()) < on_screen(mem_.wario_screen_y_pos()); }
	Side wario_side() const { return left_of_wario() ? RIGHT : LEFT; }
	// How far right of him and below him, wrapping round
	uint8_t dx_from_wario() const { return static_cast<uint8_t>(screen_x() - mem_.wario_screen_x_pos()); }
	uint8_t dy_from_wario() const { return static_cast<uint8_t>(screen_y() - mem_.wario_screen_y_pos()); }
	static bool within(uint8_t difference, uint8_t distance)
	{
		return difference < distance || difference >= static_cast<uint8_t>(-distance);
	}
	bool wario_level(uint8_t distance) const { return within(dy_from_wario(), distance); } // within it, up or down
	bool wario_near(uint8_t distance) const { return within(dx_from_wario(), distance); } // to the sides

	// -- The blocks round it --
	// Looks at the block at a position; the others return what's there,
	// nonzero if it's solid, one way or another
	void look_at(int at_y, int at_x)
	{
		mem_.pos_y() = static_cast<uint16_t>(at_y);
		mem_.pos_x() = static_cast<uint16_t>(at_x);
	}
	uint8_t floor() { return hpos_block_down(); }
	uint8_t landing_floor() { return hpos_block_unk1(); }
	uint8_t ground_ahead() { return hpos_block_unk2(); }
	uint8_t ceiling() { return hpos_block_unk3(); }
	uint8_t solid() { return hpos_block_unk4(); }
	bool wall() { return solid() & 0x0f; }
	void stand_on_floor() { y() = mem_.pos_y(); } // the one it looked at

	// A frame of the state's; true at the end
	bool count_down()
	{
		state_duration() = state_duration() - 1;
		return !state_duration();
	}
	void set_update(uint16_t f) // high byte first, as the asm
	{
		mem_.current_object().update_function().hi() = f >> 8;
		mem_.cur_obj_update_function() = f & 0xff;
	}
	// -- The collision box, from its position --
	void set_sides(int left, int right)
	{
		mem_.cur_obj_coll_box_left() = static_cast<uint8_t>(left);
		mem_.cur_obj_coll_box_right() = static_cast<uint8_t>(right);
	}
	void set_box(int top, int bottom, int left, int right)
	{
		set_top(top);
		set_bottom(bottom);
		set_sides(left, right);
	}
	void set_top(int top) { mem_.cur_obj_coll_box_top() = static_cast<uint8_t>(top); }
	void set_bottom(int bottom) { mem_.cur_obj_coll_box_bottom() = static_cast<uint8_t>(bottom); }
	// keeps HEAVY_OBJ
	void set_interaction(uint8_t type) { interaction() = (interaction() & HEAVY_OBJ) | type; }

	// Wario can't do anything to it, for some frames
	void no_actions_for(uint8_t frames) { mem_.cur_obj_action() = 1 << NO_ACTIONS_F | frames; }
	void no_actions() { no_actions_for(1); }

	// home routines
	void set_frameset(uint16_t frameset); // SetObjectFramesetPtr (plain: leaves no registers)
	// home's MoveObject* (1 pixel) and MoveObject*ByVar2, plain: they leave
	// no registers (the asm leaves hl in wCurObj and b = var2; callers that
	// want those use the addresses and var2())
	void move_left() { home::move_object_x(gb_, -1); }
	void move_right() { home::move_object_x(gb_, 1); }
	void move_up() { home::move_object_y(gb_, -1); }
	void move_down() { home::move_object_y(gb_, 1); }
	void move(Side side) { home::move_object_x(gb_, side == RIGHT ? 1 : -1); }
	void move_fast(Side side) { home::move_object_x(gb_, side == RIGHT ? 2 : -2); }
	void move_up_fast() { home::move_object_y(gb_, -2); }
	void move_down_fast() { home::move_object_y(gb_, 2); }
	// Every other frame: right and down on even ones, left and up on odd
	bool odd_frame() const { return mem_.global_counter() & 1; }
	void move_slowly(Side side)
	{
		if (odd_frame() == (side == LEFT))
			move(side);
	}
	void move_up_slowly()
	{
		if (odd_frame())
			move_up();
	}
	void move_down_slowly()
	{
		if (!odd_frame())
			move_down();
	}
	void move_left_by_var2() { home::move_object_x(gb_, -var2()); }
	void move_right_by_var2() { home::move_object_x(gb_, var2()); }
	void move_up_by_var2() { home::move_object_y(gb_, -var2()); }
	void move_down_by_var2() { home::move_object_y(gb_, var2()); }
	// A home routine by address, plain where the objects call it plain:
	// MoveObject* (1 pixel, _Fast 2, _Slow 1 every other frame: right and
	// down on even frames, left and up on odd ones; ByVar2 by var2), the
	// homejp state wrappers (object_state), DecrementRemainingBossHits and
	// the floor transitions (which no object reads a or c of).
	// Anything else is called.
	void call_home(uint16_t routine);
	// MoveWarioRight / Left / Down / Up (by address): Wario and the camera
	// moved n pixels (the asm's b, which no object reads after)
	void move_wario(uint16_t routine, uint8_t n);
	void move_wario_right(uint8_t n) { home::move_wario_x(gb_, n); }
	void move_wario_left(uint8_t n) { home::move_wario_x(gb_, -n); }
	void move_wario_down(uint8_t n) { home::move_wario_y(gb_, n); }
	void move_wario_up(uint8_t n) { home::move_wario_y(gb_, -n); }
	// DecrementRemainingBossHits: a boss's hits left (the substate's low
	// nibble) down one, unless it's the last
	void decrement_boss_hits()
	{
		if ((substate() & 0x0f) != 1)
			substate() = static_cast<uint8_t>(substate() - 1);
	}
	// The block at hPos through ProcessBlock, by the collision points it's
	// processed with (Func_3513 and the like: homecalls of collisions.asm's
	// routines): the block function's result. The CPU keeps the rest of the
	// block function's registers, which some objects read on.
	uint8_t hpos_block(uint8_t bank, uint16_t wrapper, uint8_t points)
	{
		uint8_t r = 0;
		homecall(bank, wrapper, [&] { r = level::check_block(gb_, points); });
		return r;
	}
	uint8_t hpos_block_unk4() { return hpos_block(BANK_Func_19bc3, ADDR_Func_3513, COLLISION_UNK4); }
	uint8_t hpos_block_unk1() { return hpos_block(BANK_Func_19b7b, ADDR_Func_352b, COLLISION_UNK1); }
	uint8_t hpos_block_down() { return hpos_block(BANK_Func_19b51, ADDR_Func_3543, COLLISION_DOWN); }
	uint8_t hpos_block_unk3() { return hpos_block(BANK_Func_19b9b, ADDR_Func_358b, COLLISION_UNK3); }
	uint8_t hpos_block_unk2() { return hpos_block(BANK_Func_19b8b, ADDR_Func_35a3, COLLISION_UNK2); }
	// Func_19706 / Func_19713 (farcalled): Wario's bottom-right / -left
	// collision, as Wario; nonzero when he collides
	uint8_t wario_bottom_collision(bool right)
	{
		uint8_t r = 0;
		routines_.in_bank(right ? BANK_Func_19706 : BANK_Func_19713, right ? ADDR_Func_19706 : ADDR_Func_19713,
			[&] { r = level::check_wario_bottom(gb_, right); });
		return r;
	}
	// ProcessBlockOnRight / Left: the block beside the one at wBlockPtr
	uint8_t block_beside(bool right)
	{
		uint8_t r = 0;
		if (right)
			homecall(BANK__ProcessBlockOnRight, ADDR_ProcessBlockOnRight, [&] { r = level::check_block_beside(gb_, true); });
		else
			homecall(BANK__ProcessBlockOnLeft, ADDR_ProcessBlockOnLeft, [&] { r = level::check_block_beside(gb_, false); });
		return r;
	}
	// The movement tables (bc): the next velocity at var3 (y) or var2 (x),
	// staying on the last entry, or the _Loop ones starting over
	// The homecall macro around a plain fn: bank mapped, then the caller's
	// again (the wrapper's address standing for home code's)
	template <class F>
	void homecall(uint8_t bank, uint16_t wrapper, F fn)
	{
		uint8_t saved = mem_.rom_bank();
		home::bankswitch(gb_, bank, wrapper);
		fn();
		home::bankswitch(gb_, saved, wrapper);
	}
	// ApplyObjY/XMovement(_Loop): the y or x position by the next step of
	// the movement table (the _Loop ones start over at its end)
	void apply_movement(uint16_t wrapper, uint8_t bank, bool x, uint16_t table, bool loop)
	{
		homecall(bank, wrapper, [&] { level::apply_obj_movement(gb_, x, table, loop); });
	}
	void apply_y_movement(uint16_t table) { apply_movement(ADDR_ApplyObjYMovement, BANK__ApplyObjYMovement, false, table, false); }
	void apply_y_movement_loop(uint16_t table) { apply_movement(ADDR_ApplyObjYMovement_Loop, BANK__ApplyObjYMovement_Loop, false, table, true); }
	void apply_x_movement(uint16_t table) { apply_movement(ADDR_ApplyObjXMovement, BANK__ApplyObjXMovement, true, table, false); }
	void apply_x_movement_loop(uint16_t table) { apply_movement(ADDR_ApplyObjXMovement_Loop, BANK__ApplyObjXMovement_Loop, true, table, true); }
	// ApplyObjSetMovement: the set movement starting at `start`
	void apply_set_movement(uint16_t start)
	{
		homecall(BANK__ApplyObjSetMovement, ADDR_ApplyObjSetMovement, [&] { level::apply_obj_set_movement(gb_, start); });
	}
	// Func_34fc: a platform's y movement by the table, carrying Wario
	void platform_y_movement(uint16_t table)
	{
		homecall(BANK_Func_63209, ADDR_Func_34fc, [&] { level::move_platform_y(gb_, table); });
	}
	// CountActiveTransientObjects: how many active transient objects
	uint8_t active_transient_objects()
	{
		uint8_t n = 0;
		homecall(BANK__CountActiveTransientObjects, ADDR_CountActiveTransientObjects,
			[&] { n = level::count_active_transient_objects(gb_); });
		return n;
	}
	// Func_3444: how many transient objects share this one's id
	uint8_t same_transient_objects()
	{
		uint8_t n = 0;
		homecall(BANK_Func_632ac, ADDR_Func_3444, [&] { n = level::count_same_transient_objects(gb_); });
		return n;
	}
	// a new object from its creation data (bc), at the data's offset from
	// this one, or where this one is
	void create_object_at_offset(uint16_t params)
	{
		homecall(BANK__CreateObjectAtRelativePos, ADDR_CreateObjectAtRelativePos,
			[&] { level::create_object_at_relative_pos(gb_, params); });
	}
	void create_object_here(uint16_t params)
	{
		homecall(BANK__CreateObjectFromCurObjPos, ADDR_CreateObjectFromCurObjPos,
			[&] { level::create_object_from_cur_obj_pos(gb_, params); });
	}
	// DoGroundShake: the ground shakes for `frames` (b), unless it already does
	void ground_shake(uint8_t frames)
	{
		home::do_ground_shake(gb_, frames);
	}
	// CopyAndApplyOBPals: count OB palettes from src to dest (wTempPals2's)
	// and applied from OB palette `first`
	void copy_and_apply_ob_pals(uint16_t src, uint16_t dest, uint8_t count, uint8_t first)
	{
		home::copy_and_apply_ob_pals(gb_, src, dest, count, first, mem_.code_bank());
	}
	// SetBGPals / SetOBPals, BlackOutBGPals / BlackOutOBPals: count
	// palettes from palette `first`, from src or black
	void set_bg_pals(uint16_t src, uint8_t count, uint8_t first) { home::set_pals(gb_, true, src, count, first, nullptr, mem_.code_bank()); }
	void set_ob_pals(uint16_t src, uint8_t count, uint8_t first) { home::set_pals(gb_, false, src, count, first, nullptr, mem_.code_bank()); }
	void black_out_bg_pals(uint8_t count, uint8_t first) { home::black_out_pals(gb_, true, count, first); }
	void black_out_ob_pals(uint8_t count, uint8_t first) { home::black_out_pals(gb_, false, count, first); }
	// CreateParticle (farcalled): particle `id` at hYPos / hXPos
	// Func_ba42: this object's entry in the level map becomes `nybble`
	void set_block_object(uint8_t nybble);
	void particle(uint8_t id)
	{
		routines_.in_bank(BANK_CreateParticle, ADDR_CreateParticle, [&] { create_particle(gb_, id); });
	}
	void vanish() { call_home(ADDR_Func_3173); } // puff, then Func_4c860 despawns it
	void one_way_platform() { home::set_one_way_platform_action(gb_); }
	void despawn(); // DespawnObject, with hl = wCurObjUnk02
	void collect(); // Func_bb2d, with hl = wCurObjUnk02
	// the usual start: visible, no collision, initialised; its update
	// function and frameset
	void start(uint16_t update, uint16_t frameset);
	void play_sfx(uint16_t sfx) { wl3::play_sfx(mem_, sfx); }
	// on the last tick of the given frame of the animation
	bool frame_ending(uint8_t f) const { return frame() == f && frame_duration() == 1; }

	// On the screen, or up to 42 pixels off it
	static uint8_t on_screen(uint8_t pos) { return static_cast<uint8_t>(pos + 42); }

	GB *gb_;
	Memory mem_;
	Wram wram_;
	Routines routines_;
};

} // namespace wl3::level
