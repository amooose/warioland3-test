#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

constexpr uint16_t FUNC_9F1F3_FRAMESETS = ADDR_Func_9f1f3 + 0x2a; // Func_9f1f3.framesets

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
	load_pals1(BANK_Pals_b8200, ADDR_Pals_b8200);
	load_pals2(BANK_Pals_b8d80, ADDR_Pals_b8d80);
	load_cutscenes1_gfx_vram0(gb_);
	load_cutscene_bg_maps(gb_, 1);
	load_cutscene_bg_maps(gb_, 2);
}

void PurifyWater::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d87f
		place(wSceneObj2, 164, 112, 0x04);
		mem_.scene_obj1_y_coord() = 3;
		advance();
		break;
	case 2: // .Func_9d897: up and left
		rise(wSceneObj2, 0x8a, 0x64, 0xff);
		break;
	case 3: // .Func_9d8a8
		wait(20);
		break;
	case 4: // .Func_9d8ad
		wram_.collection_row() = 0x08;
		advance();
		break;
	case 5:
		end(60);
		break;
	default:
		unrealistic();
		return;
	}
	draw_with_shadows();
}

} // namespace

const Scene purify_water = scene<PurifyWater>();

} // namespace wl3::cutscenes
