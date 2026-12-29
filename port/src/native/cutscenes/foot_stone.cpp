#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/foot_stone.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene13Func: the stone rises and falls, its shadow down, and the screen
// shakes
class FootStone final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene13
void FootStone::load()
{
	load_pals1(pals::LOAD.bank, pals::LOAD.addr);
	load_pals2(pals::LOAD_2.bank, pals::LOAD_2.addr);
	vblank_.lcdc_flags_to_flip() = LCDC_BG_MAP;
	load_cutscenes4_gfx(gb_);
	load_cutscene_bg_maps(gb_, 5);
}

void FootStone::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d9a1
		place(object(2), 176, 72, 0x01);
		object(3).y() = object(2).y();
		object(3).x() = object(2).x();
		object(1).y() = 1;
		advance();
		break;
	case 2: { // .Func_9d9c5: up, with the shadow
		uint8_t &y = object(2).y();
		--y;
		object(3).y() = y;
		if (y == 0x86) {
			play_sfx(gb_, SFX_112); // Func_9ce1f
			break;
		}
		if (y == 0x60)
			advance();
		break;
	}
	case 3: { // .Func_9d9d8: on up, to y $40
		uint8_t &y = object(2).y();
		--y;
		if (y >= 0x40)
			break;
		y = 0x40;
		advance();
		break;
	}
	case 4: // .Func_9d9e5: the shadow down on odd frames, off the screen
		if (!(frame() & 1))
			break;
		if (++object(3).y() == SCREEN_HEIGHT_PX)
			advance();
		break;
	case 5: // .Func_9d9f4
		wait(30);
		break;
	case 6: { // .Func_9d9f9: the stone falls, 3 pixels a frame
		uint8_t &y = object(2).y();
		y += 3;
		if (y < 0xb0)
			break;
		play_sfx(gb_, SFX_061);
		advance();
		break;
	}
	case 7:
		shake_screen();
		break;
	case 8:
		end(40);
		break;
	default:
		impossible(gb_);
		return;
	}
	// Func_9f367
	draw_shadow(object(3), SHADOW_1, 0x01, 0x00); // Func_9fb4c
	animate_all({object(2)}, frames::PLAY, sprites::PLAY);
	draw_shadow(object(3), SHADOW_2, 0x01, 0x01); // Func_9fb6c
}

} // namespace

const Scene foot_stone = scene<FootStone>();

} // namespace wl3::cutscenes
