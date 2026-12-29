// Zombie Wario: he falls apart on landing and slips through thin floors;
// light turns him back.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class Zombie : Transformed {
public:
	explicit Zombie(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP3_BANK) {}

	void enter_standing();
	void enter_knocked_back();
	void enter_recovering();

	void update_standing();
	void update_walking();
	void update_turning();
	void update_airborne();
	void update_landing();
	void update_slipping_through_floor();
	void update_recovering();
	void update_knocked_back();
	void update_writhing();

private:
	// What he does once his body is together again (wWarioStateCounter)
	enum Landing : uint8_t { GET_UP, SLIP_THROUGH, SLIPPED_THROUGH };

	void enter_walking();
	void enter_turning();
	void enter_airborne(Animation animation);
	void enter_landing();
	void enter_slipping_through_floor();
	void enter_writhing();
	void jump();
	void fall();
	void drop();
	void stand_by_input();
	void walk_by_input();
	bool on_thin_floor();
	state::Sound sound_{gb_};
};

} // namespace wl3::level::wario
