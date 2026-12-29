// Flat Wario: squashed by something heavy, he floats down like paper.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class Flat : Transformed {
public:
	explicit Flat(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP3_BANK) {}

	void enter_squashed_down(); // under the object that hit him
	void enter_standing();
	void enter_stretching(); // held at both ends
	void enter_lifted(); // the object that holds him down goes up
	void fall();

	void update_squashed_down();
	void update_flattening();
	void update_standing();
	void update_walking();
	void update_jumping();
	void update_falling();
	void update_stretching();
	void update_sinking();
	void update_stretching_underwater();
	void update_held_down() {}
	void update_lifted();

private:
	void enter_flattening();
	void enter_walking();
	void enter_jumping();
	void enter_sinking();
	void enter_stretching_underwater();
	void enter_held_down();
	void walk_by_input();
	void glide();

	void flat_collision_box() { collision_box(-1, -8, -11, 11); }
	void bubbles() { particle_near(PARTICLE_BUBBLES, -4, -8); }
};

} // namespace wl3::level::wario
