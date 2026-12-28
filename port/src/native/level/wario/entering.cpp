#include "entering.hpp"

#include "on_foot.hpp"

namespace wl3::level::wario {

namespace {

constexpr Animation WALKING_OUT{ADDR_Frameset_14d15};

// wWarioStateCounter at a door
enum DoorStep : uint8_t { TURNING_TO_IT, GOING_IN, IN_NEW_ROOM, COMING_OUT };

} // namespace

// The room transition set up before he went in
void Entering::change_room()
{
	mem_.room_transition_param() = static_cast<uint8_t>(mem_.room_transition_param() & ~ROOMTRANSITIONF_DELAY);
	home::trigger_room_transition(gb_);
}

void Entering::update_door()
{
	sfx_loop(36, SFX_WALK);
	anim(OAM1);
	switch (mem_.wario_state_counter()) {
	case GOING_IN:
		if (anim_ended()) {
			inc_counter();
			change_room();
		}
		return;
	case IN_NEW_ROOM:
		inc_counter();
		return;
	case COMING_OUT:
		if (anim_ended())
			OnFoot(gb_).stand_or_walk();
		return;
	default:
		if (anim_ended()) {
			animate(WALKING_OUT);
			inc_counter();
		}
		return;
	}
}

// Half of it in this room, half in the next
void Entering::go_through_pipe(bool down)
{
	mem_.is_intangible() = TRUE;
	anim(OAM1);
	move_y(down ? 1 : -1);
	const uint8_t frame = inc_counter();
	if (frame == 0x20) {
		home::clear_transformation_values(gb_);
		change_room();
		return;
	}
	if (frame == 0x21) {
		play_sfx(SFX_PIPE_EXIT);
		return;
	}
	if (frame < 0x40)
		return;
	mem_.wario_x().lo() = static_cast<uint8_t>(mem_.wario_x().lo() - 8);
	mem_.is_intangible() = FALSE;
	if (!down)
		home::update_floor(gb_);
	OnFoot(gb_).enter_standing();
}

} // namespace wl3::level::wario
