#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene51Func: the flask comes down and pours; the mix sinks, bubbling
class MixChemicals final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene51, Func_9e655
void MixChemicals::load()
{
	load_pals1(BANK_Pals_b8400, ADDR_Pals_b8400);
	load_pals2(BANK_Pals_b8400, ADDR_Pals_b8400);
	load_cutscenes7_5_gfx(gb_);
	load_cutscene_bg_maps(gb_, 18);
	load_cutscene_bg_maps(gb_, 19);
	set_bg_priority_on_top_rows_vram0(gb_);
	place(wSceneObj2, 0x40, 0x58, 0x02);
	place(wSceneObj3, 0x58, 0x58, 0x01);
	draw_scene();
}

void MixChemicals::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: { // .Func_9e688: down on even frames
		if (frame() & 1)
			break;
		uint8_t y = ++mem_.scene_obj2_y_coord();
		if (y == 0x45) {
			play_sfx(mem_, SFX_112); // Func_9ce1f
			break;
		}
		if (y == 0x58)
			advance();
		break;
	}
	case 2: // .Func_9e69c
		set_state(wSceneObj2, 0x03);
		advance();
		break;
	case 3: // .Func_9e6a7
		if (mem_.scene_obj2_frame() != 0x04)
			break;
		play_sfx(mem_, SFX_0A1);
		advance();
		break;
	case 4: // .Func_9e6b8
		if (!mem_.scene_obj2_state())
			advance();
		break;
	case 5: // .Func_9e6c0
		wait(45);
		break;
	case 6: // .Func_9e6c5: down a pixel every 4 frames, bubbling
		loop_sound(wSceneObj3Unk7, 0x10, SFX_01F); // .Func_9e6d7
		if (frame() & 0x03)
			break;
		if (++mem_.scene_obj3_y_coord() == 0x78)
			advance();
		break;
	case 7:
		end(60);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// Func_9f8da: wSceneObj2 and 3. State 3 (pouring) ends in 0; at its frame 7
// the BG map flips, once (wSceneObj2Unk7).
void MixChemicals::draw_scene()
{
	for (uint16_t state : {wSceneObj2State, wSceneObj3State}) {
		uint8_t s = mem_[state];
		if (!s)
			continue;
		uint16_t obj = animate(state, frameset(ADDR_Func_9f8da + 0x3f, s));
		if (mem_[state] != 0x03) {
			draw(obj, ADDR_OAM_bf2ab);
			continue;
		}
		// .Func_9f912: when it ends, state 0 (and nothing to draw)
		if (!next_state_when_done(obj, 0x00))
			draw(obj, ADDR_OAM_bf2ab);
		uint8_t &flipped = mem_.scene_obj2_unk7();
		if (flipped || mem_.scene_obj2_frame() != 0x07)
			continue;
		wram_.lcdc_flags_to_flip() = LCDC_BG_MAP;
		flipped = 0x01;
	}
}

} // namespace

const Scene mix_chemicals = scene<MixChemicals>();

} // namespace wl3::cutscenes
