// Hanging from a rail's hook, until he lets go or it ends.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class OnRail : Transformed {
public:
	explicit OnRail(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP4_BANK) {}

	void enter();
	void update();

private:
	void let_go(Transition next);
};

} // namespace wl3::level::wario
