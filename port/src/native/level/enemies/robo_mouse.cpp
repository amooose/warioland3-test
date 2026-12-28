// The robo mouse (robo_mouse.asm): Wario knocks it into the walls only it
// can break. It walks after him, up steps and walls, and is stunned for a
// moment where it lands.
#include "../object_engine/shared_states.hpp"

namespace wl3::level {

class RoboMouse : public SharedStates {
public:
	explicit RoboMouse(GB *gb) : SharedStates(gb, BANK_RoboMouseFunc) {}

	void init();
	void appear();
	void update() { run(state()); }
	void run(uint8_t state);
	void break_blocks(Side side, uint8_t distance);

private:
	enum : uint8_t {
		LOOK_ROUND = OBJSTATE_ACTIVATE,
		TURNING_RIGHT = OBJSTATE_SPECIAL_1,
		TURNING_LEFT = OBJSTATE_SPECIAL_2,
		SINKING = OBJSTATE_3A,
		LOOKING_ROUND = OBJSTATE_5A,
	};
	// What it takes to move it: on its back, a kick
	static constexpr uint8_t ON_ITS_BACK = OBJ_INTERACTION_0B;

	void reset();
	void walk();
	bool walk_on_floor();
	void start_recovering();
	void recover();
	void walk_again();
	void pounded();
	void sink();

	bool on_its_back() const { return (interaction() & INTERACTION_MASK) == ON_ITS_BACK; }
	Side facing() const { return facing_right() ? RIGHT : LEFT; }
	bool wario_to_right() const
	{
		return static_cast<uint8_t>(screen_x() + 42) < static_cast<uint8_t>(mem_.wario_screen_x_pos() + 42);
	}
	void face(Side side)
	{
		if (side == RIGHT)
			substate() |= OBJSUBFLAG_HDIR;
		else
			substate() &= ~OBJSUBFLAG_HDIR;
	}
	void stand() { set_frameset(facing_right() ? ADDR_Frameset_691de : ADDR_Frameset_69220); }
	bool count_down()
	{
		state_duration() = state_duration() - 1;
		return !state_duration();
	}

	static constexpr uint16_t APPEAR = ADDR_RoboMouseFunc__Func_488f7;
	static constexpr uint16_t UPDATE = ADDR_RoboMouseFunc__Func_4892a;
};

void RoboMouse::init()
{
	set_update(APPEAR);
	// (the original means to set the flag of that name in the flags)
	substate() = (substate() & ~OBJSUBFLAG_UNINITIALISED) | OBJFLAG_INVISIBLE;
	mem_.cur_obj_coll_box_right() = 11;
	mem_.cur_obj_coll_box_left() = static_cast<uint8_t>(-12);
	mem_.cur_obj_coll_box_bottom() = static_cast<uint8_t>(-4);
}

void RoboMouse::appear()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(UPDATE);
	face(wario_to_right() ? RIGHT : LEFT);
	var3() = 0;
	stand();
}

void RoboMouse::run(uint8_t which)
{
	const Side side = which & 1 ? RIGHT : LEFT;
	if (which >= OBJSTATE_5D) {
		unrealistic();
		return;
	}
	// Flying, it breaks what's in its way
	if ((which >= OBJSTATE_22 && which <= OBJSTATE_27) || (which >= OBJSTATE_52 && which <= OBJSTATE_57))
		break_blocks(side, side == RIGHT ? 13 : 14);
	switch (which) {
	case OBJSTATE_LAND:
		state() = OBJSTATE_WALK;
		walk();
		return;
	case OBJSTATE_WALK: walk(); return;
	case OBJSTATE_FALL: fall(); return;
	case OBJSTATE_STANDING_FALL_START:
		state() = OBJSTATE_STANDING_FALL;
		var3() = 0;
		return;
	case OBJSTATE_STANDING_FALL: fall_standing(); return;
	case OBJSTATE_VANISH_TOUCH: pounded(); return;
	case SINKING: sink(); return;

	case OBJSTATE_TURN_AROUND_START:
	case OBJSTATE_STUN_LEFT_START:
	case OBJSTATE_STUN_RIGHT_START: start_recovering(); return;
	case OBJSTATE_TURN_AROUND: recover(); return;
	case TURNING_RIGHT:
	case TURNING_LEFT:
		if (!count_down())
			return;
		set_frameset(which == TURNING_RIGHT ? ADDR_Frameset_691de : ADDR_Frameset_69220);
		state() = OBJSTATE_WALK;
		return;
	case LOOK_ROUND:
		state() = LOOKING_ROUND;
		set_frameset(facing_right() ? ADDR_Frameset_691fb : ADDR_Frameset_69200);
		return;
	case LOOKING_ROUND: return;

	case OBJSTATE_14:
	case OBJSTATE_15:
	case OBJSTATE_26:
	case OBJSTATE_27: start_tumbling(side); return;
	case OBJSTATE_56:
	case OBJSTATE_57: tumble(side); return;
	case OBJSTATE_20:
	case OBJSTATE_21: start_bouncing_off(side, LOW); return;
	case OBJSTATE_22:
	case OBJSTATE_23: start_bouncing_off(side, MIDDLE); return;
	case OBJSTATE_24:
	case OBJSTATE_25: start_bouncing_off(side, HIGH); return;
	case OBJSTATE_50:
	case OBJSTATE_51: bounce_off(side, LOW); return;
	case OBJSTATE_52:
	case OBJSTATE_53: bounce_off(side, MIDDLE); return;
	case OBJSTATE_54:
	case OBJSTATE_55: bounce_off(side, HIGH); return;
	default: reset(); return;
	}
}

void RoboMouse::reset()
{
	state() = OBJSTATE_FALL;
	var3() = 0;
	flags() &= ~OBJFLAG_NO_COLLISION;
}

