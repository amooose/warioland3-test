#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/drill_holes.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene55Func: fade in; the drill comes in and drills the three
// blocks in turn, the debris flying
class DrillHoles final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene55, Func_9e91a: three blocks, each with its drill hole
void DrillHoles::load()
{
	clear_temp_pals(gb_);
	load_level_main_tiles29_vram0(gb_);
	load_cutscenes7_gfx_vram1(gb_);
	load_cutscene_bg_maps(gb_, 27);
	place(object(3), 0x58, 0x40, 0x01);
	place(object(4), 0x58, 0x50, 0x01);
	place(object(5), 0x58, 0x60, 0x01);
	place(object(6), 0x58, 0x40, 0x04);
	place(object(7), 0x58, 0x50, 0x04);
	place(object(8), 0x58, 0x60, 0x04);
	draw_scene();
}

void DrillHoles::play()
{
	move_debris();
	// .Func_9e9fa: the debris flies off, dx right of the first block
	auto debris = [&](uint8_t dx) {
		place(object(10), 0x4c, 0x40, 0x03);
		place(object(11), 0x4c, 0x48, 0x03);
		object(12).y() = 0x01;
		object(12).x() = 0x01;
		advance();
		if (!dx)
			return;
		object(10).x() += dx; // .asm_9ea52
		object(11).x() += dx;
	};
	// a pixel every 4 frames
	auto every_4 = [&](uint8_t &coord, uint8_t d, uint8_t to) {
		if (frame() & 0x03)
			return false;
		coord += d;
		return coord == to;
	};
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e9a3
		clear_temp_bg_ob_pals(gb_);
		load_pals1(pals::PLAY.bank, pals::PLAY.addr);
		load_pals2(pals::PLAY.bank, pals::PLAY.addr);
		advance();
		break;
	case 2: // Func_9cdbd
		fade();
		break;
	case 3: // .Func_9e9b9
		if (frame() < 0x28)
			break;
		place(object(2), 0x46, 0x90, 0x02);
		advance();
		break;
	case 4: // .Func_9e9cb: left on even frames
		if (frame() & 1)
			break;
		if (--object(2).x() == 0x44)
			advance();
		break;
	case 5: // .Func_9e9da
	case 11:
	case 17:
		wait(45);
		break;
	case 6: // .Func_9e9df: down into the block
	case 12:
	case 18:
		if (!every_4(object(2).y(), 0x01, 0x4e))
			break;
		play_sfx(gb_, SFX_SWITCH);
		advance();
		break;
	case 7: // .Func_9e9f6
		object(3).state() = 0;
		debris(0);
		break;
	case 8: // .Func_9ea1b
		if (frame() < 0x14)
			break;
		set_state(object(6), 0x05);
		advance();
		break;
	case 9: // .Func_9ea2a: back up
	case 15:
	case 21:
		if (every_4(object(2).y(), 0xff, 0x46))
			advance();
		break;
	case 10: // .Func_9ea39: on to the next block
		if (every_4(object(2).x(), 0x01, 0x54))
			advance();
		break;
	case 13: // .Func_9ea49
		object(4).state() = 0;
		debris(0x10);
		break;
	case 14: // .Func_9ea61
		if (frame() < 0x14)
			break;
		set_state(object(7), 0x05);
		advance();
		break;
	case 16: // .Func_9ea70
		if (every_4(object(2).x(), 0x01, 0x64))
			advance();
		break;
	case 19: // .Func_9ea74
		object(5).state() = 0;
		debris(0x20);
		break;
	case 20: // .Func_9ea7f
		if (frame() < 0x14)
			break;
		set_state(object(8), 0x05);
		advance();
		break;
	case 22: // .Func_9ea8e
		wait(30);
		break;
	case 23: // .Func_9ea93: off to the right
		if (++object(2).x() == 0x90)
			advance();
		break;
	case 24:
		end(40);
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_scene();
}

// Func_9fa48: the debris, the drill (state 2 whirs: object 2) and
// the blocks
void DrillHoles::draw_scene()
{
	for (const SceneObject obj : {object(10), object(11), object(2), object(3), object(4),
		     object(5), object(6), object(7), object(8)}) {
		uint8_t s = obj.state();
		if (!s)
			continue;
		animate(obj, frameset(frames::DRAW_SCENE, s));
		if (obj.state() == 0x02)
			periodic_sound(object(2).script_var(), 0x0c, SFX_PLANE1); // .Func_9faa0
		draw(obj, sprites::DRAW_SCENE);
	}
}

} // namespace

const Scene drill_holes = scene<DrillHoles>();

} // namespace wl3::cutscenes
