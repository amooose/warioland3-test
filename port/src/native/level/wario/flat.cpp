#include "flat.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioSlideGfx, ADDR_WarioSlideGfx, BANK_OAM_16e9d, ADDR_OAM_16e9d, OAM1};
constexpr Animation SQUASHED{ADDR_Frameset_171bd};
constexpr Animation FLATTEN{ADDR_Frameset_1715f};
constexpr Animation STAND_FLAT{ADDR_Frameset_1718b};
constexpr Animation WALK{ADDR_Frameset_17175};
constexpr Animation FLOAT{ADDR_Frameset_17190};
constexpr Animation GLIDE{ADDR_Frameset_171b8, ADDR_Frameset_17186};
constexpr Animation STRETCH{ADDR_Frameset_17193};
constexpr Animation SINK{ADDR_Frameset_1719a};
constexpr Animation STRETCH_UNDERWATER{ADDR_Frameset_171a3};
constexpr Animation LIFTED{ADDR_Frameset_1716c};

// A glide one way, in frames (the entries of the two glide tables)
constexpr uint8_t GLIDE_FRAMES = 40;
constexpr uint8_t LIFT_FRAMES = 50;

} // namespace

// ---------------------------------------------------------------------------
// Squashed

void Flat::enter_squashed_down()
{
	if (mem_.transformation() & TRANSFORMATIONF_PERSISTENT)
		return;
	if (mem_.transformation() == TRANSFORMATION_OWL_WARIO)
		home::release_owl(gb_);

	// Under the object: right under Richtertoffen, who then holds him
	// down, else 8 pixels to its left
	const uint8_t wram_bank = mem_[rWBK];
	mem_[rWBK] = BANK_wObjects;
	const uint16_t object_x = mem_.object(mem_.obj_ptr()).x();
	const bool richtertoffen = (mem_.obj_interaction_type() & INTERACTION_MASK) == OBJ_INTERACTION_RICHTERTOFFEN;
	mem_.wario_state_counter() = richtertoffen ? 0 : 1;
	mem_.wario_x() = static_cast<uint16_t>(object_x - (richtertoffen ? 0 : 8));
	mem_[rWBK] = wram_bank;

	mem_.transformation() = TRANSFORMATION_FLAT_WARIO;
	play_sfx(SFX_01B);
	home::update_level_music(gb_);
	touch_states(TOUCH_BUMP, 0x02);
	zero(mem_.wario_state_cycles(), mem_.grab_state(), mem_.attack_counter(), mem_.jump_vel_index(),
		mem_.is_crouching(), mem_.is_rolling(), mem_.is_smash_attacking());
	mem_.auto_move_state() = 1;
	mem_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	mem_.wario_state() = WST_GETTING_FLAT_AIRBORNE;
	flat_collision_box();
	animate(LOOK, SQUASHED);
}

void Flat::update_squashed_down()
{
	if (room_transition_check())
		return;
	if (mem_.water_interaction()) {
		enter_sinking();
		return;
	}
	move_y(2);
	if (landed())
		enter_flattening();
}

void Flat::enter_flattening()
{
	mem_.wario_state() = WST_GETTING_FLAT;
	zero(mem_.walk_vel_index(), mem_.wario_state_cycles(), mem_.jump_vel_index(), mem_.jump_vel_table(),
		mem_.auto_move_state());
	mem_.is_intangible() = TRUE;
	flat_collision_box();
	animate(FLATTEN);
}

void Flat::update_flattening()
{
	if (!anim_and_ended(OAM1))
		return;
	mem_.is_intangible() = FALSE;
	if (mem_.wario_state_counter())
		enter_held_down();
	else
		enter_standing();
}

void Flat::enter_held_down()
{
	mem_.wario_state() = WST_FLAT_SQUISHED;
	mem_.wario_state_counter() = 0;
}

void Flat::enter_lifted()
{
	mem_.is_intangible() = TRUE;
	mem_.wario_state() = WST_FLAT_SQUISHED_LIFTING;
	mem_.wario_state_counter() = 0;
	animate(LIFTED);
}

void Flat::update_lifted()
{
	anim(OAM1);
	move_y(-1);
	if (inc_counter() < LIFT_FRAMES)
		return;
	mem_.is_intangible() = FALSE;
	fall();
}

// ---------------------------------------------------------------------------
// Flat

void Flat::enter_standing()
{
	mem_.wario_state() = WST_FLAT_IDLING;
	mem_.walk_vel_index() = 0;
	reset_state_counters();
	reset_jump();
	flat_collision_box();
	animate(STAND_FLAT);
}

void Flat::update_standing()
{
	anim(OAM1);
	if (pressed(PAD_A))
		enter_jumping();
	else if (held(PAD_RIGHT | PAD_LEFT))
		enter_walking();
	if (!centre_collision())
		fall();
}

