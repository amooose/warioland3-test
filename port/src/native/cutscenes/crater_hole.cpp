#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/crater_hole.hpp"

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
	decompress(rom::WALL_CRACK_GFX.bank, rom::WALL_CRACK_GFX.addr, v1Tiles1, true);
	load_level_main_tiles29_vram1(gb_);
	load_cutscene_bg_maps(gb_, 39);
	load_cutscene_bg_maps(gb_, 40);
	place(object(2), SCREEN_HEIGHT_PX, 0x48, 0x01);
	place(object(3), 0x48, 0x58, 0x01);
	animate_all({object(11), object(10), object(2)}, frames::LOAD, sprites::LOAD,
		{{0x02, 0x01}}); // Func_9f9c1
	draw_scene();
}

void CraterHole::play()
{
	move_debris();
	// .asm_9e8dc: the debris flies off
	auto debris = [&] {
		place(object(10), 0x48, 0x54, 0x03);
		place(object(11), 0x44, 0x58, 0x03);
		object(12).y() = 0x01;
		object(12).x() = 0x01;
		play_sfx(gb_, SFX_132);
		advance();
	};
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e89c
		clear_temp_bg_ob_pals(gb_);
		load_pals1(pals::PLAY.bank, pals::PLAY.addr);
		load_pals2(pals::PLAY.bank, pals::PLAY.addr);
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
		rise(object(2), 0x76, 0x50);
		break;
	case 6: // .Func_9e8c7
	case 8:
		if (frame() < 0x1a)
			break;
		set_state(object(2), 0x02);
		advance();
		break;
	case 7: // .Func_9e8d6
		if (object(2).state() == 0x01)
			debris();
		break;
	case 9: // .Func_9e905
		if (object(2).state() != 0x01)
			break;
		collection_.row() = 0x08;
		set_state(object(3), 0x02);
		debris();
		break;
	case 10:
		end(120);
		break;
	default:
		impossible(gb_);
		return;
	}
	// Func_9f9c1: state 2 ends in 1
	animate_all({object(11), object(10), object(2)}, frames::LOAD, sprites::LOAD,
		{{0x02, 0x01}});
	draw_scene();
}

// Func_9f9f5: object 3 (bank $1a's animations, bank $63's sprites),
// rumbling in states 1 and 2
void CraterHole::draw_scene()
{
	uint8_t state = object(3).state();
	if (!state)
		return;
	const SceneObject obj = animate(object(3), frameset(frames::DRAW_SCENE, state), 0x1a);
	uint8_t now = object(3).state();
	if (now == 0x01)
		periodic_sound(object(3).script_var(), 0x1b, SFX_135); // .Func_9fa1b
	else if (now == 0x02)
		periodic_sound(object(3).script_var(), 0x1b, SFX_080); // .Func_9fa34
	draw(obj, sprites::DRAW_SCENE, 0x63); // Func_9f0cb
}

} // namespace

const Scene open_crater_hole = scene<CraterHole>();

} // namespace wl3::cutscenes
