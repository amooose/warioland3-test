#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/blow_mist.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene0cFunc: the bellows rise
class BlowMist final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene0c
void BlowMist::load()
{
	load_pals1(pals::LOAD.bank, pals::LOAD.addr);
	load_pals2(pals::LOAD_2.bank, pals::LOAD_2.addr);
	load_cutscenes4_gfx(gb_);
	load_cutscene_bg_maps(gb_, 3);
}

void BlowMist::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d840
		place(object(2), 164, 120, 0x01);
		object(1).y() = 3;
		advance();
		break;
	case 2: // .Func_9d858: up and left
		rise(object(2), 0x8a, 0x64, 0xff);
		break;
	case 3:
		end(60);
		break;
	default:
		impossible(gb_);
		return;
	}
	// Func_9f323
	draw_shadow(object(2), SHADOW_1, 0x03, 0x05); // Func_9fb97
	animate_all({object(2)}, frames::PLAY, sprites::PLAY);
}

} // namespace

const Scene blow_mist = scene<BlowMist>();

} // namespace wl3::cutscenes
