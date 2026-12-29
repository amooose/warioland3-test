#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/freeze_sea.hpp"

namespace wl3::cutscenes {

namespace {

constexpr uint8_t LIGHTNING_STEPS = 0x09; // the script's second list, less 1

class FreezeSea final : public Cutscene {
public:
	explicit FreezeSea(GB *gb, uint16_t pals1, uint16_t pals2) : Cutscene(gb), pals1_(pals1), pals2_(pals2) {}

	void load() override;
	void play() override;

private:
	uint16_t pals1_;
	uint16_t pals2_;
	state::Progress progress_{gb_};
};

// InitCutscene0e, InitCutscene11
void FreezeSea::load()
{
	static_assert(pals::LOAD.bank == pals::LOAD_2.bank && pals::LOAD_3 == pals::LOAD_4);
	load_pals1(pals::LOAD.bank, pals1_);
	load_pals2(pals::LOAD_3, pals2_);
	load_cutscenes1_gfx_vram0(gb_);
	load_cutscene_bg_maps(gb_, 3);
	load_cutscene_bg_maps(gb_, 21);
}

void FreezeSea::play()
{
	// .asm_9d3aa: the sky's palettes, from pals
	auto change_sky = [&](uint16_t pals) {
		home::copy_far_bytes(gb_, pals::LOAD_2.bank, pals, screen_.bg_pals(), 8 * PAL_SIZE);
		object(1).y() = 0;
		object(2).state() = 0;
		collection_.row() = 0x08;
		set_bg_pals_to_load();
		advance();
	};
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d36a: the lightning has its own steps
		if (progress_.event_with_cutscene() == EVENT_SUMMON_LIGHTNING)
			map_.scene_step() = LIGHTNING_STEPS;
		advance();
		break;
	case 2: // .Func_9d37a
	case 10:
		place(object(2), 172, 88, 0x01);
		object(1).y() = 1;
		advance();
		break;
	case 3: // .Func_9d392
	case 11:
		rise(object(2), 0x92, 0x6c);
		break;
	case 4: // .Func_9d3a2
	case 12:
		wait(60);
		break;
	case 5: // .Func_9d3a7
		change_sky(pals::LOAD_2.addr);
		break;
	case 6: // .Func_9d3dc
	case 14:
	case 15: // .Func_9d40e
		wait(30);
		break;
	case 7: // .Func_9d3e1
		place(object(2), 176, 50, 0x02);
		object(1).y() = 3;
		advance();
		break;
	case 8: { // .Func_9d3f9: up 2 pixels a frame
		uint8_t &y = object(2).y();
		y -= 2;
		if (y == 0x74) {
			play_sfx(gb_, SFX_113); // .asm_9d438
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
		change_sky(pals::LOAD.addr);
		break;
	case 16: // .Func_9d413
		place(object(2), 164, 240, 0x03);
		advance();
		break;
	case 17: { // .Func_9d426: up and right 2 pixels a frame
		uint8_t &y = object(2).y();
		y -= 2;
		object(2).x() += 2;
		if (y == 0x70) {
			play_sfx(gb_, SFX_113);
			break;
		}
		if (y == 0x64)
			advance();
		break;
	}
	default:
		impossible(gb_);
		return;
	}
	draw_with_shadows();
}

} // namespace

const Scene freeze_sea = scene<FreezeSea, ADDR_Pals_b8200, ADDR_Pals_b8980>();
const Scene summon_lightning = scene<FreezeSea, ADDR_Pals_b8040, ADDR_Pals_b8c40>();

} // namespace wl3::cutscenes
