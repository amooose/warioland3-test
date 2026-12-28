#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene54Func: fade in; the scissors rise and cut; the balloon floats off
class CutBalloon final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene54, Func_9e2b8
void CutBalloon::load()
{
	load_cutscenes9_gfx_vram1(gb_);
	home::load_far_tiles(gb_, BANK_LevelMainTiles24, ADDR_LevelMainTiles24);
	load_cutscene_bg_maps(gb_, 36);
	clear_temp_pals(gb_);
	place(wSceneObj2, 0x58, 0x50, 0x01);
	place(wSceneObj3, 0x70, 0x50, 0x02);
	animate_all({wSceneObj2State, wSceneObj3State}, ADDR_Func_9f73b + 0x1b, ADDR_OAM_becdc);
}

void CutBalloon::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e2ed
		clear_temp_bg_ob_pals(gb_);
		load_pals1(BANK_Pals_b8740, ADDR_Pals_b8740);
		load_pals2(BANK_Pals_b8740, ADDR_Pals_b8740);
		advance();
		break;
	case 2: // Func_9cdbd
		fade();
		break;
	case 3: // .Func_9e303
		wait(40);
		break;
	case 4: { // .Func_9e308: up on even frames
		if (frame() & 1)
			break;
		uint8_t y = --mem_.scene_obj3_y_coord();
		if (y == 0x6b) {
			play_sfx(mem_, SFX_112); // Func_9ce1f
			break;
		}
		if (y == 0x58)
			advance();
		break;
	}
	case 5: // .Func_9e31c
		if (frame() < 0x3c)
			break;
		set_state(wSceneObj3, 0x03);
		play_sfx(mem_, SFX_CLICK);
		advance();
		break;
	case 6: // .Func_9e333
		wait(20);
		break;
	case 7: // .Func_9e338: up, 3 frames out of 4
		if (!(frame() & 0x03))
			break;
		if (--mem_.scene_obj2_y_coord() == 0x20)
			advance();
		break;
	case 8:
		end(20);
		break;
	default:
		unrealistic();
		return;
	}
	// Func_9f73b
	animate_all({wSceneObj2State, wSceneObj3State}, ADDR_Func_9f73b + 0x1b, ADDR_OAM_becdc);
}

} // namespace

const Scene cut_baloon = scene<CutBalloon>();

} // namespace wl3::cutscenes
