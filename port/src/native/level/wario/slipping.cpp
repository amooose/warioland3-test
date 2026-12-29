#include "slipping.hpp"
#include "../../data/level/wario/slipping.hpp"

namespace wl3::level::wario {

namespace {

constexpr Animation SLIP{ADDR_Frameset_14252, ADDR_Frameset_1425f};
constexpr Animation HOLDING_SLIP{ADDR_Frameset_14a20, ADDR_Frameset_14a23};

} // namespace

void Slipping::enter()
{
	wario_.state() = WST_SLIPPING;
	zero(sound_.sfx_loop_counter(), wario_.state_counter(), wario_.attack_counter());
	wario_.state_cycles() = wario_.direction();
	animate(IDLE_LOOK, SLIP);
}

void Slipping::update()
{
	if (room_transition_check())
		return;
	turn_against_slide();
	anim(OAM1);
	if (pressed(PAD_A)) {
		go(JUMP);
		return;
	}
	if (held(PAD_DOWN)) {
		crouch();
		return;
	}
	if (slip_to_stop(WST_SLIPPING, FALL, true, STANDING_SLIDE)) {
		face_slide_direction();
		go(STAND);
	}
}

// Held against the slide, he turns round and walks on the spot
void Slipping::turn_against_slide()
{
	const uint8_t phase = wario_.state_cycles();
	if (phase >= WALKING)
		return;
	if (phase >= TURNING) {
		if (!anim_ended())
			return;
		wario_.state_cycles() = static_cast<uint8_t>(phase + (WALKING - TURNING));
		load_gfx(WALKING_LOOK.gfx_bank, WALKING_LOOK.gfx);
		set_oam(WALKING_LOOK.oam_bank, WALKING_LOOK.oam);
		set_frameset(phase & 1 ? frames::TURN_AGAINST_SLIDE_PHASE : frames::TURN_AGAINST_SLIDE_NOT_PHASE);
	} else {
		// left wins if both are held
		if (!held(PAD_LEFT | PAD_RIGHT) || held(PAD_LEFT) != (phase == DIRECTION_RIGHT))
			return;
		wario_.state_cycles() = static_cast<uint8_t>((phase ^ 1) + TURNING);
		load_gfx(TURNING_LOOK.gfx_bank, TURNING_LOOK.gfx);
		set_oam(TURNING_LOOK.oam_bank, TURNING_LOOK.oam);
		set_frameset(phase == DIRECTION_LEFT ? frames::TURN_AGAINST_SLIDE_DIRECTION_LEFT : frames::TURN_AGAINST_SLIDE_NOT_DIRECTION_LEFT);
	}
	reset_anim();
}

void Slipping::enter_crouched()
{
	wario_.state_counter() = 0;
	wario_.state_cycles() = wario_.direction();
	crouch();
}

// Crouched, still slipping the way and as long as he was
void Slipping::crouch()
{
	wario_.state() = WST_CROUCH_SLIPPING;
	zero(sound_.sfx_loop_counter(), wario_.attack_counter(), wario_.grab_state());
	wario_.is_crouching() = TRUE;
	animate(WALKING_LOOK,
		Animation(wario_.state_cycles() == DIRECTION_RIGHT ? frames::CROUCH_DIRECTION_RIGHT : frames::CROUCH_NOT_DIRECTION_RIGHT));
}

void Slipping::update_crouched()
{
	if (room_transition_check())
		return;
	if (pressed(PAD_A)) {
		go(CROUCH_JUMP);
		return;
	}
	if (slip_to_stop(WST_CROUCH_SLIPPING, CROUCH_FALL, true, CROUCHED_SLIDE)) {
		face_slide_direction();
		go(CROUCH_OR_SLIDE);
	}
}

void Slipping::enter_holding()
{
	wario_.state() = WST_GRAB_SLIPPING;
	zero(sound_.sfx_loop_counter(), wario_.state_counter(), wario_.attack_counter());
	animate(WALKING_LOOK, HOLDING_SLIP);
}

void Slipping::update_holding()
{
	if (room_transition_check())
		return;
	if (!wario_.grab_state()) {
		go(STAND);
		return;
	}
	if (pressed(PAD_A)) {
		go(HOLD_JUMP);
		return;
	}
	if (slip_to_stop(WST_GRAB_SLIPPING, HOLD_FALL, false, STANDING_SLIDE))
		go(HOLD_IDLE);
}

// Slips on for a frame; true if that ends it: at a wall, off the slippery
// ground or after its time. False too if a collision changed his state, or
// there was no ground and he falls.
bool Slipping::slip_to_stop(uint8_t state, Transition fall, bool follow_ground, const Slide &slide)
{
	const bool on_ground = centre_collision();
	if (!still_in(state))
		return false;
	if (!on_ground) {
		go(fall);
		return false;
	}
	if (follow_ground)
		update_pos_y();
	const bool at_wall = front_collision();
	if (!still_in(state))
		return false;
	return at_wall || !on_slippery_ground() || !slip(slide);
}

// Moves him by the slide's speed; false once it's over
bool Slipping::slip(const Slide &slide)
{
	const uint8_t frame = inc_counter();
	if (frame < slide.fast)
		move_by_dir(2);
	else if (frame < slide.slow)
		move_by_dir(1);
	else if (frame >= slide.crawling)
		return frame != slide.crawling && !slide.stops_after;
	else if (game_.global_counter() & 1)
		move_by_dir(1);
	return true;
}

} // namespace wl3::level::wario
