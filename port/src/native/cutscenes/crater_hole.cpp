#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene58Func: fade in; the hammer rises and strikes twice, the debris
// flies, and the wall cracks open
class CraterHole final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene58, Func_9e855
void CraterHole::load()
{
	clear_temp_pals(gb_);
	load_cutscenes9_gfx_vram0(gb_);
	decompress(BANK_WallCrackGfx, ADDR_WallCrackGfx, v1Tiles1, true);
	load_level_main_tiles29_vram1(gb_);
	load_cutscene_bg_maps(gb_, 39);
	load_cutscene_bg_maps(gb_, 40);
	place(wSceneObj2, SCREEN_HEIGHT_PX, 0x48, 0x01);
	place(wSceneObj3, 0x48, 0x58, 0x01);
	animate_all({wSceneObj11State, wSceneObj10State, wSceneObj2State}, ADDR_Func_9f9c1 + 0x2e, ADDR_OAM_bf66d,
		{{0x02, 0x01}}); // Func_9f9c1
	draw_scene();
}

void CraterHole::play()
{
	move_debris();
	// .asm_9e8dc: the debris flies off
	auto debris = [&] {
		place(wSceneObj10, 0x48, 0x54, 0x03);
		place(wSceneObj11, 0x44, 0x58, 0x03);
		mem_.scene_obj12_y_coord() = 0x01;
		mem_.scene_obj12_x_coord() = 0x01;
		play_sfx(mem_, SFX_132);
		advance();
	};
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e89c
		clear_temp_bg_ob_pals(gb_);
		load_pals1(BANK_Pals_b87c0, ADDR_Pals_b87c0);
		load_pals2(BANK_Pals_b87c0, ADDR_Pals_b87c0);
		advance();
		break;
	case 2: // Func_9cdbd
		fade();
		break;
	case 3: // .Func_9e8b2
	case 5:
		wait(30);
		break;
	case 4: // .Func_9e8b7
		rise(wSceneObj2, 0x76, 0x50);
		break;
	case 6: // .Func_9e8c7
	case 8:
		if (frame() < 0x1a)
			break;
		set_state(wSceneObj2, 0x02);
		advance();
		break;
	case 7: // .Func_9e8d6
		if (mem_.scene_obj2_state() == 0x01)
			debris();
		break;
	case 9: // .Func_9e905
		if (mem_.scene_obj2_state() != 0x01)
			break;
		wram_.collection_row() = 0x08;
		set_state(wSceneObj3, 0x02);
		debris();
		break;
	case 10:
		end(120);
		break;
	default:
		unrealistic();
		return;
	}
	// Func_9f9c1: state 2 ends in 1
	animate_all({wSceneObj11State, wSceneObj10State, wSceneObj2State}, ADDR_Func_9f9c1 + 0x2e, ADDR_OAM_bf66d,
		{{0x02, 0x01}});
	draw_scene();
}

// Func_9f9f5: wSceneObj3 (bank $1a's animations, bank $63's sprites),
// rumbling in states 1 and 2
void CraterHole::draw_scene()
{
	uint8_t state = mem_.scene_obj3_state();
	if (!state)
		return;
	uint16_t obj = animate(wSceneObj3State, frameset(ADDR_Func_9f9f5 + 0x1d, state), 0x1a);
	uint8_t now = mem_.scene_obj3_state();
	if (now == 0x01)
		periodic_sound(wSceneObj3Unk7, 0x1b, SFX_135); // .Func_9fa1b
	else if (now == 0x02)
		periodic_sound(wSceneObj3Unk7, 0x1b, SFX_080); // .Func_9fa34
	draw(obj, ADDR_OAM_18c806, 0x63); // Func_9f0cb
}

} // namespace

const Scene open_crater_hole = scene<CraterHole>();

} // namespace wl3::cutscenes
