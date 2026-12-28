#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

constexpr uint16_t FUNC_9F1F3_FRAMESETS = ADDR_Func_9f1f3 + 0x2a; // Func_9f1f3.framesets
constexpr uint8_t LIGHTNING_STEPS = 0x09; // the script's second list, less 1

class FreezeSea final : public Cutscene {
public:
	explicit FreezeSea(GB *gb, uint16_t pals1, uint16_t pals2) : Cutscene(gb), pals1_(pals1), pals2_(pals2) {}

	void load() override;
	void play() override;

private:
	uint16_t pals1_;
	uint16_t pals2_;
};

// InitCutscene0e, InitCutscene11
void FreezeSea::load()
{
	static_assert(BANK_Pals_b8200 == BANK_Pals_b8040 && BANK_Pals_b8980 == BANK_Pals_b8c40);
	load_pals1(BANK_Pals_b8200, pals1_);
	load_pals2(BANK_Pals_b8980, pals2_);
	load_cutscenes1_gfx_vram0(gb_);
	load_cutscene_bg_maps(gb_, 3);
	load_cutscene_bg_maps(gb_, 21);
}

void FreezeSea::play()
{
	// .asm_9d3aa: the sky's palettes, from pals
	auto change_sky = [&](uint16_t pals) {
		home::copy_far_bytes(gb_, BANK_Pals_b8040, pals, wTempPals1, 8 * PAL_SIZE);
		mem_.scene_obj1_y_coord() = 0;
		mem_.scene_obj2_state() = 0;
		wram_.collection_row() = 0x08;
		set_bg_pals_to_load();
		advance();
	};
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d36a: the lightning has its own steps
		if (wram_.event_with_cutscene() == EVENT_SUMMON_LIGHTNING)
			wram_.scene_step() = LIGHTNING_STEPS;
		advance();
		break;
	case 2: // .Func_9d37a
	case 10:
		place(wSceneObj2, 172, 88, 0x01);
		mem_.scene_obj1_y_coord() = 1;
		advance();
		break;
	case 3: // .Func_9d392
	case 11:
		rise(wSceneObj2, 0x92, 0x6c);
		break;
	case 4: // .Func_9d3a2
	case 12:
		wait(60);
		break;
	case 5: // .Func_9d3a7
		change_sky(ADDR_Pals_b8040);
		break;
	case 6: // .Func_9d3dc
	case 14:
	case 15: // .Func_9d40e
		wait(30);
		break;
	case 7: // .Func_9d3e1
		place(wSceneObj2, 176, 50, 0x02);
		mem_.scene_obj1_y_coord() = 3;
		advance();
		break;
	case 8: { // .Func_9d3f9: up 2 pixels a frame
		uint8_t &y = mem_.scene_obj2_y_coord();
		y -= 2;
		if (y == 0x74) {
			play_sfx(mem_, SFX_113); // .asm_9d438
			break;
		}
		if (y == 0x68)
			advance();
		break;
	}
	case 9:
	case 18:
		end(60);
		break;
	case 13: // .Func_9d409
		change_sky(ADDR_Pals_b8200);
		break;
	case 16: // .Func_9d413
		place(wSceneObj2, 164, 240, 0x03);
		advance();
		break;
	case 17: { // .Func_9d426: up and right 2 pixels a frame
		uint8_t &y = mem_.scene_obj2_y_coord();
		y -= 2;
		mem_.scene_obj2_x_coord() += 2;
		if (y == 0x70) {
			play_sfx(mem_, SFX_113);
			break;
		}
		if (y == 0x64)
			advance();
		break;
	}
	default:
		unrealistic();
		return;
	}
	draw_with_shadows();
}

} // namespace

const Scene freeze_sea = scene<FreezeSea, ADDR_Pals_b8200, ADDR_Pals_b8980>();
const Scene summon_lightning = scene<FreezeSea, ADDR_Pals_b8040, ADDR_Pals_b8c40>();

} // namespace wl3::cutscenes
