// Blown up by a fan: Wario floats on its air current, spinning at the top.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class OnFan : Transformed {
public:
	explicit OnFan(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP4_BANK) {}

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
