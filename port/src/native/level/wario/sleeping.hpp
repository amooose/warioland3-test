// Wario falls asleep when nobody plays, until a button is pressed.
#pragma once

#include "state.hpp"

namespace wl3::level::wario {

class Sleeping : WarioState {
public:
	explicit Sleeping(GB *gb) : WarioState(gb, BANK_UpdateWarioStates_Group2) {}

	void enter();
	void update();

private:
	// wWarioStateCounter
	enum Phase : uint8_t { DOZING_OFF, ASLEEP, WAKING_UP };
	void next_phase(Animation animation);
};

} // namespace wl3::level::wario
