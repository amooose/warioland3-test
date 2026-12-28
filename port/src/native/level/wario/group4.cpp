// Wario's states, the fourth group (src/engine/level/wario_states_4.asm):
// which class updates each state, and the original's routines by name, for
// the callers elsewhere and for the tests.
#include "../frame.hpp"
#include "ball.hpp"
#include "blind.hpp"
#include "ice_skating.hpp"
#include "magic.hpp"
#include "on_fan.hpp"
#include "on_rail.hpp"
#include "owl.hpp"
#include "snowman.hpp"
#include "split.hpp"
#include "swallowed.hpp"

namespace wl3::level {

using namespace wario;

void update_wario_states_group4(GB *gb)
{
	const uint8_t state = Memory(gb).wario_state();
	switch (state) {
	case WST_ICE_SKATIN_START: IceSkating(gb).update_start(); return;
	case WST_ICE_SKATIN: IceSkating(gb).update_skating(); return;
	case WST_ICE_SKATIN_AIRBORNE: IceSkating(gb).update_airborne(); return;
	case WST_ICE_SKATIN_CRASH: IceSkating(gb).update_crash(); return;

	case WST_GRABBING_OWL: WithOwl(gb).update_grabbing(); return;
	case WST_OWL_SLOW: WithOwl(gb).update_slow(); return;
	case WST_OWL_FAST: WithOwl(gb).update_fast(); return;
	case WST_RELEASING_OWL: WithOwl(gb).update_releasing(); return;
	case WST_FALLING_FROM_OWL: WithOwl(gb).update_falling(); return;

	case WST_HANGING_RAIL: OnRail(gb).update(); return;

	case WST_SNOWMAN_START: Snowman(gb).update_start(); return;
	case WST_SNOWMAN_IDLE: Snowman(gb).update_standing(); return;
	case WST_SNOWMAN_WALKING: Snowman(gb).update_walking(); return;
	case WST_SNOWMAN_TURNING: Snowman(gb).update_turning(); return;
	case WST_SNOWMAN_AIRBORNE: Snowman(gb).update_airborne(); return;
	case WST_SNOWMAN_LANDING: Snowman(gb).update_landing(); return;
	case WST_SNOWMAN_BUMPED: Snowman(gb).update_bumped(); return;
	case WST_SNOWBALL_ROLLING: Snowman(gb).update_rolling(); return;
	case WST_SNOWBALL_AIRBORNE: Snowman(gb).update_rolling_airborne(); return;
	case WST_SNOWBALL_CRASH: Snowman(gb).update_crash(); return;

	case WST_SPLIT_HIT: Split(gb).update_hit(); return;
	case WST_SPLIT_KNOCKED_BACK: Split(gb).update_knocked_back(); return;
	case WST_SPLITTING: Split(gb).update_falling_apart(); return;
	case WST_SPLITTING_AIRBORNE: Split(gb).update_falling_apart_airborne(); return;

	case WST_FAN_START: OnFan(gb).update_start(); return;
	case WST_FAN_LIFTING: OnFan(gb).update_lifting(); return;
	case WST_FAN_TURNING: OnFan(gb).update_turning(); return;
	case WST_FAN_SPINNING: OnFan(gb).update_spinning(); return;
	case WST_FAN_RECOVERING: OnFan(gb).update_recovering(); return;

	case WST_BLIND_IDLING: Blind(gb).update_standing(); return;
	case WST_BLIND_WALKING: Blind(gb).update_walking(); return;
	case WST_BLIND_TURNING: Blind(gb).update_turning(); return;
	case WST_BLIND_AIRBORNE: Blind(gb).update_airborne(); return;

	case WST_SWALLOWED: Swallowed(gb).update(); return;
	case WST_LAUNCHED: Swallowed(gb).update_launched(); return;
	case WST_LAUCH_CRASH: Swallowed(gb).update_crash(); return;

	case WST_MAGIC_RISING: Magic(gb).update_rising(); return;
	case WST_MAGIC_STOPPING: Magic(gb).update_stopping(); return;
	case WST_MAGIC_RECOVERING: Magic(gb).update_recovering(); return;

	case WST_BALL_START: Ball(gb).update_start(); return;
	case WST_BALL_BOUNCING: Ball(gb).update_bouncing(); return;
	case WST_BALL_AIRBORNE: Ball(gb).update_airborne(); return;
	case WST_BALL_SHOT: Ball(gb).update_shot(); return;
	case WST_BALL_THROWN: Ball(gb).update_thrown(); return;
	case WST_BALL_SENT_UPWARDS: Ball(gb).update_sent_up(); return;
	case WST_BALL_TURNING: Ball(gb).update_turning(); return;
	}
	if (state >= WST_ICE_SKATIN_START && state < WST_ICE_SKATIN_START + 0x43) // the unused states
		Routines(gb).call_in(BANK_InvalidWarioStateReset, ADDR_InvalidWarioStateReset);
	else if (gb->test.active) // the asm jumps through whatever follows its table
		gb->test.unrealistic = true;
}

namespace {

// SetState_FanStart as the asm leaves the registers: BlockFunc_AirCurrent
// farcalls it from inside a collision check, and the block function's
// registers reach the check's register-level callers (the liveness script
// can't rule them out)
class FanStartExact : public AsmModule {
public:
	explicit FanStartExact(GB *gb) : AsmModule(gb, BANK_SetState_FanStart) {}

