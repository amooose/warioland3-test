#include "cutscene.hpp"
#include "loaders.hpp"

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
	load_pals1(BANK_Pals_b8040, ADDR_Pals_b8040);
	load_pals2(BANK_Pals_b8e00, ADDR_Pals_b8e00);
	wram_.lcdc_flags_to_flip() = LCDC_BG_MAP;
	load_cutscenes4_gfx(gb_);
	load_cutscene_bg_maps(gb_, 5);
}

void FootStone::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d9a1
		place(wSceneObj2, 176, 72, 0x01);
		mem_.scene_obj3_y_coord() = mem_.scene_obj2_y_coord();
		mem_.scene_obj3_x_coord() = mem_.scene_obj2_x_coord();
		mem_.scene_obj1_y_coord() = 1;
		advance();
		break;
	case 2: { // .Func_9d9c5: up, with the shadow
		uint8_t &y = mem_.scene_obj2_y_coord();
		--y;
		mem_.scene_obj3_y_coord() = y;
		if (y == 0x86) {
			play_sfx(mem_, SFX_112); // Func_9ce1f
			break;
		}
		if (y == 0x60)
			advance();
		break;
	}
	case 3: { // .Func_9d9d8: on up, to y $40
		uint8_t &y = mem_.scene_obj2_y_coord();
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
		if (++mem_.scene_obj3_y_coord() == SCREEN_HEIGHT_PX)
			advance();
		break;
	case 5: // .Func_9d9f4
		wait(30);
		break;
	case 6: { // .Func_9d9f9: the stone falls, 3 pixels a frame
		uint8_t &y = mem_.scene_obj2_y_coord();
		y += 3;
		if (y < 0xb0)
			break;
		play_sfx(mem_, SFX_061);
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
		unrealistic();
		return;
	}
	// Func_9f367
	draw_shadow(wSceneObj3, wCurSceneObj, 0x01, 0x00); // Func_9fb4c
	animate_all({wSceneObj2State}, ADDR_Func_9f367 + 0x24, ADDR_OAM_bdc9c);
	draw_shadow(wSceneObj3, wCurSceneObjDuration, 0x01, 0x01); // Func_9fb6c
}

} // namespace

const Scene foot_stone = scene<FootStone>();

} // namespace wl3::cutscenes
