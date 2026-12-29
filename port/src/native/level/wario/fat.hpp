// Fat Wario: he walks slowly, smashes what he lands on, and gets thin
// again after a while.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class Fat : Transformed {
public:
	explicit Fat(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP3_BANK) {}

	void enter_eating();
	void enter_bumped();

	void update_bumped();
	void update_eating();
	void update_standing();
	void update_walking();
	void update_turning();
	void update_airborne();
	void update_landing();
	void update_sinking();
	void update_recovering() { recover_after_animation(OAM1); }

private:
	void enter_standing();
	void enter_walking();
	void enter_turning();
	void enter_airborne(Animation animation);
	void enter_landing();
	void enter_sinking();
	void enter_recovering();
	void jump();
	void fall();
	void walk_by_input();
	bool digested(); // his time is over
};

} // namespace wl3::level::wario
