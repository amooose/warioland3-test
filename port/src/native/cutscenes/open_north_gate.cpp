#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/open_north_gate.hpp"

namespace wl3::cutscenes {

namespace {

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
	load_pals1(pals::LOAD.bank, pals::LOAD.addr);
	load_pals2(pals::LOAD_2.bank, pals::LOAD_2.addr);
	load_cutscenes3_gfx(gb_);
	load_cutscene_bg_maps(gb_, 7);
}

void OpenNorthGate::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9cf36
		place(object(2), 59, 40, 0x01);
		place(object(3), 59, 120, 0x02);
		advance();
		break;
	case 2: // .Func_9cf59: the two close in, every other frame
		if (frame() & 1)
			break;
		--object(3).x();
		++object(2).x();
		if (object(2).x() == 79)
			advance();
		break;
	case 3: // .Wait30_1
	case 5: // .Wait30_2
	case 12: // .Wait30_3
	case 16: // .Wait30_4
		wait(30);
		break;
	case 4: // .Func_9cf71
		set_state(object(2), 0x03);
		object(2).x() = 80;
		object(3).state() = 0;
		play_sfx(gb_, SFX_CLICK);
		advance();
		break;
	case 6: // .Func_9cf92
		place(object(3), 59, 80, 0x05);
		play_sfx(gb_, SFX_106);
		advance();
		break;
	case 7: // .Func_9cfad
		if (!object(3).state())
			advance();
		break;
	case 8: // .Wait60_1
	case 10: // .Wait60_2
		wait(60);
		break;
	case 9: // .Func_9cfba: down, every other frame
		if (!(frame() & 1))
			break;
		++object(2).y();
		if (object(2).y() == 0x54)
			advance();
		break;
	case 11: // .Func_9cfce
		set_state(object(2), 0x04);
		++object(2).x();
		play_sfx(gb_, SFX_CLICK);
		advance();
		break;
	case 13: // .Func_9cfea
		object(3).y() = object(2).y();
		object(3).x() = object(2).x();
		set_state(object(3), 0x06);
		advance();
		break;
	case 14: // .Func_9d001
		if (object(3).state() == 0x07)
			advance();
		break;
	case 15: // .Func_9d00a
		play_sfx(gb_, SFX_10C);
		advance();
		break;
	case 17:
		whiten();
		break;
	case 18:
		end(40);
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_scene();
}

// Func_9f0e0: object 3 and object 2; states 5 and 6 end in 0 and 7
void OpenNorthGate::draw_scene()
{
	for (const SceneObject obj : {object(3), object(2)}) {
		for (;;) {
			uint8_t s = obj.state();
			if (!s)
				break;
			animate(obj, frameset(FUNC_9F0E0_FRAMESETS, s));
			uint8_t now = obj.state();
			if (now != 5 && now != 6) {
				draw(obj, sprites::DRAW_SCENE);
				break;
			}
			if (!next_state_when_done(obj, now == 5 ? 0x00 : 0x07)) {
				draw(obj, sprites::DRAW_SCENE);
				break;
			}
		}
	}
}

} // namespace

const Scene open_north_gate = scene<OpenNorthGate>();

} // namespace wl3::cutscenes
