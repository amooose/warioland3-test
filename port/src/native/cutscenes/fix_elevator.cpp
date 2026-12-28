#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene07Func: the elevator's gears are fixed, and it goes up
class FixElevator final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene07, Func_9d158
void FixElevator::load()
{
	load_cutscenes1_gfx_vram0(gb_);
	decompress(BANK_Cutscene06Attrmap, ADDR_Cutscene06Attrmap, v1BGMap0, true);
	decompress(BANK_Cutscene06Tilemap, ADDR_Cutscene06Tilemap, v0BGMap0);
	load_pals1(BANK_Pals_b8000, ADDR_Pals_b8000);
	load_pals2(BANK_Pals_b89c0, ADDR_Pals_b89c0);
	place(wSceneObj2, 88, 84, 0x09);
	place(wSceneObj3, 67, 64, 0x03);
	place(wSceneObj4, 88, 84, 0x0a);
	draw_scene();
}

void FixElevator::play()
{
	uint8_t step = wram_.scene_step();
	switch (step) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d1c5
		if (frame() < 0x14)
			break;
		place(wSceneObj5, 90, 56, 0x01);
		play_sfx(mem_, SFX_CLICK);
		advance();
		break;
	case 2: // .Func_9d1e4
	case 15: // .Func_9d234
	case 20: // .Func_9d264
		wait(50);
		break;
	case 3: // .Func_9d1e9
		set_state(wSceneObj5, 0x02);
		play_sfx(mem_, SFX_CLICK);
		advance();
		break;
	case 4: // .Func_9d1fc
		wait(30);
		break;
	case 5: // .Func_9d201
		set_state(wSceneObj3, 0x04);
		advance();
		break;
	case 6: // .Func_9d20c
	case 17: // .Func_9d244
		wait(40);
		break;
	case 7: // .Func_9d211
		set_state(wSceneObj2, 0x06);
		advance();
		break;
	case 8: // .Func_9d21c: the wheel's frame back to 0, four times
	case 10:
	case 12:
	case 14:
		if (mem_.scene_obj2_frame())
			break;
		play_sfx(mem_, SFX_109);
		advance();
		break;
	case 9: // .Func_9d22c: and away from it
	case 11:
	case 13:
		if (mem_.scene_obj2_frame())
			advance();
		break;
	case 16: // .Func_9d239
		set_state(wSceneObj3, 0x05);
		advance();
		break;
	case 18: // .Func_9d249
		set_state(wSceneObj4, 0x08);
		play_sfx(mem_, SFX_035);
		advance();
		break;
	case 19: // .Func_9d25c
		if (!mem_.scene_obj4_state())
			advance();
		break;
	case 21: // .Func_9d269
		play_sfx(mem_, SFX_10B);
		advance();
		break;
	case 22: { // .Func_9d274: up to y $18
		uint8_t &y = mem_.scene_obj2_y_coord();
		--y;
		if (y < 0x18)
			advance();
		break;
	}
	case 23:
		end(60);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// Func_9f174: wSceneObj4, 2, 3 and 5; states 6 and 8 end in 7 and 0, state 5
// clicks when its animation ends
void FixElevator::draw_scene()
{
	for (uint16_t state : {wSceneObj4State, wSceneObj2State, wSceneObj3State, wSceneObj5State}) {
		for (;;) {
			uint8_t s = mem_[state];
			if (!s)
				break;
			uint16_t obj = animate(state, frameset(ADDR_Func_9f174 + 0x50, s));
			uint8_t now = mem_[state];
			if ((now == 0x06 || now == 0x08) && next_state_when_done(obj, now == 0x06 ? 0x07 : 0x00))
				continue;
			if (now == 0x05 && wram_.ow_animation_finished() == 0xff) // .Func_9f1b5
				play_sfx(mem_, SFX_10A);
			draw(obj, ADDR_OAM_bd46f);
			break;
		}
	}
}

} // namespace

const Scene fix_elevator = scene<FixElevator>();

} // namespace wl3::cutscenes
