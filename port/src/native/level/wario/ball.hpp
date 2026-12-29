// Ball Wario, in Shoot's basketball game: he bounces about, gets thrown at
// the basket, and after the last goal is sent up out of the room.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class Ball : Transformed {
public:
	explicit Ball(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP4_BANK) {}

	void enter_start();
	void enter_shot(); // Shoot has him

	void update_start();
	void update_bouncing();
	void update_airborne();
	void update_turning();
	void update_shot();
	void update_thrown();
	void update_sent_up();

private:
	// What Shoot does with him (wAutoMoveState): with PHASE_STARTS, from
	// this frame
	enum ShotPhase : uint8_t { THROW, HELD, SQUEEZED, CHARGED };
	static constexpr uint8_t PHASE_STARTS = 0x80;

	void bounce(Animation animation);
	void enter_airborne();
	void enter_turning();
	void enter_thrown();
	void enter_sent_up();
	bool start_phase(uint8_t phase);
	void stop_flying();
	bool won();
	state::Bosses bosses_{gb_};
};

} // namespace wl3::level::wario
