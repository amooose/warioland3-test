// The beam bot (beam_bot.asm): fires a beam at Wario when he's level and
// close, which splits him in two. At an edge it waits a while.
#include "enemy.hpp"

namespace wl3::level {

class BeamBot : public Enemy {
public:
	explicit BeamBot(GB *gb) : Enemy(gb, BANK_BeamBotFunc, KIND) {}

	void start() { set_update(INIT); }
	void init()
	{
		Enemy::init(UPDATE);
		reset();
	}

	// -- The beam, an object of its own --
	void beam_start(bool right)
	{
		set_update(right ? BEAM_UPDATE_RIGHT : BEAM_UPDATE_LEFT);
		flags() |= OBJFLAG_NO_COLLISION;
		play_sfx(SFX_07C);
		beam(right);
	}
	void beam(bool right)
	{
		if (state_duration() && count_down())
			set_frameset(right ? ADDR_Frameset_68ef8 : ADDR_Frameset_68ef3);
		beam_move(right ? ADDR_Data_60630 : ADDR_Data_60610);
	}
	void beam_move(uint16_t movement)
	{
		if (state()) { // it hit him
			state() = 0;
			play_sfx(SFX_07D);
		}
		apply_x_movement(movement);
	}

private:
	enum : uint8_t { FIRING = OBJSTATE_SPECIAL_1, FIRED = OBJSTATE_SPECIAL_2 };
	static constexpr uint8_t HALF_WIDTH = 5;

	void set_hit_box() override { set_sides(-6, 5); }

	void start_walking() override
	{
		Enemy::start_walking();
		state_duration() = 100; // to wait at an edge
	}

	void walk() override
	{
		if (shaken())
			return;
		if (mem_.transformation() != TRANSFORMATION_SPLIT && (flags() & OBJFLAG_ON_SCREEN)
			&& notices_wario(28, 72, FIRING, FIRING_LOOK, 41))
			return;
		if (!on_floor())
			return;
		if (at_edge(HALF_WIDTH)) {
			if (!(mem_.global_counter() & 1)) // its legs go half as fast
				frame_duration() = frame_duration() + 1;
			if (count_down())
				state() = OBJSTATE_TURN_AROUND_START;
		} else if (at_wall(HALF_WIDTH)) {
			state() = OBJSTATE_TURN_AROUND_START;
		} else {
			move_ahead_slowly();
		}
	}

	void own_state(uint8_t which) override
	{
		if (which != FIRING && which != FIRED) {
			reset();
			return;
		}
		if (shaken())
			return;
		const bool over = count_down();
		if (which == FIRED) {
			if (over)
				state() = OBJSTATE_TURN_AROUND_START;
		} else if (over) {
			enter(FIRED, FIRED_LOOK, 50);
		} else if (state_duration() == 25) {
			create_object_at_offset(facing_right() ? ADDR_ObjParams_BeamRight : ADDR_ObjParams_BeamLeft);
		}
	}

	static constexpr uint16_t INIT = ADDR_BeamBotFunc__Init;
	static constexpr uint16_t UPDATE = ADDR_BeamBotFunc__Update;
	static constexpr uint16_t BEAM_UPDATE_LEFT = ADDR_BeamFunc_Left__Update;
	static constexpr uint16_t BEAM_UPDATE_RIGHT = ADDR_BeamFunc_Right__Update;
	static constexpr Kind KIND{STATES, {ADDR_Frameset_68e77, ADDR_Frameset_68e80}, {ADDR_Frameset_68eb1, ADDR_Frameset_68eb4},
		{ADDR_Frameset_68eb7, ADDR_Frameset_68ec0}, {ADDR_Frameset_68ec9, ADDR_Frameset_68ece},
		{ADDR_Frameset_68ed3, ADDR_Frameset_68eda}, 17, 6};
	static constexpr Look FIRING_LOOK{ADDR_Frameset_68e89, ADDR_Frameset_68e96};
	static constexpr Look FIRED_LOOK{ADDR_Frameset_68ea3, ADDR_Frameset_68eaa};
};

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(BeamBotFunc), [](GB *gb) { BeamBot(gb).start(); }},
	{OBJECT_UPDATE(BeamBotFunc__Init), [](GB *gb) { BeamBot(gb).init(); }},
	{OBJECT_UPDATE(BeamBotFunc__Update), [](GB *gb) { BeamBot(gb).update(); }},
	{OBJECT_UPDATE(BeamFunc_Left), [](GB *gb) { BeamBot(gb).beam_start(false); }},
	{OBJECT_UPDATE(BeamFunc_Right), [](GB *gb) { BeamBot(gb).beam_start(true); }},
	{OBJECT_UPDATE(BeamFunc_Left__Update), [](GB *gb) { BeamBot(gb).beam(false); }},
	{OBJECT_UPDATE(BeamFunc_Right__Update), [](GB *gb) { BeamBot(gb).beam(true); }},
};

} // namespace wl3::level

using BeamBot = wl3::level::BeamBot;

PORT_LOCAL_EX(BeamBotFunc, Func_46691, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(BeamBotFunc, Func_466cb, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_466e7, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(BeamBotFunc, Func_4672c, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_SPECIAL_2); }
PORT_LOCAL_EX(BeamBotFunc, Func_46748, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(BeamBotFunc, Func_46769, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(BeamBotFunc, Func_46874, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_4687c, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_468aa, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_468cf, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(BeamBotFunc, Func_468dd, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_46902, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(BeamBotFunc, Func_46910, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(BeamBotFunc, Func_46918, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(BeamBotFunc, Func_46945, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(BeamBotFunc, Func_46954, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(BeamBotFunc, Func_4696e, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(BeamBotFunc, Func_4697c, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(BeamBotFunc, Func_46989, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_469b2, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(BeamBotFunc, Func_469e2, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_469ec, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_46a1e, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(BeamBotFunc, Func_46a28, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(BeamBotFunc, Func_46a32, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_46a3c, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_46a62, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_46a75, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_46a88, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(BeamBotFunc, Func_46aa9, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(BeamBotFunc, Func_46ab9, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(BeamBotFunc, Func_46ada, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(BeamBotFunc, Func_46aeb, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_12); }
PORT_EX(BeamFunc, 0, ALL_REGISTERS) { BeamBot(gb).beam_move(REG_BC(gb)); }
