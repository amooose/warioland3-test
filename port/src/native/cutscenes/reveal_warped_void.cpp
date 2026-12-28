#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene38Func: the switch rises and is pressed
class RevealWarpedVoid final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene38
void RevealWarpedVoid::load()
{
	load_pals1(BANK_Pals_b8200, ADDR_Pals_b8200);
	load_pals2(BANK_Pals_b8f80, ADDR_Pals_b8f80);
	load_cutscenes7_5_gfx(gb_);
	load_cutscene_bg_maps(gb_, 3);
}

void RevealWarpedVoid::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9de68
		if (frame() < 0x1e)
			break;
		place(wSceneObj2, 152, 72, 0x01);
		mem_.scene_obj1_y_coord() = 1;
		play_sfx(mem_, SFX_112); // Func_9ce1f
		advance();
		break;
	case 2: // .Func_9de87
		if (--mem_.scene_obj2_y_coord() == 0x78)
			advance();
		break;
	case 3: // .Func_9de92
		set_state(wSceneObj2, 0x02);
		advance();
		break;
	case 4: // .Func_9de9d
		if (mem_.scene_obj2_frame() != 0x01)
			break;
		play_sfx(mem_, SFX_SWITCH);
		advance();
		break;
	case 5: // .Func_9deae
		if (mem_.scene_obj2_frame() != 0x05)
			break;
		play_sfx(mem_, SFX_106);
		advance();
		break;
	case 6: // .Func_9debf
		if (mem_.scene_obj2_state() == 0x03)
			advance();
		break;
	case 7: // .Func_9dec8
		wait(120);
		break;
	case 8:
		whiten();
		break;
	case 9: // .Func_9decd
		mem_.scene_obj2_state() = 0;
		advance();
		break;
	case 10:
		end(40);
		break;
	default:
		unrealistic();
		return;
	}
	// Func_9f547: state 2 on to 3, which hums
	draw_shadow(wSceneObj2, wCurSceneObj, 0x01, 0x00); // Func_9fb4c
	for (;;) {
		uint8_t s = mem_.scene_obj2_state();
		if (!s)
			break;
		uint16_t obj = animate(wSceneObj2State, frameset(ADDR_Func_9f547 + 0x35, s));
		uint8_t now = mem_.scene_obj2_state();
		if (now == 0x02 && next_state_when_done(obj, 0x03))
			continue;
		if (now == 0x03)
			loop_sound(wSceneObj2Unk7, 0x10, SFX_040); // .Func_9f587
		draw(obj, ADDR_OAM_be3ce);
		break;
	}
	draw_shadow(wSceneObj2, wCurSceneObjDuration, 0x01, 0x01); // Func_9fb6c
}

} // namespace

const Scene reveal_warped_void = scene<RevealWarpedVoid>();

} // namespace wl3::cutscenes
