#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/purify_water.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene18Func: the item rises
class PurifyWater final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene18
void PurifyWater::load()
{
	load_pals1(pals::LOAD.bank, pals::LOAD.addr);
	load_pals2(pals::LOAD_2.bank, pals::LOAD_2.addr);
	load_cutscenes1_gfx_vram0(gb_);
	load_cutscene_bg_maps(gb_, 1);
	load_cutscene_bg_maps(gb_, 2);
}

void PurifyWater::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d87f
		place(object(2), 164, 112, 0x04);
		object(1).y() = 3;
		advance();
		break;
	case 2: // .Func_9d897: up and left
		rise(object(2), 0x8a, 0x64, 0xff);
		break;
	case 3: // .Func_9d8a8
		wait(20);
		break;
	case 4: // .Func_9d8ad
		collection_.row() = 0x08;
		advance();
		break;
	case 5:
		end(60);
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_with_shadows();
}

} // namespace

const Scene purify_water = scene<PurifyWater>();

} // namespace wl3::cutscenes