// -- Walking ----------------------------------------------------------------

void RoboMouse::walk()
{
	if (!walk_on_floor())
		return;
	var2() = 2;
	const uint16_t climbing = facing_right() ? ADDR_Frameset_691e5 : ADDR_Frameset_69213;
	if (mem_.cur_obj_frameset_ptr() != (climbing & 0xff))
		set_frameset(climbing);
}

// True when it jumps up a step, or against a wall
bool RoboMouse::walk_on_floor()
{
	const Side side = facing();
	if (side == RIGHT)
		move_right();
	else
		move_left();
	look_at(y(), x());
	const uint8_t under = floor();
	if (!under) {
		state() = OBJSTATE_STANDING_FALL_START;
		stand();
		return false;
	}
	y() = mem_.pos_y();
	if (under == 0x10)
		return false;
	mem_.pos_x() = static_cast<uint16_t>(side == RIGHT ? x() + 7 : x() - 8);
	if (!floor()) {
		state() = by_side(side, OBJSTATE_22, OBJSTATE_23);
		return true;
	}
	break_blocks(side, side == RIGHT ? 11 : 12);
	look_at(y() - 4, side == RIGHT ? x() + 19 : x() - 20);
	mem_.block_func_special_collision() = COLLISION_ROBO_MOUSE_FREE;
	if (!wall())
		return false;
	y() = static_cast<uint16_t>(y() - 6);
	state() = by_side(side, OBJSTATE_24, OBJSTATE_25);
	return true;
}

// At its feet, its middle and its head
void RoboMouse::break_blocks(Side side, uint8_t distance)
{
	mem_.pos_x() = static_cast<uint16_t>(side == RIGHT ? x() + distance : x() - distance);
	for (uint8_t height : {4, 20, 36}) {
		mem_.pos_y() = static_cast<uint16_t>(y() - height);
		mem_.block_func_special_collision() = COLLISION_ROBO_MOUSE_BREAK;
		hpos_block_unk4();
	}
}

// -- Stunned, then after Wario again ----------------------------------------

void RoboMouse::start_recovering()
{
	state() = OBJSTATE_TURN_AROUND;
	state_duration() = flags() & OBJFLAG_ON_SCREEN ? 10 : 1;
	recover();
}

void RoboMouse::recover()
{
	if (!count_down()) {
		fall_if_no_floor(OBJSTATE_STANDING_FALL_START);
		return;
	}
	const Side wario = mem_.wario_x() < x() ? LEFT : RIGHT;
	if (wario == facing()) {
		walk_again();
		return;
	}
	state() = wario == LEFT ? TURNING_LEFT : TURNING_RIGHT;
	face(wario);
	set_frameset(wario == LEFT ? ADDR_Frameset_691f2 : ADDR_Frameset_69227);
	state_duration() = 49;
	set_interaction(OBJ_INTERACTION_ROBO_MOUSE);
}

void RoboMouse::walk_again()
{
	state() = OBJSTATE_WALK;
	if (on_its_back()) {
		stand();
		flags() |= OBJFLAG_PRIORITY;
	}
	set_interaction(OBJ_INTERACTION_ROBO_MOUSE);
}

// -- Pounded by Wario, or in water ------------------------------------------

void RoboMouse::pounded()
{
	if (flags() & OBJFLAG_NO_COLLISION) { // he smashed the ground: it flips over
		flags() &= ~(OBJFLAG_NO_COLLISION | OBJFLAG_PRIORITY);
		set_frameset(facing_right() ? ADDR_Frameset_69205 : ADDR_Frameset_6920c);
		state_duration() = 60;
		set_interaction(ON_ITS_BACK);
		play_sfx(SFX_VANISH);
		create_object_here(ADDR_ObjParams_StarsAbove);
		run(wario_to_right() ? OBJSTATE_24 : OBJSTATE_25);
		return;
	}
	state() = SINKING;
	if (!on_its_back())
		stand();
	if (!(flags() & OBJFLAG_ON_SCREEN))
		return;
	look_at(y(), x());
	particle(PARTICLE_SPLASH);
	play_sfx(SFX_083);
}

void RoboMouse::sink()
{
	if (!(mem_.global_counter() & 1))
		move_down();
	look_at(y(), x());
	if (landing_floor())
		state() = on_its_back() ? OBJSTATE_TURN_AROUND_START : OBJSTATE_WALK;
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(RoboMouseFunc), [](GB *gb) { RoboMouse(gb).init(); }},
	{OBJECT_UPDATE(RoboMouseFunc__Func_488f7), [](GB *gb) { RoboMouse(gb).appear(); }},
	{OBJECT_UPDATE(RoboMouseFunc__Func_4892a), [](GB *gb) { RoboMouse(gb).update(); }},
};

} // namespace wl3::level

using RoboMouse = wl3::level::RoboMouse;

PORT_LOCAL_EX(RoboMouseFunc, Func_48cec, 0, ALL_REGISTERS) { RoboMouse(gb).break_blocks(RoboMouse::LEFT, 0x0e); }
PORT_LOCAL_EX(RoboMouseFunc, Func_489e8, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_ACTIVATE); }
PORT_LOCAL_EX(RoboMouseFunc, Func_489fe, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_5A); }
PORT_LOCAL_EX(RoboMouseFunc, Func_489ff, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_24); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a05, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_54); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a0b, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_25); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a11, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_55); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a17, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_22); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a1d, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_52); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a23, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_23); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a29, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_53); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a2f, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_26); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a35, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_56); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a3b, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_27); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a41, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_57); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a47, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_VANISH_TOUCH); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48ae9, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_3A); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48b13, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48b21, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48b2b, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48b30, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48c4d, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48c60, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48cc6, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48cd7, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_SPECIAL_2); }
