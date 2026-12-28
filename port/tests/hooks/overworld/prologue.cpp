// The tests' entry points into overworld/prologue.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/prologue.cpp"
#include "hook.hpp"

using wl3::overworld::Prologue;

// The cutscene's entries, then the prologue
PORT_EX(InitPrologue, 0, ALL_REGISTERS)
{
	wl3::Routines(gb).in_bank(BANK__InitPrologue, ADDR__InitPrologue, [&] { Prologue(gb).load(); });
}
PORT_EX(_InitPrologue, 0, ALL_REGISTERS) { Prologue(gb).load(); }
PORT_EX(PrologueFunc, 0, ALL_REGISTERS)
{
	wl3::Routines(gb).in_bank(BANK_Prologue, ADDR_Prologue, [&] { Prologue(gb).update(); });
}
PORT_EX(Prologue, 0, ALL_REGISTERS) { Prologue(gb).update(); }
PORT_EX(Func_ae1de, 0, ALL_REGISTERS) { Prologue(gb).music_box_close_up(); }
PORT_EX(Prologue_WarioEnterCave, 0, ALL_REGISTERS) { Prologue(gb).enter_cave(); }
PORT_EX(Prologue_WarioSuckedIntoMusicBox, 0, ALL_REGISTERS) { Prologue(gb).sucked_into_music_box(); }
PORT_EX(Func_ae55c, 0, ALL_REGISTERS) { Prologue(gb).wake_up(); }
PORT_EX(Func_ae641, 0, ALL_REGISTERS) { Prologue(gb).bow(); }
PORT_EX(Func_ae668, 0, ALL_REGISTERS) { Prologue(gb).walk_off(); }
PORT_EX(Prologue_WarioFallFromPlane, 0, ALL_REGISTERS) { Prologue(gb).fall_from_plane(); }
PORT_EX(Prologue_WarioWalkToCaveEntrance, 0, ALL_REGISTERS) { Prologue(gb).walk_to_cave(); }
PORT_EX(Func_ae8bb, 0, ALL_REGISTERS) { Prologue(gb).plane_parts(); }
PORT_EX(Func_ae523, 0, ALL_REGISTERS) { Prologue(gb).wario_flicker(); }

// Only Prologue_WarioEnterCave runs these (the glow).
PORT_COVERED(Func_ae2dd);
PORT_COVERED(Func_ae2ed);
PORT_COVERED(Func_ae2f5);
PORT_COVERED(Func_ae2fb);
PORT_COVERED(Func_ae2fc);
PORT_COVERED(Func_ae303);
PORT_COVERED(Func_ae30e);

// Only Func_ae55c, Func_ae641 and Func_ae668 run these (their steps).
PORT_COVERED(Func_ae585);
PORT_COVERED(Func_ae58d);
PORT_COVERED(Func_ae599);
PORT_COVERED(Func_ae5a8);
PORT_COVERED(Func_ae5b1);
PORT_COVERED(Func_ae5d0);
PORT_COVERED(Func_ae5dc);
PORT_COVERED(Func_ae5f0);
PORT_COVERED(Func_ae5f5);
PORT_COVERED(Func_ae5fd);
PORT_COVERED(Func_ae60c);
PORT_COVERED(Func_ae618);
PORT_COVERED(Func_ae61d);
PORT_COVERED(Func_ae630);
PORT_COVERED(Func_ae63c);
PORT_COVERED(Func_ae652);
PORT_COVERED(Func_ae657);
PORT_COVERED(Func_ae663);
PORT_COVERED(Func_ae683);
PORT_COVERED(Func_ae68b);
PORT_COVERED(Func_ae69c);
PORT_COVERED(Func_ae6a1);
PORT_COVERED(Func_ae6a6);
PORT_COVERED(Func_ae6ae);
PORT_COVERED(Func_ae6b3);
PORT_COVERED(Func_ae6c1);
PORT_COVERED(Func_ae6ce);

// Only Func_ae8bb runs these (the plane's parts).
PORT_COVERED(Func_ae915);
PORT_COVERED(SetSceneObjCoordAndState);
PORT_COVERED(Func_ae924);
PORT_COVERED(Func_ae9ee);
PORT_COVERED(Func_aeb0d);
PORT_COVERED(Func_aec1f);
PORT_COVERED(Func_ae9d0);
PORT_COVERED(Func_ae9da);
PORT_COVERED(Func_ae9e4);

// Every scene has these (SteppedScene).
PORT_COVERED(Func_ad330);
PORT_COVERED(Func_ad335);
PORT_COVERED(Func_ad011);
PORT_COVERED(Func_ad016);
PORT_COVERED(Func_aca63);
PORT_COVERED(Func_ad329);
PORT_COVERED(Func_ad33c);
PORT_COVERED(Prologue_Delay);
PORT_COVERED(Prologue_Next);
PORT_COVERED(Prologue_Finish);
PORT_COVERED(Func_ae1c2);
PORT_COVERED(Func_ae1c9);
PORT_COVERED(Func_ae1d5);
PORT_COVERED(Func_af130);
PORT_COVERED(Func_af135);
