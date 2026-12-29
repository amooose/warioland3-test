#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/cut_balloon.hpp"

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
	home::load_far_tiles(gb_, rom::LEVEL_MAIN_TILES24.bank, rom::LEVEL_MAIN_TILES24.addr);
	load_cutscene_bg_maps(gb_, 36);
	clear_temp_pals(gb_);
	place(object(2), 0x58, 0x50, 0x01);
	place(object(3), 0x70, 0x50, 0x02);
	animate_all({object(2), object(3)}, frames::LOAD, sprites::LOAD);
}

void CutBalloon::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e2ed
		clear_temp_bg_ob_pals(gb_);
		load_pals1(pals::PLAY.bank, pals::PLAY.addr);
		load_pals2(pals::PLAY.bank, pals::PLAY.addr);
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
		uint8_t y = --object(3).y();
		if (y == 0x6b) {
			play_sfx(gb_, SFX_112); // Func_9ce1f
			break;
		}
		if (y == 0x58)
			advance();
		break;
	}
	case 5: // .Func_9e31c
		if (frame() < 0x3c)
			break;
		set_state(object(3), 0x03);
		play_sfx(gb_, SFX_CLICK);
		advance();
		break;
	case 6: // .Func_9e333
		wait(20);
		break;
	case 7: // .Func_9e338: up, 3 frames out of 4
		if (!(frame() & 0x03))
			break;
		if (--object(2).y() == 0x20)
			advance();
		break;
	case 8:
		end(20);
		break;
	default:
		impossible(gb_);
		return;
	}
	// Func_9f73b
	animate_all({object(2), object(3)}, frames::LOAD, sprites::LOAD);
}

} // namespace

const Scene cut_baloon = scene<CutBalloon>();

} // namespace wl3::cutscenes
