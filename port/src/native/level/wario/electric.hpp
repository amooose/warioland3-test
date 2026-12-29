// Electrocuted: Wario bounces along, sparking, until he's dizzy.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class Electric : Transformed {
public:
	explicit Electric(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP3_BANK) {}

	void enter_start();
	void update_start();
	void update_bouncing();
	void update_dizzy() { recover_after_animation(OAM1); }

private:
	void shake_crouched();
	void bounce();
	void enter_dizzy();
};

} // namespace wl3::level::wario
