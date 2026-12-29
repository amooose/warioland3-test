// Crazy Wario: spun until dizzy, he staggers about by himself.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class Crazy : Transformed {
public:
	explicit Crazy(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP3_BANK) {}

	void enter_spinning();

	void update_spinning();
	void update_dizzy();
	void update_staggering();
	void update_turning();
	void update_airborne();

private:
	void enter_dizzy();
	void enter_staggering();
	void enter_turning();
	void enter_airborne();
	void jump();
	void stagger();
	void stagger_on(int distance);
	void dust() { particle_at_wario(PARTICLE_DUST); }
};

} // namespace wl3::level::wario
