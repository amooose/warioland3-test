// Wario in the levels.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Wario : public Storage {
public:
	using Storage::Storage;

	uint8_t &is_in_water_or_sand() const { return field<uint8_t, 0>(wIsInWaterOrSand); }
	uint8_t &is_on_slippery_ground() const { return field<uint8_t, 0>(wIsOnSlipperyGround); }
	uint8_t &unused_c0e0() const { return field<uint8_t, 0>(wc0e0); }
	uint8_t &swim_direction() const { return field<uint8_t, 0>(wc0e1); }
	uint8_t &slope_interaction() const { return field<uint8_t, 0>(wWarioSlopeInteraction); }
	uint8_t &animation_ended() const { return field<uint8_t, 0>(wWarioAnimationEnded); }
	uint8_t &ladder_interaction() const { return field<uint8_t, 0>(wLadderInteraction); }
	uint8_t &is_near_fence() const { return field<uint8_t, 0>(wIsNearFence); }
	uint8_t &is_in_air_current() const { return field<uint8_t, 0>(wIsInAirCurrent); }
	uint8_t &touched_floor() const { return field<uint8_t, 0>(wc1ca); }
	uint8_t &prev_wario_screen_y_pos() const { return field<uint8_t, 0>(wPrevWarioScreenYPos); }
	uint8_t &frame() const { return field<uint8_t, 0>(wWarioFrame); }
	uint8_t &attributes() const { return field<uint8_t, 0>(wWarioAttributes); }
	uint8_t &frame_duration() const { return field<uint8_t, 0>(wFrameDuration); }
	uint8_t &animation_frame() const { return field<uint8_t, 0>(wAnimationFrame); }
	uint8_t &direction() const { return field<uint8_t, 0>(wDirection); }
	uint8_t &swim_vel_index() const { return field<uint8_t, 0>(wSwimVelIndex); }
	uint8_t &water_surface_floating_counter() const { return field<uint8_t, 0>(wWaterSurfaceFloatingCounter); }
	uint8_t &collision_box_top() const { return field<uint8_t, 0>(wCollisionBoxTop); }
	uint8_t &collision_box_bottom() const { return field<uint8_t, 0>(wCollisionBoxBottom); }
	uint8_t &collision_box_left() const { return field<uint8_t, 0>(wCollisionBoxLeft); }
	uint8_t &collision_box_right() const { return field<uint8_t, 0>(wCollisionBoxRight); }
	uint8_t &jump_vel_table() const { return field<uint8_t, 0>(wJumpVelTable); }
	uint8_t &jump_vel_index() const { return field<uint8_t, 0>(wJumpVelIndex); }
	uint8_t &do_full_jump() const { return field<uint8_t, 0>(wDoFullJump); }
	uint8_t &jumping_upwards() const { return field<uint8_t, 0>(wJumpingUpwards); }
	Big16 &pals_ptr() const { return field<Big16, 0>(wWarioPalsPtr); }
	uint8_t &oam_bank() const { return field<uint8_t, 0>(wWarioOAMBank); }
	Big16 &oam_ptr() const { return field<Big16, 0>(wWarioOAMPtr); }
	Big16 &frameset_ptr() const { return field<Big16, 0>(wWarioFramesetPtr); }
	uint8_t &state() const { return field<uint8_t, 0>(wWarioState); }
	uint8_t &state_counter() const { return field<uint8_t, 0>(wWarioStateCounter); }
	uint8_t &state_cycles() const { return field<uint8_t, 0>(wWarioStateCycles); }
	uint8_t &walk_vel_index() const { return field<uint8_t, 0>(wWalkVelIndex); }
	uint8_t &screen_y_pos() const { return field<uint8_t, 0>(wWarioScreenYPos); }
	uint8_t &screen_x_pos() const { return field<uint8_t, 0>(wWarioScreenXPos); }
	uint8_t &attack_counter() const { return field<uint8_t, 0>(wAttackCounter); }
	uint8_t &is_intangible() const { return field<uint8_t, 0>(wIsIntangible); }
	uint8_t &is_crouching() const { return field<uint8_t, 0>(wIsCrouching); }
	uint8_t &invincible_counter() const { return field<uint8_t, 0>(wInvincibleCounter); }
	uint8_t &invisible_frame() const { return field<uint8_t, 0>(wInvisibleFrame); }
	uint8_t &transformation() const { return field<uint8_t, 0>(wTransformation); }
	uint8_t &transformation_progress() const { return field<uint8_t, 0>(wTransformationProgress); }
	Big16 &transformation_duration() const { return field<Big16, 0>(wTransformationDuration); }
	uint8_t &sting_touch_state() const { return field<uint8_t, 0>(wStingTouchState); }
	uint8_t &touch_state() const { return field<uint8_t, 0>(wTouchState); }
	uint8_t &spike_reaction() const { return field<uint8_t, 0>(wca94); }
	uint8_t &is_turning() const { return field<uint8_t, 0>(wIsTurning); }
	uint8_t &is_smash_attacking() const { return field<uint8_t, 0>(wIsSmashAttacking); }
	uint8_t &is_wario_ground_shaking() const { return field<uint8_t, 0>(wIsWarioGroundShaking); }
	uint8_t &is_getting_off_ladder() const { return field<uint8_t, 0>(wIsGettingOffLadder); }
	uint8_t &grab_state() const { return field<uint8_t, 0>(wGrabState); }
	uint8_t &auto_move_state() const { return field<uint8_t, 0>(wAutoMoveState); }
	uint8_t &swimming_direction_input() const { return field<uint8_t, 0>(wSwimmingDirectionInput); }
	uint8_t &is_rolling() const { return field<uint8_t, 0>(wIsRolling); }
	uint8_t &picked_up_wiggle_counter() const { return field<uint8_t, 0>(wPickedUpWiggleCounter); }
	uint8_t &picked_up_frame_counter() const { return field<uint8_t, 0>(wPickedUpFrameCounter); }
	uint8_t &is_in_sand() const { return field<uint8_t, 0>(wIsInSand); }
	uint8_t &is_on_steppable_object() const { return field<uint8_t, 0>(wIsOnSteppableObject); }
	Little16 &tile_bg_ptr() const { return field<Little16, 3>(wWarioTileBGPtr); }
	Little16 &picked_up_obj_pos() const { return hram_field<Little16>(hPickedUpObjPos); }
	// The 16-bit fields whose first byte has the plain name
	Big16 &x() const { return field<Big16, 0>(wWarioXPos); }
	Big16 &y() const { return field<Big16, 0>(wWarioYPos); }
	Little16 &picked_up_obj_x() const { return hram_field<Little16>(hPickedUpObjPos + 2); }
};

} // namespace wl3::state
