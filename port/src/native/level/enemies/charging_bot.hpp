// The robots that walk the floor until Wario's level and close, then charge
// at him with a weapon out until a wall or an edge, where they turn back
// twice (wCurObjVar1 counts).
#pragma once

#include "enemy.hpp"

namespace wl3::level {

class ChargingBot : public Enemy {
protected:
	struct Weapon {
		Look aim, charge, turn, stop, put_away;
		uint8_t aim_frames, stop_frames;
		uint8_t interaction; // when charging
	};
	ChargingBot(GB *gb, uint8_t code_bank, const Kind &kind, const Weapon &weapon)
		: Enemy(gb, code_bank, kind), weapon_(weapon) {}

	virtual bool ignores_wario() const { return false; }
	virtual void draw_weapon() {}

	void walk() override;
	void own_state(uint8_t state) override;
	void touched(uint8_t side_state) override;
	void start_standing_fall() override;
	void standing_fall() override;
	void set_hit_box() override { set_sides(-6, 5); }

private:
	enum : uint8_t { AIMING = OBJSTATE_SPECIAL_1, CHARGING = OBJSTATE_SPECIAL_2, TURNING_BACK = OBJSTATE_5A, STOPPED = OBJSTATE_5B };

	void aim();
	void charge();
	void end_charge();
	void turn_back();
	void roll(Side side);
	void set_charge_box();

	const Weapon &weapon_;
};

} // namespace wl3::level
