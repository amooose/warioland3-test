// Vampire Wario, who turns into a bat and back with B.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class Vampire : Transformed {
public:
	explicit Vampire(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP3_BANK) {}

	void enter_transforming();

	void update_transforming();
	void update_standing();
	void update_walking();
	void update_turning();
	void update_airborne();

	void update_bat_transforming();
	void update_bat_standing();
	void update_bat_flying();
	void update_bat_falling();

private:
	void enter_standing();
	void enter_walking();
	void enter_turning();
	void enter_airborne();
	void jump();
	void fall();
	void stand_by_input();
	void walk_by_input();

	void enter_bat_transforming();
	void enter_bat_standing();
	void enter_bat_flying();
	void enter_bat_falling();
	void bat_flap_up();
	void bat_steer();
	void bat_change_back();
};

} // namespace wl3::level::wario
