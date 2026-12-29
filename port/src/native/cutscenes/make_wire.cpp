#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/make_wire.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene21Func: the tool goes up, along the three spools right and back
// left (each winding up in turn), and away
class MakeWire final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene21
void MakeWire::load()
{
	load_pals1(pals::LOAD.bank, pals::LOAD.addr);
	load_pals2(pals::LOAD.bank, pals::LOAD.addr);
	load_cutscenes8_5_gfx_vram1(gb_);
	home::load_far_tiles(gb_, rom::LEVEL_MAIN_TILES22.bank, rom::LEVEL_MAIN_TILES22.addr);
	load_cutscene_bg_maps(gb_, 31);
}

void MakeWire::play()
{
	// .Func_9dd3f: up a pixel every 4 frames; .Func_9dd4a / .Func_9dd55:
	// right / left a pixel on odd frames; each returns the new coord
	auto up = [&] {
		uint8_t &y = object(2).y();
		if (!(frame() & 0x03))
			--y;
		return static_cast<uint8_t>(y);
	};
	auto across = [&](uint8_t dx) {
		uint8_t &x = object(2).x();
		if (frame() & 1)
			x += dx;
		return static_cast<uint8_t>(x);
	};
	auto advance_at = [&](uint8_t at, uint8_t want) {
		if (at == want)
			advance();
	};
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9dd60
		object(3).y() = 72;
		object(3).x() = 72;
		object(4).y() = 72;
		object(4).x() = 88;
		object(5).y() = 72;
		object(5).x() = 104;
		object(2).y() = 128;
		object(2).x() = 72;
		[[fallthrough]];
	case 21: // .Func_9dd80
		set_state(object(2), 0x01);
		advance();
		break;
	case 2: // .Func_9dd8b
		if (up() != 0x48)
			break;
		set_state(object(2), 0x02);
		advance();
		break;
	case 3: // .Func_9dd9c
	case 6:
	case 9:
	case 13:
	case 16:
	case 19:
		wait(60);
		break;
	case 4: // .Func_9dda1
		object(3).state() = 0x03;
		advance();
		break;
	case 5: // .Func_9dda9
		advance_at(across(1), 0x58);
		break;
	case 7: // .Func_9ddb3
		object(4).state() = 0x03;
		advance();
		break;
	case 8: // .Func_9ddbb
		advance_at(across(1), 0x68);
		break;
	case 10: // .Func_9ddc2
		object(5).state() = 0x03;
		advance();
		break;
	case 11: // .Func_9ddca
		if (across(1) != 0x88)
			break;
		object(2).y() = 0x38;
		advance();
		break;
	case 12: // .Func_9ddd8
		advance_at(across(0xff), 0x68);
		break;
	case 14: // .Func_9dddf
		object(5).state() = 0x04;
		advance();
		break;
	case 15: // .Func_9dde3
		advance_at(across(0xff), 0x58);
		break;
	case 17: // .Func_9ddea
		object(4).state() = 0x04;
		advance();
		break;
	case 18: // .Func_9ddee
		advance_at(across(0xff), 0x48);
		break;
	case 20: // .Func_9ddf5
		object(3).state() = 0x04;
		advance();
		break;
	case 22: // .Func_9ddf9
		advance_at(up(), 0x20);
		break;
	case 23: // .Func_9de00
		object(2).state() = 0;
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

// Func_9f49c: object 2 to 5; states 1 and 2 make object 2 click
// every 12 frames, state 2 also object 3 every 16 (whichever
// object is drawn)
void MakeWire::draw_scene()
{
	for (const SceneObject obj : {object(2), object(3), object(4), object(5)}) {
		uint8_t s = obj.state();
		if (!s)
			continue;
		animate(obj, frameset(frames::DRAW_SCENE, s));
		uint8_t now = obj.state();
		if (now == 0x01 || now == 0x02)
			periodic_sound(object(2).script_var(), 0x0c, SFX_133); // .Func_9f4d8
		if (now == 0x02)
			periodic_sound(object(3).script_var(), 0x10, SFX_132); // .Func_9f4f4
		draw(obj, sprites::DRAW_SCENE);
	}
}

} // namespace

const Scene make_wire = scene<MakeWire>();

} // namespace wl3::cutscenes