void Flat::enter_walking()
{
	mem_.wario_state() = WST_FLAT_WALKING;
	mem_.sfx_loop_counter() = 0;
	mem_.walk_vel_index() = 0;
	reset_state_counters();
	reset_jump();
	animate(WALK);
	mem_.direction() = held(PAD_RIGHT) ? DIRECTION_RIGHT : DIRECTION_LEFT;
}

void Flat::update_walking()
{
	if (room_transition_check())
		return;
	sfx_loop(10, SFX_FLAT_WALK);
	anim(OAM1);
	walk_by_input();
	if (centre_collision())
		update_pos_y();
	else
		fall();
}

void Flat::walk_by_input()
{
	if (pressed(PAD_A)) {
		enter_jumping();
		return;
	}
	if (!held(PAD_RIGHT | PAD_LEFT)) {
		enter_standing();
		return;
	}
	mem_.direction() = held(PAD_LEFT) ? DIRECTION_LEFT : DIRECTION_RIGHT;
	if (front_collision())
		return;
	walk_with_velocity(facing_right());
	cap_walk(0x04, 0x00);
}

void Flat::enter_jumping()
{
	play_sfx(SFX_01D);
	mem_.wario_state() = WST_FLAT_JUMPING;
	mem_.walk_vel_index() = 0;
	reset_state_counters();
	mem_.jump_vel_index() = 0;
	mem_.jump_vel_table() = held(PAD_UP) ? JUMP_VEL_NORMAL : JUMP_VEL_KNOCK_BACK;
	animate(FLOAT);
	if (mem_.is_on_steppable_object())
		update_jumping();
}

void Flat::update_jumping()
{
	if (room_transition_check())
		return;
	home::apply_jump_velocity(gb_);
	steer();
	home::cap_walk_vel(gb_);
	if (!rising() || up_collision())
		fall();
}

void Flat::fall()
{
	mem_.wario_state() = WST_FLAT_FALLING;
	mem_.walk_vel_index() = 0;
	reset_state_counters();
	mem_.wario_slope_interaction() = 0;
	mem_.jump_vel_index() = 1;
	mem_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	animate(GLIDE);
}

void Flat::update_falling()
{
	if (room_transition_check())
		return;
	if (mem_.water_interaction()) {
		enter_sinking();
		return;
	}
	if (!anim_ended() && anim_and_ended(OAM1)) {
		animate(FLOAT);
		mem_.wario_animation_ended() = TRUE;
	}
	glide();
}

// From side to side, by two tables of how far he goes each frame
void Flat::glide()
{
	const uint8_t frame = mem_.walk_vel_index();
	mem_.walk_vel_index() = frame + 1;
	move_by_dir(ROM(gb_, Data_2b68c)[frame]);

	if (mem_.walk_vel_index() < GLIDE_FRAMES) {
		if (!front_collision()) {
			move_y(ROM(gb_, Data_2b664)[frame]);
			if (!airborne_collision()) {
				down_floor_transition();
				return;
			}
			play_sfx(SFX_020);
			home::trigger_floor_transition(gb_);
			enter_standing();
			return;
		}
		play_sfx(SFX_BUMP);
		flip_dir();
		move_by_dir(3);
	} else if (!held_ahead()) {
		flip_dir();
		mem_.wario_animation_ended() = FALSE;
		animate(GLIDE);
	}
	mem_.walk_vel_index() = 0;
}

void Flat::enter_stretching()
{
	mem_.auto_move_state() = 1;
	mem_.wario_state() = WST_FLAT_STRETCHING;
	flat_collision_box();
	mem_.picked_up_wiggle_counter() = NUM_WIGGLES_TO_ESCAPE;
	reset_state_counters();
	animate(STRETCH);
}

void Flat::update_stretching()
{
	if (!anim_and_ended(OAM1))
		return;
	mem_.auto_move_state() = 0;
	recover();
}

// ---------------------------------------------------------------------------
// In water

void Flat::enter_sinking()
{
	mem_.wario_state() = WST_FLAT_SINKING;
	mem_.walk_vel_index() = 0;
	reset_state_counters();
	reset_jump();
	mem_.is_intangible() = TRUE;
	flat_collision_box();
	animate(SINK);
}

void Flat::update_sinking()
{
	anim(OAM1);
	if (room_transition_check())
		return;
	if (mem_.global_counter() % 16 == 0)
		bubbles();
	if (mem_.global_counter() % 2)
		return;
	move_y(1);
	if (centre_collision())
		enter_stretching_underwater();
}

void Flat::enter_stretching_underwater()
{
	bubbles();
	mem_.wario_state() = WST_FLAT_STRETCHING_UNDERWATER;
	mem_.walk_vel_index() = 0;
	reset_state_counters();
	reset_jump();
	flat_collision_box();
	animate(STRETCH_UNDERWATER);
}

void Flat::update_stretching_underwater()
{
	if (anim_and_ended(OAM1))
		recover_in_water();
}

} // namespace wl3::level::wario
