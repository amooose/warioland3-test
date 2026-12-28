// Blown up by a fan: Wario floats on its air current, spinning at the top.
#pragma once

#include "transformed.hpp"

namespace wl3::level::wario {

class OnFan : Transformed {
public:
	explicit OnFan(GB *gb) : Transformed(gb, BANK_UpdateWarioStates_Group4) {}

	void enter_start();
	void update_start();
	void update_lifting();
	void update_turning();
	void update_spinning();
	void update_recovering();

private:
	void enter_lifting();
	void enter_turning();
	void enter_spinning();
	void enter_recovering();

	void rise();
	void hum() { sfx_loop(12, SFX_07D); }
};

} // namespace wl3::level::wario
