#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/reveal_castle.hpp"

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
	load_pals1(pals::LOAD.bank, pals::LOAD.addr);
	load_pals2(pals::LOAD_2.bank, pals::LOAD_2.addr);
	load_cutscenes4_gfx(gb_);
	load_cutscene_bg_maps(gb_, 12);
}

void RevealCastle::play()
{
	// .asm_9d302: BG palette 2 from pals
	auto set_pal2 = [&](uint16_t pals) {
		routines_.copy(RomPtr(gb_, pals::PLAY.bank, pals), screen_.bg_pals(2), PAL_SIZE); // all three in one bank
		map_pals_.bg().set(BGPI_AUTOINC | 2 * PAL_SIZE, 1, screen_.bg_pals(2));
		map_pals_.bg().which() = PalConfig::BACKGROUND;
		advance();
	};
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d2a9
		place(object(2), SCREEN_HEIGHT_PX, 0x50, 0x01);
		advance();
		break;
	case 2: // .Func_9d2bc
		rise(object(2), 0x86, 0x60);
		break;
	case 3: // .Func_9d2cc
		wait(90);
		break;
	case 4: // .Func_9d2d1
		set_state(object(2), 0x02);
		play_sfx(gb_, SFX_073);
		advance();
		break;
	case 5: // .Func_9d2e4
		wait(30);
		break;
	case 6: // .Func_9d2e9
		if (object(2).frame() != 0x04)
			break;
		set_state(object(2), 0x03);
		advance();
		break;
	case 7: // .Func_9d2fa
		wait(60);
		break;
	case 8: // .Func_9d2ff
		set_pal2(pals::PLAY.addr);
		break;
	case 9: // .Func_9d326
	case 11:
	case 13:
		wait(8);
		break;
	case 10: // .Func_9d32b
		set_pal2(pals::PLAY_2);
		break;
	case 12: // .Func_9d330
		set_pal2(pals::PLAY_3);
		break;
	case 14: // .Func_9d335
		set_pal2(pals::PLAY_4);
		break;
	case 15:
		end(60);
		break;
	default:
		impossible(gb_);
		return;
	}
	// Func_9f1d8
	animate_all({object(2)}, frames::PLAY, sprites::PLAY);
}

} // namespace

const Scene reveal_castle = scene<RevealCastle>();

} // namespace wl3::cutscenes
