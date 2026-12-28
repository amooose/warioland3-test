// The enemies that throw something at Wario when he's level and close, run
// off to the next wall or edge, and turn back to throw again. Bumped, they
// may throw one up.
#pragma once

#include "enemy.hpp"

namespace wl3::level {

class Thrower : public Enemy {
protected:
	struct Throwing {
		uint8_t half_width;
		Look aim, run, turn, pause;
		uint8_t aim_frames, throws_at, turn_frames, pause_frames;
		uint8_t shaken_state; // while it aims
		uint16_t throw_left, throw_right, bumped_left, bumped_right; // the objects
	};
	Thrower(GB *gb, uint8_t code_bank, const Kind &kind, const Throwing &throwing)
		: Enemy(gb, code_bank, kind), throwing_(throwing) {}

	virtual bool holds_one(uint8_t frame) const = 0; // in this frame of its walk

	virtual void let_go(); // throws it
	bool shaken() override { return Enemy::shaken(OBJSTATE_1A); } // it hops
	void reset() override;
	void walk() override;
	void start_turning() override;
	void own_state(uint8_t state) override;
	void start_bumped(Side from) override;
	void bumped_by(Side from) override;

private:
	enum : uint8_t {
		TURNING_TO_RUN = OBJSTATE_2B,
		TURNING_BACK = OBJSTATE_2C,
		THROWING = OBJSTATE_5A,
		RUNNING = OBJSTATE_5B,
		PAUSING = OBJSTATE_5C,
	};

	void throw_one();
	void start_running();

	const Throwing &throwing_;
};

} // namespace wl3::level
