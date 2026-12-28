// Electrocuted: Wario bounces along, sparking, until he's dizzy.
#pragma once

#include "transformed.hpp"

namespace wl3::level::wario {

class Electric : Transformed {
public:
	explicit Electric(GB *gb) : Transformed(gb, BANK_UpdateWarioStates_Group3) {}

	void update_start();
	void update_bouncing();
	void update_dizzy() { recover_after_animation(OAM1); }

private:
	void shake_crouched();
	void bounce();
	void enter_dizzy();
	void back_up_pos();
	void restore_pos();
};

} // namespace wl3::level::wario
