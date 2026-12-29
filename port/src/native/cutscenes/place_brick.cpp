#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/place_brick.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene4eFunc: fade in; the brick rises into place
class PlaceBrick final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene4e
void PlaceBrick::load()
{
	clear_temp_pals(gb_);
	load_cutscenes1_gfx_vram1(gb_);
	home::load_far_tiles(gb_, rom::LEVEL_MAIN_TILES27.bank, rom::LEVEL_MAIN_TILES27.addr);
	load_cutscene_bg_maps(gb_, 30);
}

void PlaceBrick::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e562
		clear_temp_bg_ob_pals(gb_);
		load_pals1(pals::PLAY.bank, pals::PLAY.addr);
		load_pals2(pals::PLAY.bank, pals::PLAY.addr);
		advance();
		break;
	case 2: // Func_9cdbd
		fade();
		break;
	case 3: // .Func_9e578
		if (frame() < 0x14)
			break;
		place(object(2), 0x78, 0x50, 0x01);
		advance();
		break;
	case 4: // .Func_9e58a: up on even frames
		if (frame() & 1)
			break;
		if (--object(2).y() != 0x50)
			break;
		play_sfx(gb_, SFX_CLICK);
		advance();
		break;
	case 5:
		end(80);
		break;
	default:
		impossible(gb_);
		return;
	}
	// Func_9f857: one frameset
	if (object(2).state())
		draw(animate(object(2), frames::PLAY), sprites::PLAY);
}

} // namespace

const Scene place_brick = scene<PlaceBrick>();

} // namespace wl3::cutscenes
