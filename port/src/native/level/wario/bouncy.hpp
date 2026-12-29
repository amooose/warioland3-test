// Bouncy Wario: squashed into a spring, he bounces off floors and ceilings
// until his time is over.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class Bouncy : Transformed {
public:
	explicit Bouncy(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP3_BANK) {}

	void enter_start();
	void bounce(); // high with A held

	void update_start();
	void update_on_floor();
	void update_airborne();
	void update_on_ceiling();
	void update_upside_down();
	void update_upside_down_landing();
	void update_last_bounce();

private:
	void enter_on_floor();
	void enter_airborne();
	void enter_on_ceiling();
	void enter_upside_down();
	void enter_upside_down_landing();
	void enter_last_bounce();
	void flash();
	bool running_out() const;
};

} // namespace wl3::level::wario
