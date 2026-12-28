#include "cutscene.hpp"
#include "loaders.hpp"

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
	place(wSceneObj3, 0x58, 0x40, 0x01);
	place(wSceneObj4, 0x58, 0x50, 0x01);
	place(wSceneObj5, 0x58, 0x60, 0x01);
	place(wSceneObj6, 0x58, 0x40, 0x04);
	place(wSceneObj7, 0x58, 0x50, 0x04);
	place(wSceneObj8, 0x58, 0x60, 0x04);
	draw_scene();
}

void DrillHoles::play()
{
	move_debris();
	// .Func_9e9fa: the debris flies off, dx right of the first block
	auto debris = [&](uint8_t dx) {
		place(wSceneObj10, 0x4c, 0x40, 0x03);
		place(wSceneObj11, 0x4c, 0x48, 0x03);
		mem_.scene_obj12_y_coord() = 0x01;
		mem_.scene_obj12_x_coord() = 0x01;
		advance();
		if (!dx)
			return;
		mem_.scene_obj10_x_coord() += dx; // .asm_9ea52
		mem_.scene_obj11_x_coord() += dx;
	};
	// a pixel every 4 frames
	auto every_4 = [&](uint16_t coord, uint8_t d, uint8_t to) {
		if (frame() & 0x03)
			return false;
		Byte c = mem_[coord];
		c += d;
		if (c != to)
			return false;
		return true;
	};
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e9a3
		clear_temp_bg_ob_pals(gb_);
		load_pals1(BANK_Pals_b8680, ADDR_Pals_b8680);
		load_pals2(BANK_Pals_b8680, ADDR_Pals_b8680);
		advance();
		break;
	case 2: // Func_9cdbd
		fade();
		break;
	case 3: // .Func_9e9b9
		if (frame() < 0x28)
			break;
		place(wSceneObj2, 0x46, 0x90, 0x02);
		advance();
		break;
	case 4: // .Func_9e9cb: left on even frames
		if (frame() & 1)
			break;
		if (--mem_.scene_obj2_x_coord() == 0x44)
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
		if (!every_4(wSceneObj2YCoord, 0x01, 0x4e))
			break;
		play_sfx(mem_, SFX_SWITCH);
		advance();
		break;
	case 7: // .Func_9e9f6
		mem_.scene_obj3_state() = 0;
		debris(0);
		break;
	case 8: // .Func_9ea1b
		if (frame() < 0x14)
			break;
		set_state(wSceneObj6, 0x05);
		advance();
		break;
	case 9: // .Func_9ea2a: back up
	case 15:
	case 21:
		if (every_4(wSceneObj2YCoord, 0xff, 0x46))
			advance();
		break;
	case 10: // .Func_9ea39: on to the next block
		if (every_4(wSceneObj2XCoord, 0x01, 0x54))
			advance();
		break;
	case 13: // .Func_9ea49
		mem_.scene_obj4_state() = 0;
		debris(0x10);
		break;
	case 14: // .Func_9ea61
		if (frame() < 0x14)
			break;
		set_state(wSceneObj7, 0x05);
		advance();
		break;
	case 16: // .Func_9ea70
		if (every_4(wSceneObj2XCoord, 0x01, 0x64))
			advance();
		break;
	case 19: // .Func_9ea74
		mem_.scene_obj5_state() = 0;
		debris(0x20);
		break;
	case 20: // .Func_9ea7f
		if (frame() < 0x14)
			break;
		set_state(wSceneObj8, 0x05);
		advance();
		break;
	case 22: // .Func_9ea8e
		wait(30);
		break;
	case 23: // .Func_9ea93: off to the right
		if (++mem_.scene_obj2_x_coord() == 0x90)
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

// Func_9fa48: the debris, the drill (state 2 whirs: wSceneObj2Unk7) and
// the blocks
void DrillHoles::draw_scene()
{
	for (uint16_t state : {wSceneObj10State, wSceneObj11State, wSceneObj2State, wSceneObj3State, wSceneObj4State,
		     wSceneObj5State, wSceneObj6State, wSceneObj7State, wSceneObj8State}) {
		uint8_t s = mem_[state];
		if (!s)
			continue;
		uint16_t obj = animate(state, frameset(ADDR_Func_9fa48 + 0x49, s));
		if (mem_[state] == 0x02)
			periodic_sound(wSceneObj2Unk7, 0x0c, SFX_PLANE1); // .Func_9faa0
		draw(obj, ADDR_OAM_bf6f0);
	}
}

} // namespace

const Scene drill_holes = scene<DrillHoles>();

} // namespace wl3::cutscenes
