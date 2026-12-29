// The epilogue (bank2b.asm): the old man's thanks, the music boxes, the
// transformation, the crowd, the gift, and Wario thrown out of the
// castle with its treasure. Steps in scene_step (frames in scene_frames); most
// have sub-steps in scene_sub_step (frames in scene_sub_frames).
#pragma once

#include "stepped_scene.hpp"
#include "../data/named.hpp"

namespace wl3::overworld {

class Epilogue : public SteppedScene {
public:
	explicit Epilogue(GB *gb) : SteppedScene(gb, rom::INIT_EPILOGUE_BANK) {}

	void init(); // _InitEpilogue
	void update(); // Func_af13c

private:
	void far_pals(uint8_t bank, uint16_t src, uint8_t *dest);
	void wait_fade(); // .Func_af41c
	void hdma(uint8_t bank, uint8_t vram_bank, uint16_t src, uint8_t dest_hi, uint8_t mode);
	void load_pals(); // .Func_af1bd
	void load_gift_pals(); // .Func_af1db
	void step(); // .Func_af14c
	void crowd(); // .Func_af8bc
	void crowd_start(); // .Func_af23e
	void old_man_talks(); // .Func_af376
	void music_boxes(); // .Func_af7af
	void transformation(); // .Func_af741
	void leave_on_gift(); // .Func_af670
	void thrown_out(); // .Func_af436
	void bounce_wario(); // .Func_af57b
	void bounce_treasure(); // .Func_af60d
};

} // namespace wl3::overworld
