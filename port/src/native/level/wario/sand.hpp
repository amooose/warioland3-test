// In quicksand: sinking, standing on the bottom, walking and jumping.
#pragma once

#include "state.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class InSand : WarioState {
public:
	explicit InSand(GB *gb) : WarioState(gb, rom::UPDATE_WARIO_STATES_GROUP2_BANK) {}

	void enter_sinking();

	void update_sinking();
	void update_jumping();
	void update_standing();
	void update_walking();
	void update_turning();

private:
	static constexpr uint8_t TOP_SPEED = 0x04; // wWalkVelIndex's limit

	void enter_jumping();
	void enter_standing();
	void enter_walking();
	void enter_turning();

	void sink_or_jump();
	void walk_by_input();
	void drift(); // sideways, off the ground
	void limit_speed();
	void animate_afloat();
};

} // namespace wl3::level::wario
