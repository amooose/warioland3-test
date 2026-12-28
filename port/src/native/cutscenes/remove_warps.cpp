#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene3aFunc: fade in; the switch is pressed, and the four warps
// vanish one by one
class RemoveWarps final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene3a, Func_9e018
void RemoveWarps::load()
{
	clear_temp_pals(gb_);
	load_cutscenes9_gfx_vram1(gb_);
	home::load_far_tiles(gb_, BANK_LevelMainTiles30, ADDR_LevelMainTiles30);
	load_cutscene_bg_maps(gb_, 37);
	load_cutscene_bg_maps(gb_, 38);
	place(wSceneObj2, 0x54, 0x46, 0x01); // Func_9ccf9
	static constexpr uint16_t WARPS[4] = {wSceneObj4, wSceneObj5, wSceneObj6, wSceneObj7};
	for (int i = 0; i < 4; i++) {
		mem_[WARPS[i]] = 80;
		mem_[static_cast<uint16_t>(WARPS[i] + 1)] = static_cast<uint8_t>(56 + 16 * i);
	}
	draw_scene();
}

void RemoveWarps::play()
{
	if (mem_.scene_obj7_state() == 0x03) // .Func_9e153
		loop_sound(wSceneObj7Unk7, 0x1b, SFX_080);
	static constexpr uint16_t WARPS[4] = {wSceneObj4, wSceneObj5, wSceneObj6, wSceneObj7};
	uint8_t step = wram_.scene_step();
	if (step >= 8 && step < 20) {
		// .Func_9e108 and the like: each warp at its frame $0a goes (state 4)
		// and is waited for
		uint16_t warp = WARPS[(step - 8) / 3];
		switch ((step - 8) % 3) {
		case 0:
			if (mem_.scene_object(warp).frame() == 0x0a)
				advance();
			break;
		case 1:
			set_state(warp, 0x04);
			advance();
			break;
		case 2:
			if (!mem_.scene_object(warp).state())
				advance();
			break;
		}
		draw_scene();
		return;
	}
	switch (step) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e07d
		clear_temp_bg_ob_pals(gb_);
		load_pals1(BANK_Pals_b8780, ADDR_Pals_b8780);
		load_pals2(BANK_Pals_b8780, ADDR_Pals_b8780);
		advance();
		break;
	case 2: // Func_9cdbd
		fade();
		break;
	case 3: // .Func_9e093
		wait(45);
		break;
	case 4: { // .Func_9e098: the switch down and right, on even frames
		if (frame() & 1)
			break;
		uint8_t &y = mem_.scene_obj2_y_coord();
		y -= 2;
		++mem_.scene_obj2_x_coord();
		if (y == 0x50) {
			play_sfx(mem_, SFX_SWITCH);
			break;
		}
		if (y == 0x4c)
			advance();
		break;
	}
	case 5: // .Func_9e0b6
		if (frame() < 0x2d)
			break;
		place(wSceneObj3, 0x3d, 0x52, 0x02); // Func_9ccf9
		advance();
		break;
	case 6: // .Func_9e0c8
		if (frame() < 0x8c)
			break;
		wram_.collection_row() = 0x08;
		mem_.scene_obj3_state() = 0;
		mem_.scene_obj2_state() = 0;
		stop_sfx();
		for (uint16_t warp : WARPS)
			set_state(warp, 0x03);
		advance();
		break;
	case 7: // .Func_9e103
		wait(80);
		break;
	case 20:
		end(60);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// Func_9f638: wSceneObj2 to 7; state 4 ends in 0; state 2 hums
// (wSceneObj3Unk7 counts, whichever object)
void RemoveWarps::draw_scene()
{
	for (uint16_t state : {wSceneObj2State, wSceneObj3State, wSceneObj4State, wSceneObj5State, wSceneObj6State,
		     wSceneObj7State}) {
		for (;;) {
			uint8_t s = mem_[state];
			if (!s)
				break;
			uint16_t obj = animate(state, frameset(ADDR_Func_9f638 + 0x44, s));
			uint8_t now = mem_[state];
			if (now == 0x04 && next_state_when_done(obj, 0x00))
				continue;
			if (now == 0x02)
				loop_sound(wSceneObj3Unk7, 0x48, SFX_10E); // .Func_9f689
			draw(obj, ADDR_OAM_bea06);
			break;
		}
	}
}

} // namespace

const Scene remove_warps = scene<RemoveWarps>();

} // namespace wl3::cutscenes
