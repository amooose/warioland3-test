// The temple, inside (bank2b.asm): Wario walks in, the hidden figure
// tells him what's next (or, with the gold music box, reveals himself:
// HiddenFigureRevealScene, still by address) and he walks out.
#pragma once

#include "stepped_scene.hpp"

namespace wl3::overworld {

class TempleScene : public SteppedScene {
public:
	explicit TempleScene(GB *gb) : SteppedScene(gb, BANK_HandleEnterTempleWithAllMusicBoxesScene) {}

	void init(); // _InitTempleScene
	void update(); // _UpdateTempleScene
	void reveal(); // HiddenFigureRevealScene
	void enter_with_music_boxes(); // HandleEnterTempleWithAllMusicBoxesScene
	void show_music_boxes(); // Func_ad445
	void figure_appears(); // HandleHiddenFigureReveal
	void music_boxes(); // HandleTempleMusicBoxes
	void shake_scene(); // HandleTempleShakeScene
	void wario_panic(); // HandleTempleWarioPanic
	void left_hand(); // DoHiddenFigureLeftHandMovement
	void right_hand(); // DoHiddenFigureRightHandMovement

private:
	void music_box_hover(int index); // HandleTempleMusicBox1Hover and the like
	void fight(); // SetFightAgainstAHiddenFigure
	void hdma(uint8_t vram_bank, uint16_t src, uint8_t dest_hi);
	void panic_then_next(); // .Func_ad16a
	void close_mouth(); // .HandleHiddenFigureMouthClosing
	void next_state(); // .NextState
	void step(); // .UpdateScene
	void leave(); // .exit
	void temple_music(); // .DelayAndPlayTempleMusic
};

} // namespace wl3::overworld
