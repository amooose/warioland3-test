// What all of Wario's states are made of: his collisions, moves, graphics
// and animation.
#pragma once

#include "../../home/floor_transition.hpp"
#include "../../home/memory.hpp"
#include "../../home/pals.hpp"
#include "../../home/sprites.hpp"
#include "../../home/system.hpp"
#include "../../home/wario.hpp"
#include "../../routines.hpp"
#include "../collisions.hpp"
#include "../object.hpp"
#include "transitions.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

// The banks of his sprites and framesets
constexpr uint8_t OAM1 = BANK_OAM_14000; // BANK("Wario OAM 1")
constexpr uint8_t OAM2 = BANK_OAM_1fc000; // BANK("Wario OAM 2")
constexpr uint8_t OAM3 = BANK_OAM_1dc000; // BANK("Wario OAM 3")

class WarioMoves {
protected:
	// code_bank: where the original's code is, which its tables are read from
	WarioMoves(GB *gb, uint8_t code_bank)
		: gb_(gb), mem_(gb, code_bank), routines_(gb, code_bank) {}

	GB *gb_;
	Memory mem_;
	state::Blocks blocks_state_{gb_};
	state::Camera camera_{gb_};
	state::Game game_{gb_};
	state::Input input_{gb_};
	state::Interaction interaction_{gb_};
	state::Object object_{gb_};
	state::Progress progress_{gb_};
	state::Room room_{gb_};
	state::Sound sound_{gb_};
	state::VBlank vblank_{gb_};
	state::Wario wario_{gb_};
	Display display_{gb_};
	Routines routines_;

	void play_sfx(uint16_t sfx)
	{
		sound_.sfx() = sfx;
	}

	// Wario's collision checks: the result the asm leaves in b
	uint8_t centre_collision() { return check_centre_collision(gb_); }
	uint8_t front_collision() { return check_front_collision(gb_); }
	uint8_t up_collision() { return check_up_collision(gb_); }
	uint8_t airborne_collision()
	{
		return check_airborne_collision(gb_);
	}

	// Func_19741 / Func_197b1: the bottom collision at the box's right or
	// left edge, breaking blocks
	uint8_t side_collision(bool right)
	{
		if (right)
			return check_right_collision(gb_);
		return check_left_collision(gb_);
	}

	// wDMASourceBank/Ptr = gfx, call LoadWarioGfx
	void load_gfx(uint8_t bank, uint16_t ptr)
	{
		vblank_.dma_source_bank() = bank;
		vblank_.dma_source_ptr() = ptr;
		home::load_wario_gfx(gb_);
	}
	void set_oam(uint8_t bank, uint16_t ptr)
	{
		wario_.oam_bank() = bank;
		wario_.oam_ptr() = ptr;
	}
	void set_frameset(uint16_t ptr)
	{
		wario_.frameset_ptr() = ptr;
	}
	// UpdateWarioAnimation, its framesets in bank
	void anim(uint8_t bank)
	{
		home::update_wario_animation(gb_, bank);
	}
	void set_pal(uint16_t pals) { home::set_wario_pal(gb_, pals); } // SetWarioPal

