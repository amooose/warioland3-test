// The barrels (barrel.asm): one floats on water, and sinks under Wario to
// carry him along; the other is thrown.
#include "throwable.hpp"

namespace wl3::level {

class Barrel : public Throwable {
public:
	explicit Barrel(GB *gb) : Throwable(gb, BANK_Barrel2Func, KIND) {}

private:
	static constexpr Kind KIND{.update = ADDR_Barrel2Func__Update, .whole = ADDR_Frameset_68a78, .broken = ADDR_Frameset_68a8b,
		.broken_frames = 14, .bump_speed = 2, .rolling_left = ADDR_Frameset_68a6f, .rolling_right = ADDR_Frameset_68a66};
};

class FloatingBarrel : public Object {
public:
	explicit FloatingBarrel(GB *gb) : Object(gb, BANK_Barrel1Func) {}

	void init()
	{
		flags() &= ~OBJFLAG_INVISIBLE;
		flags() |= OBJFLAG_NO_COLLISION;
		set_update(FLOAT_IDLE);
		set_frameset(ADDR_Frameset_68a7b);
		state_duration() = STEPPED_FRAMES;
		substate() &= ~OBJSUBFLAG_UNINITIALISED;
		mem_.cur_obj_coll_box_right() = 6;
		mem_.cur_obj_coll_box_left() = static_cast<uint8_t>(-7);
		mem_.cur_obj_coll_box_bottom() = static_cast<uint8_t>(-9);
	}
	void wait() // until Wario has stood on it for a moment
	{
		if (!(flags() & OBJFLAG_STEPPED)) {
			state_duration() = STEPPED_FRAMES;
			return;
		}
		flags() &= ~OBJFLAG_STEPPED;
		state_duration() = state_duration() - 1;
		if (state_duration())
			return;
		set_frameset(ADDR_Frameset_68a7e);
		state_duration() = 17;
		set_update(FLOAT_SINKING);
		var3() = 0;
	}
	void sink()
	{
		if (!state_duration()) {
			platform_y_movement(ADDR_Data_60a50);
			return;
		}
		state_duration() = state_duration() - 1;
		if (!state_duration())
			play_sfx(SFX_086);
	}

private:
	static constexpr uint8_t STEPPED_FRAMES = 10;
	static constexpr uint16_t FLOAT_IDLE = ADDR_Barrel1Func__Update1;
	static constexpr uint16_t FLOAT_SINKING = ADDR_Barrel1Func__Update2;
};

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(Barrel1Func), [](GB *gb) { FloatingBarrel(gb).init(); }},
	{OBJECT_UPDATE(Barrel1Func__Update1), [](GB *gb) { FloatingBarrel(gb).wait(); }},
	{OBJECT_UPDATE(Barrel1Func__Update2), [](GB *gb) { FloatingBarrel(gb).sink(); }},
	{OBJECT_UPDATE(Barrel2Func), [](GB *gb) { Barrel(gb).init(); }},
	{OBJECT_UPDATE(Barrel2Func__Update), [](GB *gb) { Barrel(gb).update(); }},
};

} // namespace wl3::level

using FloatingBarrel = wl3::level::FloatingBarrel;
using Barrel = wl3::level::Barrel;

PORT_LOCAL_EX(Barrel2Func, Func_435a6, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(Barrel2Func, Func_435c2, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_SPECIAL_3); }
PORT_LOCAL_EX(Barrel2Func, Func_435de, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(Barrel2Func, Func_435df, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(Barrel2Func, Func_435e7, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(Barrel2Func, Func_435f8, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(Barrel2Func, Func_435fc, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(Barrel2Func, Func_4360b, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(Barrel2Func, Func_43624, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(Barrel2Func, Func_4363d, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(Barrel2Func, Func_4364c, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(Barrel2Func, Func_4365c, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(Barrel2Func, Func_4366b, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(Barrel2Func, Func_4367c, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_12); }
PORT_LOCAL_EX(Barrel2Func, Func_43689, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_FULL_THROW_LEFT_START); }
PORT_LOCAL_EX(Barrel2Func, Func_43697, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_FULL_THROW_RIGHT_START); }
PORT_LOCAL_EX(Barrel2Func, Func_436a5, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(Barrel2Func, Func_436b3, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(Barrel2Func, Func_436c1, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(Barrel2Func, Func_436cf, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
