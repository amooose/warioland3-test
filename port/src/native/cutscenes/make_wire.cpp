#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"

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
	load_pals1(BANK_Pals_b8300, ADDR_Pals_b8300);
	load_pals2(BANK_Pals_b8300, ADDR_Pals_b8300);
	load_cutscenes8_5_gfx_vram1(gb_);
	home::load_far_tiles(gb_, BANK_LevelMainTiles22, ADDR_LevelMainTiles22);
	load_cutscene_bg_maps(gb_, 31);
}

void MakeWire::play()
{
	// .Func_9dd3f: up a pixel every 4 frames; .Func_9dd4a / .Func_9dd55:
	// right / left a pixel on odd frames; each returns the new coord
	auto up = [&] {
		uint8_t &y = mem_.scene_obj2_y_coord();
		if (!(frame() & 0x03))
			--y;
		return static_cast<uint8_t>(y);
	};
	auto across = [&](uint8_t dx) {
		uint8_t &x = mem_.scene_obj2_x_coord();
		if (frame() & 1)
			x += dx;
		return static_cast<uint8_t>(x);
	};
	auto advance_at = [&](uint8_t at, uint8_t want) {
		if (at == want)
			advance();
	};
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9dd60
		mem_.scene_obj3_y_coord() = 72;
		mem_.scene_obj3_x_coord() = 72;
		mem_.scene_obj4_y_coord() = 72;
		mem_.scene_obj4_x_coord() = 88;
		mem_.scene_obj5_y_coord() = 72;
		mem_.scene_obj5_x_coord() = 104;
		mem_.scene_obj2_y_coord() = 128;
		mem_.scene_obj2_x_coord() = 72;
		[[fallthrough]];
	case 21: // .Func_9dd80
		set_state(wSceneObj2, 0x01);
		advance();
		break;
	case 2: // .Func_9dd8b
		if (up() != 0x48)
			break;
		set_state(wSceneObj2, 0x02);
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
		mem_.scene_obj3_state() = 0x03;
		advance();
		break;
	case 5: // .Func_9dda9
		advance_at(across(1), 0x58);
		break;
	case 7: // .Func_9ddb3
		mem_.scene_obj4_state() = 0x03;
		advance();
		break;
	case 8: // .Func_9ddbb
		advance_at(across(1), 0x68);
		break;
	case 10: // .Func_9ddc2
		mem_.scene_obj5_state() = 0x03;
		advance();
		break;
	case 11: // .Func_9ddca
		if (across(1) != 0x88)
			break;
		mem_.scene_obj2_y_coord() = 0x38;
		advance();
		break;
	case 12: // .Func_9ddd8
		advance_at(across(0xff), 0x68);
		break;
	case 14: // .Func_9dddf
		mem_.scene_obj5_state() = 0x04;
		advance();
		break;
	case 15: // .Func_9dde3
		advance_at(across(0xff), 0x58);
		break;
	case 17: // .Func_9ddea
		mem_.scene_obj4_state() = 0x04;
		advance();
		break;
	case 18: // .Func_9ddee
		advance_at(across(0xff), 0x48);
		break;
	case 20: // .Func_9ddf5
		mem_.scene_obj3_state() = 0x04;
		advance();
		break;
	case 22: // .Func_9ddf9
		advance_at(up(), 0x20);
		break;
	case 23: // .Func_9de00
		mem_.scene_obj2_state() = 0;
		advance();
		break;
	case 24:
		end(40);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// Func_9f49c: wSceneObj2 to 5; states 1 and 2 make wSceneObj2Unk7 click
// every 12 frames, state 2 also wSceneObj3Unk7 every 16 (whichever
// object is drawn)
void MakeWire::draw_scene()
{
	for (uint16_t state : {wSceneObj2State, wSceneObj3State, wSceneObj4State, wSceneObj5State}) {
		uint8_t s = mem_[state];
		if (!s)
			continue;
		uint16_t obj = animate(state, frameset(ADDR_Func_9f49c + 0x2f, s));
		uint8_t now = mem_[state];
		if (now == 0x01 || now == 0x02)
			periodic_sound(wSceneObj2Unk7, 0x0c, SFX_133); // .Func_9f4d8
		if (now == 0x02)
			periodic_sound(wSceneObj3Unk7, 0x10, SFX_132); // .Func_9f4f4
		draw(obj, ADDR_OAM_be206);
	}
}

} // namespace

const Scene make_wire = scene<MakeWire>();

} // namespace wl3::cutscenes
