#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

constexpr uint16_t FUNC_9F0E0_FRAMESETS = ADDR_Func_9f0e0 + 0x30; // Func_9f0e0.framesets

// Cutscene03Func: the north gate opens
class OpenNorthGate final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

void OpenNorthGate::load()
{
	load_pals1(BANK_Pals_b8240, ADDR_Pals_b8240);
	load_pals2(BANK_Pals_b88c0, ADDR_Pals_b88c0);
	load_cutscenes3_gfx(gb_);
	load_cutscene_bg_maps(gb_, 7);
}

void OpenNorthGate::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9cf36
		place(wSceneObj2, 59, 40, 0x01);
		place(wSceneObj3, 59, 120, 0x02);
		advance();
		break;
	case 2: // .Func_9cf59: the two close in, every other frame
		if (frame() & 1)
			break;
		--mem_.scene_obj3_x_coord();
		++mem_.scene_obj2_x_coord();
		if (mem_.scene_obj2_x_coord() == 79)
			advance();
		break;
	case 3: // .Wait30_1
	case 5: // .Wait30_2
	case 12: // .Wait30_3
	case 16: // .Wait30_4
		wait(30);
		break;
	case 4: // .Func_9cf71
		set_state(wSceneObj2, 0x03);
		mem_.scene_obj2_x_coord() = 80;
		mem_.scene_obj3_state() = 0;
		play_sfx(mem_, SFX_CLICK);
		advance();
		break;
	case 6: // .Func_9cf92
		place(wSceneObj3, 59, 80, 0x05);
		play_sfx(mem_, SFX_106);
		advance();
		break;
	case 7: // .Func_9cfad
		if (!mem_.scene_obj3_state())
			advance();
		break;
	case 8: // .Wait60_1
	case 10: // .Wait60_2
		wait(60);
		break;
	case 9: // .Func_9cfba: down, every other frame
		if (!(frame() & 1))
			break;
		++mem_.scene_obj2_y_coord();
		if (mem_.scene_obj2_y_coord() == 0x54)
			advance();
		break;
	case 11: // .Func_9cfce
		set_state(wSceneObj2, 0x04);
		++mem_.scene_obj2_x_coord();
		play_sfx(mem_, SFX_CLICK);
		advance();
		break;
	case 13: // .Func_9cfea
		mem_.scene_obj3_y_coord() = mem_.scene_obj2_y_coord();
		mem_.scene_obj3_x_coord() = mem_.scene_obj2_x_coord();
		set_state(wSceneObj3, 0x06);
		advance();
		break;
	case 14: // .Func_9d001
		if (mem_.scene_obj3_state() == 0x07)
			advance();
		break;
	case 15: // .Func_9d00a
		play_sfx(mem_, SFX_10C);
		advance();
		break;
	case 17:
		whiten();
		break;
	case 18:
		end(40);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// Func_9f0e0: wSceneObj3 and wSceneObj2; states 5 and 6 end in 0 and 7
void OpenNorthGate::draw_scene()
{
	for (uint16_t state : {wSceneObj3State, wSceneObj2State}) {
		uint16_t obj = 0;
		for (;;) {
			uint8_t s = mem_[state];
			if (!s)
				break;
			obj = animate(state, frameset(FUNC_9F0E0_FRAMESETS, s));
			uint8_t now = mem_[state];
			if (now != 5 && now != 6) {
				draw(obj, ADDR_OAM_bd1fd);
				break;
			}
			if (!next_state_when_done(obj, now == 5 ? 0x00 : 0x07)) {
				draw(obj, ADDR_OAM_bd1fd);
				break;
			}
		}
	}
}

} // namespace

const Scene open_north_gate = scene<OpenNorthGate>();

} // namespace wl3::cutscenes
