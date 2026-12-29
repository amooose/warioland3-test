// Wario falls asleep when nobody plays, until a button is pressed.
#pragma once

#include "state.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class Sleeping : WarioState {
public:
	explicit Sleeping(GB *gb) : WarioState(gb, rom::UPDATE_WARIO_STATES_GROUP2_BANK) {}

	void enter();
	void update();

private:
	// wWarioStateCounter
	enum Phase : uint8_t { DOZING_OFF, ASLEEP, WAKING_UP };
	void next_phase(Animation animation);
};

} // namespace wl3::level::wario
