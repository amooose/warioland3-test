#include "flat.hpp"
#include "../../data/level/wario/flat.hpp"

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
	if (wario_.transformation() & TRANSFORMATIONF_PERSISTENT)
		return;
	if (wario_.transformation() == TRANSFORMATION_OWL_WARIO)
		home::release_owl(gb_);

	// Under the object: right under Richtertoffen, who then holds him
	// down, else 8 pixels to its left
	const uint16_t object_x = object_.at(object_.ptr()).x();
	const bool richtertoffen = (interaction_.interaction_type() & INTERACTION_MASK) == OBJ_INTERACTION_RICHTERTOFFEN;
	wario_.state_counter() = richtertoffen ? 0 : 1;
	wario_.x() = static_cast<uint16_t>(object_x - (richtertoffen ? 0 : 8));

	wario_.transformation() = TRANSFORMATION_FLAT_WARIO;
	play_sfx(SFX_01B);
	home::update_level_music(gb_);
	touch_states(TOUCH_BUMP, 0x02);
	zero(wario_.state_cycles(), wario_.grab_state(), wario_.attack_counter(), wario_.jump_vel_index(),
		wario_.is_crouching(), wario_.is_rolling(), wario_.is_smash_attacking());
	wario_.auto_move_state() = 1;
	wario_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	wario_.state() = WST_GETTING_FLAT_AIRBORNE;
	flat_collision_box();
	animate(LOOK, SQUASHED);
}

void Flat::update_squashed_down()
{
	if (room_transition_check())
		return;
	if (blocks_state_.water_interaction()) {
		enter_sinking();
		return;
	}
	move_y(2);
	if (landed())
		enter_flattening();
}

void Flat::enter_flattening()
{
	wario_.state() = WST_GETTING_FLAT;
	zero(wario_.walk_vel_index(), wario_.state_cycles(), wario_.jump_vel_index(), wario_.jump_vel_table(),
		wario_.auto_move_state());
	wario_.is_intangible() = TRUE;
	flat_collision_box();
	animate(FLATTEN);
}

void Flat::update_flattening()
{
	if (!anim_and_ended(OAM1))
		return;
	wario_.is_intangible() = FALSE;
	if (wario_.state_counter())
		enter_held_down();
	else
		enter_standing();
}

void Flat::enter_held_down()
{
	wario_.state() = WST_FLAT_SQUISHED;
	wario_.state_counter() = 0;
}

void Flat::enter_lifted()
{
	wario_.is_intangible() = TRUE;
	wario_.state() = WST_FLAT_SQUISHED_LIFTING;
	wario_.state_counter() = 0;
	animate(LIFTED);
}

void Flat::update_lifted()
{
	anim(OAM1);
	move_y(-1);
	if (inc_counter() < LIFT_FRAMES)
		return;
	wario_.is_intangible() = FALSE;
	fall();
}

// ---------------------------------------------------------------------------
// Flat

void Flat::enter_standing()
{
	wario_.state() = WST_FLAT_IDLING;
	wario_.walk_vel_index() = 0;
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
	wario_.state() = WST_FLAT_WALKING;
	sound_.sfx_loop_counter() = 0;
	wario_.walk_vel_index() = 0;
	reset_state_counters();
	reset_jump();
	animate(WALK);
	wario_.direction() = held(PAD_RIGHT) ? DIRECTION_RIGHT : DIRECTION_LEFT;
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
	wario_.direction() = held(PAD_LEFT) ? DIRECTION_LEFT : DIRECTION_RIGHT;
	if (front_collision())
		return;
	walk_with_velocity(facing_right());
	cap_walk(0x04, 0x00);
}

void Flat::enter_jumping()
{
	play_sfx(SFX_01D);
	wario_.state() = WST_FLAT_JUMPING;
	wario_.walk_vel_index() = 0;
	reset_state_counters();
	wario_.jump_vel_index() = 0;
	wario_.jump_vel_table() = held(PAD_UP) ? JUMP_VEL_NORMAL : JUMP_VEL_KNOCK_BACK;
	animate(FLOAT);
	if (wario_.is_on_steppable_object())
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
	wario_.state() = WST_FLAT_FALLING;
	wario_.walk_vel_index() = 0;
	reset_state_counters();
	wario_.slope_interaction() = 0;
	wario_.jump_vel_index() = 1;
	wario_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	animate(GLIDE);
}

void Flat::update_falling()
{
	if (room_transition_check())
		return;
	if (blocks_state_.water_interaction()) {
		enter_sinking();
		return;
	}
	if (!anim_ended() && anim_and_ended(OAM1)) {
		animate(FLOAT);
		wario_.animation_ended() = TRUE;
	}
	glide();
}

// From side to side, by two tables of how far he goes each frame
void Flat::glide()
{
	const uint8_t frame = wario_.walk_vel_index();
	wario_.walk_vel_index() = frame + 1;
	move_by_dir(moves::GLIDE.at(gb_)[frame]);

	if (wario_.walk_vel_index() < GLIDE_FRAMES) {
		if (!front_collision()) {
			move_y(moves::GLIDE_2.at(gb_)[frame]);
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
		wario_.animation_ended() = FALSE;
		animate(GLIDE);
	}
	wario_.walk_vel_index() = 0;
}

void Flat::enter_stretching()
{
	wario_.auto_move_state() = 1;
	wario_.state() = WST_FLAT_STRETCHING;
	flat_collision_box();
	wario_.picked_up_wiggle_counter() = NUM_WIGGLES_TO_ESCAPE;
	reset_state_counters();
	animate(STRETCH);
}

void Flat::update_stretching()
{
	if (!anim_and_ended(OAM1))
		return;
	wario_.auto_move_state() = 0;
	recover();
}

// ---------------------------------------------------------------------------
// In water

void Flat::enter_sinking()
{
	wario_.state() = WST_FLAT_SINKING;
	wario_.walk_vel_index() = 0;
	reset_state_counters();
	reset_jump();
	wario_.is_intangible() = TRUE;
	flat_collision_box();
	animate(SINK);
}

void Flat::update_sinking()
{
	anim(OAM1);
	if (room_transition_check())
		return;
	if (game_.global_counter() % 16 == 0)
		bubbles();
	if (game_.global_counter() % 2)
		return;
	move_y(1);
	if (centre_collision())
		enter_stretching_underwater();
}

void Flat::enter_stretching_underwater()
{
	bubbles();
	wario_.state() = WST_FLAT_STRETCHING_UNDERWATER;
	wario_.walk_vel_index() = 0;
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
