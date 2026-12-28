// The tests' entry points into overworld/vblank.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/vblank.cpp"
#include "hook.hpp"

using wl3::overworld::set_vblank_cutscene;
using wl3::overworld::update_ow_tilemap_vdma;

// Each leaves a, wVirtualOAM's page, for the sprites' transfer
PORT_EX(VBlank_Cutscene, 0, ALL_REGISTERS) { set_vblank_cutscene(gb); }
PORT_EX(Func_1d8c2c, 0, ALL_REGISTERS) { update_ow_tilemap_vdma(gb); }
PORT_COVERED(VBlank_Overworld);
PORT_COVERED(VBlank_OWScene);
