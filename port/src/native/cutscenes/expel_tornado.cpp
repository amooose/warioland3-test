#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene04Func: the tornado is blown away
class ExpelTornado final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

void ExpelTornado::load()
{
	load_north(ADDR_Pals_b8ec0, BANK_Pals_b8ec0, load_cutscenes8_gfx_vram0);
}

void ExpelTornado::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9db1b
		if (frame() < 0x14)
			break;
		place(wSceneObj2, 128, 80, 0x02);
		advance();
		break;
	case 2: // .Func_9db32: up
		rise(wSceneObj2, 0x70, 0x4a);
		break;
	case 3: // .Func_9db46
		if (frame() < 0x32)
			break;
		place(wSceneObj3, 128, 80, 0x03);
		advance();
		break;
	case 4: { // .Func_9db5d
		uint8_t &y = mem_.scene_obj3_y_coord();
		--y;
		if (y != 0x4a)
			break;
		play_sfx(mem_, SFX_113);
		advance();
		break;
	}
	case 5: // .Func_9db71
		set_state(wSceneObj2, 0x01);
		mem_.scene_obj3_state() = 0;
		wram_.collection_row() = 0x08;
		advance();
		break;
	case 6:
		end(60);
		break;
	default:
		unrealistic();
		return;
	}
	animate_all({wSceneObj3State, wSceneObj2State}, ADDR_Func_9f3cd + 0x1b, ADDR_OAM_bddcf); // Func_9f3cd
}

} // namespace

const Scene expel_tornado = scene<ExpelTornado>();

} // namespace wl3::cutscenes
