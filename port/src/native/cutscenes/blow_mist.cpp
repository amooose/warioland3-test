#include "cutscene.hpp"
#include "loaders.hpp"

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
	load_pals1(BANK_Pals_b8040, ADDR_Pals_b8040);
	load_pals2(BANK_Pals_b8d40, ADDR_Pals_b8d40);
	load_cutscenes4_gfx(gb_);
	load_cutscene_bg_maps(gb_, 3);
}

void BlowMist::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d840
		place(wSceneObj2, 164, 120, 0x01);
		mem_.scene_obj1_y_coord() = 3;
		advance();
		break;
	case 2: // .Func_9d858: up and left
		rise(wSceneObj2, 0x8a, 0x64, 0xff);
		break;
	case 3:
		end(60);
		break;
	default:
		unrealistic();
		return;
	}
	// Func_9f323
	draw_shadow(wSceneObj2, wCurSceneObj, 0x03, 0x05); // Func_9fb97
	animate_all({wSceneObj2State}, ADDR_Func_9f323 + 0x1b, ADDR_OAM_bdabc);
}

} // namespace

const Scene blow_mist = scene<BlowMist>();

} // namespace wl3::cutscenes
