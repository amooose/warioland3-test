#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene24Func: something runs past, and the tree's mouth opens and
// sinks
class OpenTreeMouth final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene24, Func_9db85
void OpenTreeMouth::load()
{
	load_pals1(BANK_Pals_b82c0, ADDR_Pals_b82c0);
	load_pals2(BANK_Pals_b82c0, ADDR_Pals_b82c0);
	load_cutscenes8_gfx_vram0(gb_);
	load_cutscene_bg_maps(gb_, 28);
	mem_[rVBK] = 1;
	home::load_far_tiles(gb_, BANK_SpecialTiles0, ADDR_SpecialTiles0);
	mem_[rVBK] = 0;
	place(wSceneObj2, 104, 80, 0x01);
	draw_scene();
}

void OpenTreeMouth::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9dbb2
		if (frame() < 0x28)
			break;
		place(wSceneObj3, 70, 16, 0x02);
		advance();
		break;
	case 2: { // .Func_9dbc9: right, off the screen
		uint8_t x = ++mem_.scene_obj3_x_coord();
		if (x == 0x30) {
			play_sfx(mem_, SFX_128);
			break;
		}
		if (x != SCREEN_WIDTH_PX)
			break;
		mem_.scene_obj3_state() = 0;
		advance();
		break;
	}
	case 3: // .Func_9dbe5
		if (frame() < 0x46)
			break;
		++mem_.scene_obj2_y_coord();
		set_state(wSceneObj2, 0x03);
		advance();
		break;
	case 4: // .Func_9dbf8
		wait(40);
		break;
	case 5: { // .Func_9dbfd: down by .data_9dc1f's speeds (by frame, capped at $40)
		uint8_t &f = wram_.scene_frames(); // .Func_9dc0e
		if (f >= 0x44)
			f = 0x40;
		uint8_t dy = ROM(gb_, Cutscene24Func)[0x87 + f];
		uint8_t &y = mem_.scene_obj2_y_coord();
		y += dy;
		if (y >= 0x88)
			advance();
		break;
	}
	case 6: // .Func_9dc63
		mem_.scene_obj2_state() = 0;
		advance();
		break;
	case 7:
		end(40);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// Func_9f3ee: wSceneObj2 and 3; a sound when state 3's animation ends
void OpenTreeMouth::draw_scene()
{
	for (uint16_t state : {wSceneObj2State, wSceneObj3State}) {
		uint8_t s = mem_[state];
		if (!s)
			continue;
		uint16_t obj = animate(state, frameset(ADDR_Func_9f3ee + 0x20, s));
		if (mem_[state] == 0x03 && wram_.ow_animation_finished() == 0xff) // .Func_9f414
			play_sfx(mem_, SFX_131);
		draw(obj, ADDR_OAM_bde69);
	}
}

} // namespace

const Scene open_tree_mouth = scene<OpenTreeMouth>();

} // namespace wl3::cutscenes
