#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene19Func: the item rises and is used; BG palette 2 lightens in
// four steps
class RevealCastle final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene19
void RevealCastle::load()
{
	load_pals1(BANK_Pals_b8140, ADDR_Pals_b8140);
	load_pals2(BANK_Pals_b8940, ADDR_Pals_b8940);
	load_cutscenes4_gfx(gb_);
	load_cutscene_bg_maps(gb_, 12);
}

void RevealCastle::play()
{
	// .asm_9d302: BG palette 2 from pals
	auto set_pal2 = [&](uint16_t pals) {
		constexpr uint16_t PAL2 = wTempPals1 + 2 * PAL_SIZE;
		routines_.copy(RomPtr(gb_, BANK_Pals_9fc8b, pals), PAL2, PAL_SIZE); // all three in one bank
		wram_.pal_config1_source_hi() = PAL2 >> 8;
		wram_.pal_config1_source_lo() = PAL2 & 0xff;
		wram_.pal_config1_index() = BGPI_AUTOINC | 2 * PAL_SIZE;
		wram_.pal_config1_number() = 1;
		wram_.pal_config1_register() = static_cast<uint8_t>(rBGPI);
		advance();
	};
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d2a9
		place(wSceneObj2, SCREEN_HEIGHT_PX, 0x50, 0x01);
		advance();
		break;
	case 2: // .Func_9d2bc
		rise(wSceneObj2, 0x86, 0x60);
		break;
	case 3: // .Func_9d2cc
		wait(90);
		break;
	case 4: // .Func_9d2d1
		set_state(wSceneObj2, 0x02);
		play_sfx(mem_, SFX_073);
		advance();
		break;
	case 5: // .Func_9d2e4
		wait(30);
		break;
	case 6: // .Func_9d2e9
		if (mem_.scene_obj2_frame() != 0x04)
			break;
		set_state(wSceneObj2, 0x03);
		advance();
		break;
	case 7: // .Func_9d2fa
		wait(60);
		break;
	case 8: // .Func_9d2ff
		set_pal2(ADDR_Pals_9fc8b);
		break;
	case 9: // .Func_9d326
	case 11:
	case 13:
		wait(8);
		break;
	case 10: // .Func_9d32b
		set_pal2(ADDR_Pals_9fc93);
		break;
	case 12: // .Func_9d330
		set_pal2(ADDR_Pals_9fc9b);
		break;
	case 14: // .Func_9d335
		set_pal2(ADDR_Pals_9fca3);
		break;
	case 15:
		end(60);
		break;
	default:
		unrealistic();
		return;
	}
	// Func_9f1d8
	animate_all({wSceneObj2State}, ADDR_Func_9f1d8 + 0x15, ADDR_OAM_bd615);
}

} // namespace

const Scene reveal_castle = scene<RevealCastle>();

} // namespace wl3::cutscenes
