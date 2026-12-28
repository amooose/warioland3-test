#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene3cFunc: the bottle comes down, tips, a drop falls and splashes,
// and something appears
class DemonsBlood final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene3c
void DemonsBlood::load()
{
	load_pals1(BANK_Pals_b84c0, ADDR_Pals_b84c0);
	load_pals2(BANK_Pals_b84c0, ADDR_Pals_b84c0);
	load_cutscenes8_5_gfx_vram1(gb_);
	home::load_far_tiles(gb_, BANK_LevelMainTiles31, ADDR_LevelMainTiles31);
	load_cutscene_bg_maps(gb_, 23);
	set_bg_priority_on_top_rows_vram1(gb_);
}

void DemonsBlood::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e18f
		place(wSceneObj2, 0x20, 0x42, 0x01);
		place(wSceneObj3, 0x3e, 0x50, 0x00);
		advance();
		break;
	case 2: { // .Func_9e1a8: down on odd frames
		if (!(frame() & 1))
			break;
		uint8_t y = ++mem_.scene_obj2_y_coord();
		if (y == 0x27) {
			play_sfx(mem_, SFX_112); // Func_9ce1f
			break;
		}
		if (y == 0x3a)
			advance();
		break;
	}
	case 3: // .Func_9e1bc
		if (frame() < 0x3c)
			break;
		set_state(wSceneObj2, 0x02);
		advance();
		break;
	case 4: // .Func_9e1cb
		if (mem_.scene_obj2_state() == 0x03)
			advance();
		break;
	case 5: { // .Func_9e1d4: the drop falls by .data_9e205's speeds, to y $58
		uint8_t &f = wram_.scene_frames(); // .Func_9e1f4
		if (f >= 0x2c)
			f = 0x28;
		uint8_t dy = ROM(gb_, Cutscene3cFunc)[0x94 + f];
		uint8_t &y = mem_.scene_obj3_y_coord();
		y += dy;
		if (y < 0x58)
			break;
		y = 0x58;
		set_state(wSceneObj3, 0x05);
		play_sfx(mem_, SFX_0A1);
		advance();
		break;
	}
	case 6: // .Func_9e231
		if (!mem_.scene_obj3_state())
			advance();
		break;
	case 7: // .Func_9e239
		if (frame() < 0x3c)
			break;
		place(wSceneObj4, 0x58, 0x50, 0x06);
		play_sfx(mem_, SFX_074);
		advance();
		break;
	case 8: // .Func_9e253
		if (mem_.scene_obj4_state() == 0x07)
			advance();
		break;
	case 9:
		end(40);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// Func_9f6a2: wSceneObj4, 2 and 3. State 2 ends in 3, and starts the drop
// (wSceneObj3 in state 4); states 5 and 6 end in 0 and 7.
void DemonsBlood::draw_scene()
{
	for (uint16_t state : {wSceneObj4State, wSceneObj2State, wSceneObj3State}) {
		for (;;) {
			uint8_t s = mem_[state];
			if (!s)
				break;
			uint16_t obj = animate(state, frameset(ADDR_Func_9f6a2 + 0x48, s));
			uint8_t now = mem_[state];
			bool again = false;
			if (now == 0x02) {
				again = next_state_when_done(obj, 0x03);
				if (again)
					mem_.scene_obj3_state() = 0x04;
			} else if (now == 0x05 || now == 0x06) {
				again = next_state_when_done(obj, now == 0x05 ? 0x00 : 0x07);
			}
			if (again)
				continue;
			draw(obj, ADDR_OAM_beafc);
			break;
		}
	}
}

} // namespace

const Scene collect_demons_blood = scene<DemonsBlood>();

} // namespace wl3::cutscenes
