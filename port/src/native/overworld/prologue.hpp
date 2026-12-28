// The prologue (bank2b.asm, PrologueFunc's cutscene): Wario falls from
// the plane, finds the cave and the music box, is sucked in and wakes in
// the temple. Steps in w2d013 (frames in w2d014).
#pragma once

#include "stepped_scene.hpp"

namespace wl3::overworld {

class Prologue : public SteppedScene {
public:
	explicit Prologue(GB *gb) : SteppedScene(gb, BANK_Prologue) {}

	void load(); // _InitPrologue
	void update(); // Prologue
	void music_box_close_up(); // Func_ae1de
	void enter_cave(); // Prologue_WarioEnterCave
	void sucked_into_music_box(); // Prologue_WarioSuckedIntoMusicBox
	void wario_flicker(); // Func_ae523
	void wake_up(); // Func_ae55c
	void bow(); // Func_ae641
	void walk_off(); // Func_ae668
	void fall_from_plane(); // Prologue_WarioFallFromPlane
	void walk_to_cave(); // Prologue_WarioWalkToCaveEntrance
	void plane_parts(); // Func_ae8bb

private:
	void bounce(); // Prologue_WarioFallFromPlane.DoBounce
	void next_action(uint16_t counter); // Func_ae915
	void plane_part(int index); // Func_ae924 and the like
	void music_box_glow(); // Func_ae2dd
	void far_copy(uint8_t bank, uint16_t src, uint16_t dest, uint8_t count);
	void set_fade(uint8_t fade); // .Func_ae009
	void place_music_box(); // .Func_ae067
	void load_pals(uint16_t pals); // .Func_ae0ab
	void hdma(uint8_t vram_bank, uint16_t src, uint8_t dest_hi, uint8_t mode);
	void step(); // .PlayCutscene
};

} // namespace wl3::overworld
