// The tests' entry points into action_help/pals.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/action_help/pals.cpp"
#include "hook.hpp"
#include "../home/sprite_regs.hpp"

// unreferenced: hl = a sprite's y (on the BG map), x, frame and attributes,
// drawn from OAM_1e6bab
PORT_EX(Func_1e4b6d, 0, 0)
{
	const wl3::state::Sprites sprites(gb);
	wl3::Memory mem(gb);
	uint16_t obj = REG_HL(gb);
	sprites.cur_sprite_y_coord() = static_cast<uint8_t>(mem.sprite(obj).y() - wl3::state::Screen(gb).scy() + OAM_Y_OFS);
	sprites.cur_sprite_x_coord() = static_cast<uint8_t>(mem.sprite(obj).x() + OAM_X_OFS);
	sprites.cur_sprite_frame() = mem.sprite(obj).frame();
	sprites.cur_sprite_attributes() = mem.sprite(obj).attributes();
	wl3::home::set_sprite_regs(gb, wl3::home::load_sprite(gb, ROM(gb, OAM_1e6bab)));
}

// Only C++ modules call these now.
PORT_COVERED(LoadActionHelpOBPals);
PORT_COVERED(Func_1e4a47);
PORT_COVERED(LoadActionHelpBGPals);
PORT_COVERED(LoadActionHelpPalsWithWater);
PORT_COVERED(LoadActionHelpPalsWithoutWater);
PORT_COVERED(Func_1e48bc);
