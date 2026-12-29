#include "treasure.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

namespace {

constexpr Animation STAND_STILL{ADDR_Frameset_14252, ADDR_Frameset_1425f};
constexpr Animation TURN_FRONT{ADDR_Frameset_1fc46a, ADDR_Frameset_1fc461};
constexpr Animation TURN_BACK{ADDR_Frameset_1fc446, ADDR_Frameset_1fc439};
constexpr Animation TURN_AWAY{ADDR_Frameset_1fc45a, ADDR_Frameset_1fc453};
constexpr Animation LAUGH{ADDR_Frameset_1fc2ab};
constexpr Animation OPEN_CHEST{ADDR_Frameset_1fc2c4};
constexpr Animation LOOK_FRONT{ADDR_Frameset_1fc30d};

constexpr uint8_t START_FRAMES = 48;
constexpr uint8_t WALK_TO_CHEST_FRAMES = 24;
constexpr uint8_t WALK_AWAY_FRAMES = 32;
constexpr uint8_t SHOW_FRAMES = 180;

} // namespace

void TakingTreasure::enter(uint8_t state, const Look &look, Animation animation)
{
	wario_.state() = state;
	reset_state_counters();
	animate(look, animation);
}

void TakingTreasure::enter_start(bool facing_right, uint8_t distance)
{
	wario_.state() = WST_GET_TREASURE_START;
	zero(wario_.walk_vel_index(), wario_.jump_vel_index(), wario_.is_smash_attacking(), wario_.is_crouching(),
		wario_.attack_counter());
	reset_state_counters();
	wario_.is_intangible() = TRUE;
	wario_.auto_move_state() = 1;
	if (wario_.jump_vel_table())
		wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	move_x(facing_right ? -distance : distance);
	wario_.direction() = facing_right ? DIRECTION_RIGHT : DIRECTION_LEFT;
	set_pal(rom::WARIO_DEFAULT_PAL.addr);
	animate(IDLE_LOOK, STAND_STILL);
}

void TakingTreasure::update_start()
{
	anim(OAM1);
	if (wario_.jump_vel_table()) { // still in the air
		home::apply_jump_velocity(gb_);
		if (!airborne_collision())
			return;
		update_pos_y();
		reset_jump();
	}
	if (inc_counter() < START_FRAMES)
		return;
	wario_.state_counter() = WALK_TO_CHEST_FRAMES;
	walk_next();
}

void TakingTreasure::walk_next()
{
	++wario_.state();
	wario_.state_cycles() = 0;
	animate_walking();
}

void TakingTreasure::update_walk()
{
	anim(OAM1);
	move_by_dir(1);
	--wario_.state_counter();
	if (wario_.state_counter())
		return;
	// WST_GET_TREASURE_TURN_FRONT_1 or _2
	enter(static_cast<uint8_t>(wario_.state() + 1), TREASURE_TURNING_LOOK, TURN_FRONT);
}

void TakingTreasure::update_turn_front()
{
	if (!animation_over())
		return;
	if (still_in(WST_GET_TREASURE_TURN_FRONT_2))
		enter(WST_GET_TREASURE_LOOK_FRONT, TREASURE_LOOK, LOOK_FRONT);
	else
		enter(WST_GET_TREASURE_LAUGH, TREASURE_LOOK, LAUGH);
}

void TakingTreasure::update_laugh()
{
	if (animation_over())
		enter(WST_GET_TREASURE_TURN_BACK, TREASURE_TURNING_LOOK, TURN_BACK);
}

void TakingTreasure::update_turn_back()
{
	if (!animation_over())
		return;
	play_sfx(SFX_03E);
	sound_.sfx_loop_counter() = 0;
	enter(WST_GET_TREASURE_OPEN, TREASURE_LOOK, OPEN_CHEST);
}

void TakingTreasure::update_open()
{
	if (!animation_over())
		return;
	home::load_collected_treasure_pal_level(gb_);
	flip_dir();
	enter(WST_GET_TREASURE_TURN_WALK, TREASURE_TURNING_LOOK, TURN_AWAY);
}

void TakingTreasure::update_turn_away()
{
	if (!animation_over())
		return;
	wario_.state_counter() = WALK_AWAY_FRAMES;
	wario_.auto_move_state() = 0;
	walk_next();
}

void TakingTreasure::update_look_front()
{
	if (!animation_over())
		return;
	wario_.state() = WST_GET_TREASURE_CLEAR;
	particle_at_wario(PARTICLE_TREASURE_GLOW);
	reset_state_counters();
}

void TakingTreasure::update_show()
{
	if (!held(PAD_A) && inc_counter() < SHOW_FRAMES)
		return;
	if (!particles_.anim_ended())
		return;
	wario_.state_counter() = 0;
	progress_.level_end_screen() &= 0x7f; // the clear screen may start
}

} // namespace wl3::level::wario
