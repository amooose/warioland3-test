// Picking up a treasure: Wario walks to the chest, laughs, opens it, walks
// off and shows it. One state follows the other, by itself.
#pragma once

#include "state.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class TakingTreasure : WarioState {
public:
	explicit TakingTreasure(GB *gb) : WarioState(gb, rom::UPDATE_WARIO_STATES_GROUP2_BANK) {}

	void enter_start(bool facing_right, uint8_t distance); // back out of the chest
	void update_start();
	void update_walk(); // to the chest, and away from it
	void update_turn_front();
	void update_laugh();
	void update_turn_back();
	void update_open();
	void update_turn_away();
	void update_look_front();
	void update_show();

private:
	void enter(uint8_t state, const Look &look, Animation animation);
	void walk_next(); // the state after this one is a walk
	bool animation_over() { return anim_and_ended(OAM2); }
	state::Particles particles_{gb_};
};

} // namespace wl3::level::wario