	void collision_box(int8_t bottom, int8_t top, int8_t left, int8_t right)
	{
		wario_.collision_box_bottom() = static_cast<uint8_t>(bottom);
		wario_.collision_box_top() = static_cast<uint8_t>(top);
		wario_.collision_box_left() = static_cast<uint8_t>(left);
		wario_.collision_box_right() = static_cast<uint8_t>(right);
	}
	// Wario's y from hYPos (where the last check left the point)
	void update_pos_y()
	{
		wario_.y() = blocks_state_.pos_y();
	}
	// hPos = Wario's position
	void get_pos()
	{
		blocks_state_.pos_y() = wario_.y();
		blocks_state_.pos_x() = wario_.x();
	}
	// a particle at hPos (CreateParticle takes it in b)
	void particle(uint8_t id)
	{
		create_particle(gb_, id);
	}
	void particle_at_wario(uint8_t id)
	{
		get_pos();
		particle(id);
	}
	// the sfx every reload frames
	void sfx_loop(uint8_t reload, uint16_t sfx)
	{
		uint8_t v = sound_.sfx_loop_counter();
		sound_.sfx_loop_counter() = static_cast<uint8_t>(v - 1);
		if (v >= 1)
			return;
		sound_.sfx_loop_counter() = reload;
		play_sfx(sfx);
	}
	bool room_transition() const { return room_.transition_param(); }
	bool still_in(uint8_t state) const { return wario_.state() == state; }
	// Func_19b25 / the room transition check; true if it started one
	bool room_transition_check()
	{
		check_body<4>(gb_);
		if (room_transition()) {
			home::trigger_room_transition(gb_);
			return true;
		}
		return false;
	}
	// the room transition check, then back to normal Wario in water; true
	// if either happened
	bool transition_or_water()
	{
		if (room_transition_check())
			return true;
		if (blocks_state_.water_interaction()) {
			home::recover_from_transformation(gb_);
			return true;
		}
		return false;
	}
	// UpdateWarioAnimation in OAM bank `bank`: true once it has ended
	bool anim_and_ended(uint8_t bank)
	{
		anim(bank);
		return anim_ended();
	}
	// cap wWalkVelIndex at max (to v)
	void cap_walk(uint8_t max, uint8_t v)
	{
		if (wario_.walk_vel_index() >= max)
			wario_.walk_vel_index() = v;
	}
	// The transformations' d-pad walk: false if neither way is held; else
	// *turn when it points away from wDirection (which then takes it), or
	// WalkIfPossible_Right / Left.
	bool walk_or_turn(bool *turn)
	{
		uint8_t pad = input_.down();
		if (pad & PAD_RIGHT) {
			*turn = !facing_right();
			if (*turn)
				wario_.direction() = DIRECTION_RIGHT;
			else
				go(gb_, WALK_IF_POSSIBLE_RIGHT);
		} else if (pad & PAD_LEFT) {
			*turn = wario_.direction() != DIRECTION_LEFT;
			if (*turn)
				wario_.direction() = DIRECTION_LEFT;
			else
				go(gb_, WALK_IF_POSSIBLE_LEFT);
		} else {
			return false;
		}
		return true;
	}
	// the jump velocity table's entry for wJumpVelIndex
	uint8_t jump_vel(uint16_t table) const { return mem_[static_cast<uint16_t>(table + wario_.jump_vel_index())]; }
	// Wario moves by the jump velocity table (JumpVelTable_Normal) at wJumpVelIndex, up or down
	// (MoveWarioUp / Down); rising, the index just goes up, else it stops
	// at MAX_JUMP_VEL_INDEX. True if he rose.
	bool jump_vel_move(uint16_t table = rom::JUMP_VEL_TABLE_NORMAL.addr)
	{
		uint8_t v = jump_vel(table);
		uint8_t index = static_cast<uint8_t>(wario_.jump_vel_index() + 1);
		if (v & 0x80) {
			move_y(-static_cast<uint8_t>(-v)); // cpl / inc a
			wario_.jump_vel_index() = index;
			return true;
		}
		move_y(v);
		wario_.jump_vel_index() = index >= MAX_JUMP_VEL_INDEX ? MAX_JUMP_VEL_INDEX : index;
		return false;
	}
	bool anim_ended() const { return wario_.animation_ended(); }
	bool facing_right() const { return wario_.direction(); }

	uint8_t floor_for_y_pos() const { return home::floor_for_y_pos(gb_); } // GetFloorForYPos
	// after moving down, the floor transition down if the camera does
	// transitions and Wario went past his floor
	void down_floor_transition() { home::handle_downwards_floor_transition(gb_); }
	// after moving up, the floor transition up (true if it started)
	bool up_floor_transition() { return home::handle_upwards_floor_transition(gb_); }
	// ApplyWalkVelocity_Right / Left, then MoveWarioRight / Left by it: how
	// far Wario moved
	uint8_t walk_with_velocity(bool right)
	{
		uint8_t vel = home::apply_walk_velocity(gb_, right);
		move_x(right ? vel : -vel);
		return vel;
	}
	// IsOnSlipperyGround: true if either foot is on slippery ground
	bool on_slippery_ground() { return home::is_on_slippery_ground(gb_); }

	void move_x(int delta) { home::move_wario_x(gb_, delta); }
	void move_y(int delta) { home::move_wario_y(gb_, delta); }
	// MoveWarioRight / Left by the direction
	void move_by_dir(int n) { move_x(facing_right() ? n : -n); }
	void center_on_ladder() { wario_.x().lo() = static_cast<uint8_t>((wario_.x().lo() & 0xf0) + 0x08); }
	// ld hl, wWarioStateCounter / inc [hl]: the new count
	uint8_t inc_counter()
	{
		uint8_t v = static_cast<uint8_t>(wario_.state_counter() + 1);
		wario_.state_counter() = v;
		return v;
	}
	void reset_anim() { zero(wario_.frame_duration(), wario_.animation_frame()); }
	void touch_states(uint8_t t, uint8_t ca94)
	{
		wario_.touch_state() = t;
		wario_.sting_touch_state() = t;
		wario_.spike_reaction() = ca94;
	}
	// the new direction
	uint8_t flip_dir()
	{
		uint8_t dir = wario_.direction() ^ 1;
		wario_.direction() = dir;
		return dir;
	}
};

} // namespace wl3::level::wario
