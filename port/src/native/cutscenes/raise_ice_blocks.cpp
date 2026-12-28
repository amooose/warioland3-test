#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene30Func: fade in; something is struck three times, then rises,
// letting go of three bubbles that float up
class RaiseIceBlocks final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene30, Func_9ded4
void RaiseIceBlocks::load()
{
	home::load_far_tiles(gb_, BANK_LevelMainTiles7, ADDR_LevelMainTiles7);
	load_cutscenes8_5_gfx_vram1(gb_);
	load_cutscene_bg_maps(gb_, 26);
	clear_temp_pals(gb_);
	place(wSceneObj2, 88, 98, 0x03);
	place(wSceneObj3, 88, 70, 0x01);
	mem_.scene_obj4_y_coord() = 72;
	mem_.scene_obj4_x_coord() = 82;
	mem_.scene_obj5_y_coord() = 68;
	mem_.scene_obj5_x_coord() = 70;
	mem_.scene_obj6_y_coord() = 60;
	mem_.scene_obj6_x_coord() = 52;
	draw_scene();
}

void RaiseIceBlocks::play()
{
	// .Func_9dfb6, .Func_9dfa6, .Func_9dfae: the bubbles up on even frames,
	// gone at y $20
	for (uint16_t obj : {wSceneObj4, wSceneObj5, wSceneObj6}) {
		uint16_t state = static_cast<uint16_t>(obj + 6);
		if (!mem_[state] || (wram_.scene_frames() & 1))
			continue;
		if (--mem_[obj] == 0x20)
			mem_[state] = 0;
	}
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9df3c
		clear_temp_bg_ob_pals(gb_);
		load_pals1(BANK_Pals_b8500, ADDR_Pals_b8500);
		load_pals2(BANK_Pals_b8500, ADDR_Pals_b8500);
		advance();
		break;
	case 2: // Func_9cdbd
		fade();
		break;
	case 3: // .Func_9df52
		wait(10);
		break;
	case 4: // .Func_9df57
	case 6:
	case 8:
		set_state(wSceneObj2, 0x02);
		advance();
		break;
	case 5: // .Func_9df62
	case 7:
	case 9:
		if (mem_.scene_obj2_state() == 0x03)
			advance();
		break;
	case 10: // .Func_9df6b
		wait(30);
		break;
	case 11: { // .Func_9df70: up a pixel every 8 frames, letting the bubbles go
		if (wram_.scene_frames() & 0x07)
			break;
		uint8_t y = --mem_.scene_obj3_y_coord();
		uint16_t bubble = y == 0x48 ? wSceneObj4State : y == 0x44 ? wSceneObj5State : y == 0x3c ? wSceneObj6State : 0;
		if (bubble) {
			mem_[bubble] = 0x04;
			play_sfx(mem_, SFX_00F);
			break;
		}
		if (y == 0x20)
			advance();
		break;
	}
	case 12:
		end(20);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// Func_9f5a0: wSceneObj4, 6, 2, 3 and 5; state 2 (on to 3) thuds at
// wSceneObj2's frame 3, once each time (wSceneObj2Unk7 remembers)
void RaiseIceBlocks::draw_scene()
{
	for (uint16_t state : {wSceneObj4State, wSceneObj6State, wSceneObj2State, wSceneObj3State, wSceneObj5State}) {
		for (;;) {
			uint8_t s = mem_[state];
			if (!s)
				break;
			uint16_t obj = animate(state, frameset(ADDR_Func_9f5a0 + 0x3d, s));
			if (mem_[state] == 0x02) {
				// .Func_9f5e5
				uint8_t frame = mem_.scene_obj2_frame();
				uint8_t &hit = mem_.scene_obj2_unk7();
				if (!hit) {
					if (frame == 0x03) {
						play_sfx(mem_, SFX_0BA);
						hit = 1;
					}
				} else if (frame != 0x03) {
					hit = 0;
				}
				if (next_state_when_done(obj, 0x03))
					continue;
			}
			draw(obj, ADDR_OAM_be807);
			break;
		}
	}
}

} // namespace

const Scene raise_ice_blocks = scene<RaiseIceBlocks>();

} // namespace wl3::cutscenes
