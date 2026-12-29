// Wario on fire: he runs about, bouncing off the walls, until he's burning
// all over (Hot Wario), whom the player can steer; then he burns out.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class OnFire : Transformed {
public:
	explicit OnFire(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP3_BANK) {}

	void catch_fire();
	void enter_running();
	void bounce_off(); // what he ran into

	void update_running();
	void update_running_airborne();
	void update_hot();
	void update_hot_airborne();
	void update_burnt() { recover_after_animation(OAM1); }

private:
	void run();
	void jump();
	void fall();
	void enter_running_airborne();
	void back_away(int distance);
	void keep_running_animation();

	void enter_hot();
	void fall_hot();
	void enter_burnt();
	void steer_hot();
	void heat_up(uint16_t frames_left);

	void put_out(); // in water
};

} // namespace wl3::level::wario
