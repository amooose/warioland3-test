// Wario is carried off: dragged down by a hand, or teleported by an enemy
// or in water.
#pragma once

#include "state.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class TakenAway : WarioState {
public:
	explicit TakenAway(GB *gb) : WarioState(gb, rom::UPDATE_WARIO_STATES_GROUP2_BANK) {}

	void enter_dragged_down();

	void update_dragged_down();
	void update_teleporting() { teleport(1, WST_STUNG); }
	void update_water_teleporting() { teleport(17, WST_WATER_STUNG); }

private:
	void teleport(uint8_t sound_frame, uint8_t next_state);
};

} // namespace wl3::level::wario
