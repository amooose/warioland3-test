// Jumping and falling, and how he lands: on his feet, hard, or smashing
// the ground.
#pragma once

#include "normal.hpp"

namespace wl3::level::wario {

class InAir : Normal {
public:
	explicit InAir(GB *gb) : Normal(gb) {}

	void jump();
	void jump_out_of_water();
	void jump_out_of_sand();
	void stand_up(); // from a crouch in the air, going on as he was
	void fall();
	void fall_on(); // with A still held from the jump

	void walk_right() { walk_in_air(true); }
	void walk_left() { walk_in_air(false); }

	void land_softly();
	void pound_ground();
	void shake_the_ground(); // with the super jump slam overalls

	void update();
	void update_landing();
	void update_smashing();

private:
	void enter();
	bool climbs_on(); // to a ladder or a fence
	void land_hard();
	bool smashes_ground();
	void enter_smashing(Animation animation);
};

} // namespace wl3::level::wario
