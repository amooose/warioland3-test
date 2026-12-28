// The menus' V-Blank function (home/vblank.asm).
#include "vblank.hpp"

namespace wl3::home {

namespace {

class DefaultVBlank : public home::VBlankFunction {
public:
	explicit DefaultVBlank(GB *gb) : VBlankFunction(gb) {}

	// VBlank_TimeAttackDescription.Func, as copied to wVBlankFunc (see
	// ram_code.c)
	void run()
	{
		scroll();
		transfer_sprites();
	}
};

} // namespace

} // namespace wl3::home

using wl3::home::DefaultVBlank;

PORT_LOCAL_EX(VBlank_TimeAttackDescription, Func, 0, ALL_REGISTERS) { DefaultVBlank(gb).run(); }
