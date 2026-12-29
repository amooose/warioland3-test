// Sliding to a stop on slippery ground: standing, crouched, or holding an
// object.
#pragma once

#include "state.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class Slipping : WarioState {
public:
	explicit Slipping(GB *gb) : WarioState(gb, rom::UPDATE_WARIO_STATES_GROUP2_BANK) {}

	void enter();
	void enter_crouched();
	void enter_holding();

	void update();
	void update_crouched();
	void update_holding();

private:
	// How long he slips at each speed, in frames from the start
	struct Slide {
		uint8_t fast;     // 2 pixels a frame until here
		uint8_t slow;     // then 1
		uint8_t crawling; // then 1 every other frame, and he stops
		bool stops_after; // past the end too, not just on that frame
	};
	static constexpr Slide STANDING_SLIDE{0x08, 0x0f, 0x15, false};
	static constexpr Slide CROUCHED_SLIDE{0x06, 0x0a, 0x0e, true}; // may start part way

	// While standing, wWarioStateCycles is the way he slips, plus this once
	// he turns, and again once he walks against it
	static constexpr uint8_t TURNING = 2;
	static constexpr uint8_t WALKING = 4;

	void crouch();
	void turn_against_slide();
	void face_slide_direction() { wario_.direction() = wario_.state_cycles() & 1; }
	bool slip_to_stop(uint8_t state, Transition fall, bool follow_ground, const Slide &slide);
	bool slip(const Slide &slide);
};

} // namespace wl3::level::wario