	void run()
	{
		st(wWarioState, WST_FAN_START);
		collision_box(-1, -27, -9, 9);
		static const uint16_t zero[] = {wSFXLoopCounter, wWarioStateCounter, wWarioStateCycles,
			wGrabState, wAttackCounter, wIsCrouching, wIsRolling, wIsSmashAttacking,
			wJumpVelIndex, 0};
		clear(zero);
		cpu_.a = alu_.inc(cpu_.a);
		mem_.jump_vel_table() = cpu_.a;
		home::update_level_music(gb_);
		reset_anim();
		load_gfx(BANK_WarioFanGfx, ADDR_WarioFanGfx);
		set_oam(BANK_OAM_1dc000, ADDR_OAM_1dc000);
		frameset_by_dir(ADDR_Frameset_1dc37f, ADDR_Frameset_1dc3c3);
		anim(OAM3);
	}
};

} // namespace

} // namespace wl3::level

using namespace wl3::level;
using namespace wl3::level::wario;

// Every caller of these reads no register after them (the asm liveness
// check): they clobber them all, but for SetState_FanStart (see above).
PORT_COVERED(SetState_Splitting);
PORT_COVERED(UpdateState_SplitHit);
PORT_EX(SetState_BlindIdling, 0, ALL_REGISTERS) { Blind(gb).enter_standing(); }
PORT_COVERED(SetState_BlindWalking);
PORT_COVERED(Func_1ede4d);
PORT_COVERED(SetState_SnowballRolling);
PORT_COVERED(SetState_SnowmanAirborne);
PORT_COVERED(Func_1edd24);
PORT_COVERED(SetState_FanSpinning);
PORT_COVERED(UpdateState_ReleasingOwl);
PORT_EX(SetState_BallShot, 0, ALL_REGISTERS) { Ball(gb).enter_shot(); }
PORT_COVERED(SetState_FanRecovering);
PORT_COVERED(SetState_SnowmanTurning);
PORT_COVERED(SetState_IceSkatin);
PORT_COVERED(SetState_BallAirborne);
PORT_COVERED(SetState_FanLifting);
PORT_COVERED(SetState_IceSkatinCrash);
PORT_EX(SetState_SnowmanBumped, 0, ALL_REGISTERS) { Snowman(gb).enter_bumped(); }
PORT_COVERED(SetState_SnowmanIdle);
PORT_COVERED(SetState_BallTurning);
PORT_COVERED(SetState_FanTurning);
PORT_COVERED(SetState_SnowballCrash);
PORT_COVERED(SetState_SnowmanWalking);
PORT_COVERED(SetState_BlindTurning);
PORT_COVERED(SetState_OwlWario);
PORT_COVERED(Func_1ede69);
PORT_COVERED(Func_1edf2b);
PORT_COVERED(UpdateState_BallBouncing);
PORT_COVERED(UpdateState_BallTurning);
PORT_COVERED(UpdateState_SnowmanLanding);
PORT_COVERED(UpdateState_IceSkatinStart);
PORT_COVERED(UpdateWarioOwlDirection);
PORT_COVERED(UpdateState_FanStart);
PORT_COVERED(Func_1ec64d);
PORT_COVERED(Func_1edaca);
PORT_COVERED(Func_1edaf8);
PORT_COVERED(SetState_SnowmanAirborne_Fall);
PORT_COVERED(SetState_SnowmanAirborne_Jump);
PORT_EX(SetState_Swallowed, 0, ALL_REGISTERS) { Swallowed(gb).enter(); }
PORT_EX(SetState_FanStart, 0, ALL_REGISTERS) { FanStartExact(gb).run(); }
PORT_EX(SetState_IceSkatinStart, 0, ALL_REGISTERS) { IceSkating(gb).enter_start(); }
PORT_COVERED(HandleWarioOwlInput);
PORT_EX(SetState_SplitHit, 0, ALL_REGISTERS) { Split(gb).enter_hit(); }
PORT_EX(SetState_TurningIntoSnowman, 0, ALL_REGISTERS) { Snowman(gb).enter_start(); }
PORT_EX(SetState_Launched, 0, ALL_REGISTERS) { Swallowed(gb).enter_launched(); }
PORT_EX(SetState_MagicRising, 0, ALL_REGISTERS) { Magic(gb).enter_rising(); }
PORT_COVERED(UpdateState_BallShot);
PORT_COVERED(TurnIntoSmallSnowball);
PORT_EX(Func_1ec215, 0, ALL_REGISTERS) { IceSkating(gb).bounce_off(); }
PORT_COVERED(HandleSnowmanInput);
PORT_COVERED(Func_1ede96);
PORT_COVERED(Func_1edf47);
PORT_COVERED(UpdateState_MagicStopping);
PORT_COVERED(UpdateState_SnowmanBumped);
PORT_COVERED(UpdateState_LaunchCrash);
PORT_COVERED(UpdateState_GrabbingOwl);
PORT_COVERED(UpdateState_BallStart);
PORT_COVERED(UpdateStart_FanTurning);
PORT_COVERED(UpdateState_Swallowed);
PORT_COVERED(UpdateState_BallSentUpwards);
PORT_COVERED(UpdateState_MagicRising);
PORT_COVERED(UpdateState_Launched);
PORT_COVERED(UpdateState_BallThrown);
PORT_EX(SetState_BallStart, 0, ALL_REGISTERS) { Ball(gb).enter_start(); }
PORT_COVERED(Func_1ee00f);
PORT_COVERED(Func_1ee02e);
PORT_COVERED(UpdateState_IceSkatin);
PORT_COVERED(UpdateState_IceSkatinAirborne);
PORT_COVERED(UpdateState_OwlSlow);
PORT_COVERED(UpdateState_OwlFast);
PORT_COVERED(UpdateState_SnowmanWalking);
PORT_COVERED(UpdateState_SnowballRolling);
PORT_COVERED(UpdateStart_FanLifting);
PORT_COVERED(UpdateState_FanSpinning);
PORT_COVERED(Func_1edf01);
PORT_COVERED(UpdateState_BallAirborne);
PORT_COVERED(Func_1ed09b);
PORT_COVERED(UpdateState_MagicRecovering);
PORT_COVERED(UpdateStart_FanRecovering);
PORT_COVERED(UpdateState_IceSkatinCrash);
PORT_COVERED(UpdateState_SplitKnockedBack);
PORT_COVERED(UpdateState_SnowmanIdle);
PORT_COVERED(UpdateState_SnowmanTurning);
PORT_COVERED(UpdateState_SnowballCrash);
PORT_COVERED(UpdateState_SnowmanStart);
PORT_COVERED(UpdateState_FallingFromOwl);
PORT_COVERED(UpdateState_HangingRail);
PORT_COVERED(UpdateState_SnowballAirborne);
PORT_COVERED(UpdateState_SnowmanAirborne);
PORT_COVERED(UpdateState_Splitting);
PORT_COVERED(UpdateState_SplittingAirborne);
PORT_EX(UpdateWarioStates_Group4, 0, ALL_REGISTERS) { wl3::level::update_wario_states_group4(gb); }
PORT_COVERED(SetState_BlindAirborne);
PORT_COVERED(Func_1ed548);
PORT_COVERED(Func_1ed558);
PORT_COVERED(UpdateState_BlindAirborne);
PORT_COVERED(UpdateState_BlindIdling);
PORT_COVERED(UpdateState_BlindWalking);
PORT_COVERED(UpdateState_BlindTurning);
PORT_COVERED(Func_1edf93);
PORT_COVERED(Func_1edfa4);
