// Bumping into walls and enemies, stings, being picked up, and the ground
// shaking under him.
#pragma once

#include "normal.hpp"

namespace wl3::level::wario {

class Hurt : Normal {
public:
	explicit Hurt(GB *gb) : Normal(gb) {}

	void bump(); // off a wall: up, or down if he's in the air
	void bump_up();
	void bump_up_silently();
	void enter_bumping_enemy();
	void enter_stung();
	void lose_transformation_to_sting();
	void enter_picked_up();

	void update_bumping();
	void update_bumping_enemy();
	void update_stung();
	void update_recovering_from_sting();
	void update_picked_up();
	void update_stunned();

	// Every frame, whatever he's doing
	void update_ground_shake();
	void update_invincibility();

private:
	void enter_bumping();
	void move_in_bump();
	bool bump_rises();

	bool bounces_on();
	void flash();

	bool stunned_by_shake() const;
	void enter_stunned();
	void enter_shaken_off_ladder();
};

} // namespace wl3::level::wario
