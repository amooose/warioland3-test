#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene3dFunc: the key goes in twice, the cage opens, the Paragoom
// flies off
class ParagoomCage final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene3d
void ParagoomCage::load()
{
	load_pals1(BANK_Pals_b8700, ADDR_Pals_b8700);
	load_pals2(BANK_Pals_b9000, ADDR_Pals_b9000);
	load_cutscenes9_gfx_vram0(gb_);
	decompress(BANK_ParaGoomGfx, ADDR_ParaGoomGfx, v1Tiles0 + 0x40 * TILE_SIZE, true);
	mem_[rVBK] = 1;
	home::load_far_tiles(gb_, BANK_LevelMainTiles30, ADDR_LevelMainTiles30);
	mem_[rVBK] = 0;
	load_cutscene_bg_maps(gb_, 34);
	load_cutscene_bg_maps(gb_, 35);
}

void ParagoomCage::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e376
		place(wSceneObj2, 0x6c, 0x78, 0x01);
		advance();
		break;
	case 2: // .Func_9e384: up and left, to x $44
	case 6:
		--mem_.scene_obj2_y_coord();
		if (--mem_.scene_obj2_x_coord() == 0x44)
			advance();
		break;
	case 3: // .Func_9e391: turn
	case 7:
		if (frame() < 0x1e)
			break;
		set_state(wSceneObj2, static_cast<uint8_t>(mem_.scene_obj2_state() + 1));
		play_sfx(mem_, SFX_0C4);
		advance();
		break;
	case 4: // .Func_9e3a8
	case 8:
		if (!mem_.scene_obj2_state())
			advance();
		break;
	case 5: // .Func_9e3b0
		if (frame() < 0x0a)
			break;
		place(wSceneObj2, 0x84, 0x78, 0x03);
		advance();
		break;
	case 9: // .Func_9e3c2
		if (frame() < 0x3c)
			break;
		wram_.collection_row() = 0x08;
		place(wSceneObj4, 0x50, 0x50, 0x05);
		place(wSceneObj3, 0x40, 0x50, 0x01);
		advance();
		break;
	case 10: // .Func_9e3e4
		if (frame() < 0x5a)
			break;
		set_state(wSceneObj4, 0x06);
		advance();
		break;
	case 11: // .Func_9e3f3
		if (frame() < 0x04)
			break;
		play_sfx(mem_, SFX_07A);
		advance();
		break;
	case 12: // .Func_9e402
		if (mem_.scene_obj4_state() == 0x07)
			advance();
		break;
	case 13: // .Func_9e40b
		if (frame() < 0x08)
			break;
		set_state(wSceneObj3, 0x02);
		advance();
		break;
	case 14: // .Func_9e41a
		if (frame() < 0x14)
			break;
		play_sfx(mem_, SFX_0AC);
		advance();
		break;
	case 15: // .Func_9e429: down a pixel every 4 frames
		if (frame() & 0x03)
			break;
		if (++mem_.scene_obj3_y_coord() == 0x80)
			advance();
		break;
	case 16:
		end(20);
		break;
	default:
		unrealistic();
		return;
	}
	// Func_9f7a2: the Paragoom (bank $1a's animations, bank $60's sprites)
	uint8_t state = mem_.scene_obj3_state();
	if (state)
		draw(animate(wSceneObj3State, frameset(ADDR_Func_9f7a2 + 0x15, state), 0x1a), ADDR_OAM_180b43, 0x60);
	// Func_9f75c: states 2 and 4 end in 0, state 6 in 7
	animate_all({wSceneObj2State, wSceneObj4State}, ADDR_Func_9f75c + 0x38, ADDR_OAM_bed42,
		{{0x02, 0x00}, {0x04, 0x00}, {0x06, 0x07}});
}

} // namespace

const Scene open_paragoom_cage = scene<ParagoomCage>();

} // namespace wl3::cutscenes
