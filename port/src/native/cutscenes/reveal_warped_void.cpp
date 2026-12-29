#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/reveal_warped_void.hpp"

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
	load_pals1(pals::LOAD.bank, pals::LOAD.addr);
	load_pals2(pals::LOAD_2.bank, pals::LOAD_2.addr);
	load_cutscenes7_5_gfx(gb_);
	load_cutscene_bg_maps(gb_, 3);
}

void RevealWarpedVoid::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9de68
		if (frame() < 0x1e)
			break;
		place(object(2), 152, 72, 0x01);
		object(1).y() = 1;
		play_sfx(gb_, SFX_112); // Func_9ce1f
		advance();
		break;
	case 2: // .Func_9de87
		if (--object(2).y() == 0x78)
			advance();
		break;
	case 3: // .Func_9de92
		set_state(object(2), 0x02);
		advance();
		break;
	case 4: // .Func_9de9d
		if (object(2).frame() != 0x01)
			break;
		play_sfx(gb_, SFX_SWITCH);
		advance();
		break;
	case 5: // .Func_9deae
		if (object(2).frame() != 0x05)
			break;
		play_sfx(gb_, SFX_106);
		advance();
		break;
	case 6: // .Func_9debf
		if (object(2).state() == 0x03)
			advance();
		break;
	case 7: // .Func_9dec8
		wait(120);
		break;
	case 8:
		whiten();
		break;
	case 9: // .Func_9decd
		object(2).state() = 0;
		advance();
		break;
	case 10:
		end(40);
		break;
	default:
		impossible(gb_);
		return;
	}
	// Func_9f547: state 2 on to 3, which hums
	draw_shadow(object(2), SHADOW_1, 0x01, 0x00); // Func_9fb4c
	for (;;) {
		uint8_t s = object(2).state();
		if (!s)
			break;
		const SceneObject obj = animate(object(2), frameset(frames::PLAY, s));
		uint8_t now = object(2).state();
		if (now == 0x02 && next_state_when_done(obj, 0x03))
			continue;
		if (now == 0x03)
			loop_sound(object(2).script_var(), 0x10, SFX_040); // .Func_9f587
		draw(obj, sprites::PLAY);
		break;
	}
	draw_shadow(object(2), SHADOW_2, 0x01, 0x01); // Func_9fb6c
}

} // namespace

const Scene reveal_warped_void = scene<RevealWarpedVoid>();

} // namespace wl3::cutscenes
