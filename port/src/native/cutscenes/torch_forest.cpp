#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene37Func: the torch rises, burning
class TorchForest final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene37
void TorchForest::load()
{
	load_pals1(BANK_Pals_b8240, ADDR_Pals_b8240);
	load_pals2(BANK_Pals_b8f40, ADDR_Pals_b8f40);
	load_cutscenes4_gfx(gb_);
	load_cutscene_bg_maps(gb_, 12);
}

void TorchForest::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9de1b
		place(wSceneObj2, 192, 50, 0x01);
		mem_.scene_obj1_y_coord() = 3;
		advance();
		break;
	case 2: // .Func_9de33
		wait(40);
		break;
	case 3: // .Func_9de38
		rise(wSceneObj2, 0x8e, 0x68);
		break;
	case 4:
		end(100);
		break;
	default:
		unrealistic();
		return;
	}
	// Func_9f508
	draw_shadow(wSceneObj2, wCurSceneObj, 0x03, 0x05); // Func_9fb97
	uint8_t state = mem_.scene_obj2_state();
	if (!state)
		return;
	uint16_t obj = animate(wSceneObj2State, frameset(ADDR_Func_9f508 + 0x1f, state));
	if (mem_.scene_obj2_state() == 0x01)
		loop_sound(wSceneObj2Unk7, 0x0e, SFX_01E); // .Func_9f52e
	draw(obj, ADDR_OAM_be2d9);
}

} // namespace

const Scene torch_forest = scene<TorchForest>();

} // namespace wl3::cutscenes
