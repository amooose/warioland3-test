#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "../overworld/palettes.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene1bFunc: two halves close in, the palettes fade and change, and
// the owl comes down
class SummonSun final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene1b
void SummonSun::load()
{
	load_cutscenes4_gfx(gb_);
	decompress(BANK_OwlGfx, ADDR_OwlGfx, v1Tiles0, true);
	mem_[rVBK] = 1;
	home::load_far_tiles(gb_, BANK_LevelMainTiles28, ADDR_LevelMainTiles28);
	mem_[rVBK] = 0;
	load_cutscene_bg_maps(gb_, 3);
	decompress(BANK_Cutscene33Attrmap, ADDR_Cutscene33Attrmap, v1BGMap1, true);
	decompress(BANK_Cutscene33Tilemap, ADDR_Cutscene33Tilemap, v0BGMap1);
	load_pals1(BANK_Pals_b8040, ADDR_Pals_b8040);
	load_pals2(BANK_Pals_b8c80, ADDR_Pals_b8c80);
	set_bg_priority_on_top_rows_bg_map1(gb_);
}

void SummonSun::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d46c
		place(wSceneObj2, 50, 80, 0x01);
		place(wSceneObj3, 130, 80, 0x02);
		advance();
		break;
	case 2: { // .Func_9d48f: together, on odd frames
		if (!(frame() & 1))
			break;
		uint8_t y = ++mem_.scene_obj2_y_coord(); // .Func_9d4a4
		--mem_.scene_obj3_y_coord();
		if (y != 0x5a)
			break;
		play_sfx(mem_, SFX_CLICK);
		advance();
		break;
	}
	case 3: // .Func_9d4ae
		wait(90);
		break;
	case 4: // Func_9cd9d
		routines_.in_bank(BANK_Func_850b9, ADDR_Func_850b9, [&] { overworld::Palettes(gb_).whiten_objects_to_next_step(); });
		break;
	case 5: // .Func_9d4b3
		wait(8);
		break;
	case 6: // Func_9cdad
		routines_.in_bank(BANK_Func_850ff, ADDR_Func_850ff, [&] { overworld::Palettes(gb_).whiten_bg_to_next_step(); });
		break;
	case 7: // .Func_9d4b8
		wait(60);
		break;
	case 8: // .Func_9d4bd: the new palettes, BG and OB
		mem_.scene_obj2_state() = 0;
		mem_.scene_obj3_state() = 0;
		copy_far(BANK_Pals_b8340, ADDR_Pals_b8340, wTempPals1, 8 * PAL_SIZE);
		set_bg_pals_to_load();
		copy_far(BANK_Pals_b8340, ADDR_Pals_b8340, wTempPals2, 8 * PAL_SIZE);
		set_ob_pals_to_load();
		wram_.collection_row() = 0x08;
		advance();
		break;
	case 9: // .Func_9d4ec
		place(wSceneObj5, 32, 80, 0x02);
		advance();
		break;
	case 10: // .Func_9d4ff
		wait(20);
		break;
	case 11: { // .Func_9d504: the owl down, every 4 frames, then every 8
		uint8_t &y = mem_.scene_obj5();
		uint8_t mask = y < 0x44 ? 0x03 : 0x07;
		if (wram_.scene_frames() & mask)
			break;
		++y;
		if (y == 0x4e)
			advance();
		break;
	}
	case 12: // .Func_9d51d
		if (frame() < 0x1e)
			break;
		set_state(wSceneObj5, 0x01);
		mem_.scene_obj5() = mem_.scene_obj5(); // add [hl] with a = 0
		advance();
		break;
	case 13: // .Func_9d531
		wait(100);
		break;
	case 14:
		end(120);
		break;
	default:
		unrealistic();
		return;
	}
	animate_all({wSceneObj2State, wSceneObj3State}, ADDR_Func_9f225 + 0x1b, ADDR_OAM_bd911); // Func_9f225
	draw_scene();
}

// Func_9f244: the owl (bank $1a's animations, bank $62's sprites): flapping
// (state 2) or perched (state 1, a hoot when its frame goes back to 1)
void SummonSun::draw_scene()
{
	uint8_t state = mem_.scene_obj5_state();
	if (!state)
		return;
	uint16_t obj = animate(wSceneObj5State, frameset(ADDR_Func_9f244 + 0x1e, state), 0x1a); // Func_9f0b5
	uint8_t now = mem_.scene_obj5_state();
	if (now == 0x02) { // .Func_9f26b
		if (wram_.ow_animation_finished() == 0xff)
			play_sfx(mem_, SFX_FLAP);
	} else if (now == 0x01) { // .Func_9f27f: unk7 tracks frame 1
		uint8_t frame = mem_[static_cast<uint16_t>(obj | 2)];
		Byte seen = mem_[static_cast<uint16_t>(obj | 7)];
		if (!seen) {
			if (frame != 1)
				seen = 1;
		} else if (frame == 1) {
			seen = 0;
			play_sfx(mem_, SFX_011);
		}
	}
	draw(obj, ADDR_OAM_188e16, 0x62); // Func_9f0c1
}

} // namespace

const Scene summon_sun = scene<SummonSun>();

} // namespace wl3::cutscenes
