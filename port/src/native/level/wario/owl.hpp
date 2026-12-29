// Wario carried by the owl: slowly by itself, faster the way the d-pad says.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class WithOwl : Transformed {
public:
	explicit WithOwl(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP4_BANK) {}

	void enter_grabbing();

	void update_grabbing();
	void update_slow();
	void update_fast();
	void update_releasing();
	void update_falling();

private:
	void enter_slow();
	void enter_fast();
	void fly_ahead(); // slowly, the way he faces
	void release();

	bool taken_from_flight(uint8_t state); // at the start of a flying update
	bool flying_vertically() const { return wario_.swimming_direction_input() & (PAD_UP | PAD_DOWN); }
	uint8_t heading() const; // one of the d-pad's directions
	void turn_back(uint8_t heading);
};

} // namespace wl3::level::wario
