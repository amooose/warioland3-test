// The tests' entry points into overworld/scene_common.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/scene_common.cpp"
#include "hook.hpp"

using wl3::overworld::SceneCommon;

// Each scene's C++ calls these directly; the hooks are for the fuzzer (and
// _InitPrologue's C, which reads no register after them)
PORT_EX(ApplySceneWarioMovementRight, 0, ALL_REGISTERS) { SceneCommon(gb).walk(true); }
PORT_EX(ApplySceneWarioMovementLeft, 0, ALL_REGISTERS) { SceneCommon(gb).walk(false); }
PORT_EX(ClearGeneralSceneRAM, 0, ALL_REGISTERS) { SceneCommon(gb).clear_scene_ram(); }
PORT_EX(ClearSceneObjsRAM, 0, ALL_REGISTERS) { SceneCommon(gb).clear_scene_objs(); }
PORT_EX(VBlank_PrologueEpilogue, 0, ALL_REGISTERS) { SceneCommon(gb).set_vblank(); }
PORT_EX(Func_ac9e4, 0, ALL_REGISTERS) { SceneCommon(gb).set_pal_config(wl3::Memory(gb).ob_pal_config(), REG_DE(gb)); }
PORT_EX(Func_ac9e9, 0, ALL_REGISTERS) { SceneCommon(gb).set_pal_config(wl3::Memory(gb).bg_pal_config(), REG_DE(gb)); }
PORT_EX(Func_aca09, 0, ALL_REGISTERS) { SceneCommon(gb).copy_temp_pals(); }
PORT_EX(Func_aca20, 0, ALL_REGISTERS) { SceneCommon(gb).white_pals(wTempPals1); } // unreferenced
PORT_EX(Func_aca25, 0, ALL_REGISTERS) { SceneCommon(gb).white_pals(wTempPals2); }
PORT_EX(Func_aca28, 0, ALL_REGISTERS) { SceneCommon(gb).white_pals(REG_HL(gb)); }
PORT_EX(Func_ac9ca, 0, ALL_REGISTERS) { SceneCommon(gb).fade(); }
PORT_EX(PrologueFade, 0, ALL_REGISTERS) { SceneCommon(gb).prologue_fade(); }
PORT_EX(HandleTempleShakeAndRocks, 0, ALL_REGISTERS) { SceneCommon(gb).temple_shake(); }
PORT_EX(FillClearedTextBuffer, 0, ALL_REGISTERS) { SceneCommon(gb).fill_cleared_text_buffer(); }
PORT_EX(InitTextPrinting, 0, ALL_REGISTERS) { SceneCommon(gb).init_text(); }
PORT_EX(LoadCurTextPageBufferPage, 0, ALL_REGISTERS) { SceneCommon(gb).load_page(); }
PORT_EX(Func_acaf3, 0, ALL_REGISTERS) { SceneCommon(gb).next_page(); }
PORT_EX(Func_aca9e, 0, ALL_REGISTERS) { SceneCommon(gb).print_page(); }
PORT_EX(Func_acae7, 0, ALL_REGISTERS) { SceneCommon(gb).print_page_without_header(); }
PORT_EX(Func_acacd, 0, ALL_REGISTERS) { SceneCommon(gb).wait_for_a(); }
PORT_EX(PrintTextWithHeader, 0, ALL_REGISTERS) { SceneCommon(gb).print_with_header(); }
PORT_EX(PrintTextWithoutHeader, 0, ALL_REGISTERS) { SceneCommon(gb).print_without_header(); }
PORT_EX(ClearTextbox, 0, ALL_REGISTERS) { SceneCommon(gb).clear_textbox(); }
PORT_EX(ClearTextboxExceptHeader, 0, ALL_REGISTERS) { SceneCommon(gb).clear_textbox_except_header(); }
PORT_EX(LoadNextObjectiveText, 0, ALL_REGISTERS) { SceneCommon(gb).load_next_objective(); }

// inside SceneCommon
PORT_COVERED(Func_aca6d);
PORT_COVERED(Func_ac9ec);
PORT_COVERED(ClearText);
PORT_COVERED(ClearTextboxAtCoord);
PORT_COVERED(DelayTextThenGoToNextLine);
PORT_COVERED(GoToNextLine);
PORT_COVERED(PrintText);
PORT_COVERED(PrintText_Line1);
PORT_COVERED(PrintText_Line2);
PORT_COVERED(PrintText_Line3);
PORT_COVERED(PrintText_Line4);
