#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/remove_warps.hpp"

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
	home::load_far_tiles(gb_, rom::LEVEL_MAIN_TILES30.bank, rom::LEVEL_MAIN_TILES30.addr);
	load_cutscene_bg_maps(gb_, 37);
	load_cutscene_bg_maps(gb_, 38);
	place(object(2), 0x54, 0x46, 0x01); // Func_9ccf9
	for (int i = 0; i < 4; i++) {
		object(4 + i).y() = 80;
		object(4 + i).x() = static_cast<uint8_t>(56 + 16 * i);
	}
	draw_scene();
}

void RemoveWarps::play()
{
	if (object(7).state() == 0x03) // .Func_9e153
		loop_sound(object(7).script_var(), 0x1b, SFX_080);
	uint8_t step = map_.scene_step();
	if (step >= 8 && step < 20) {
		// .Func_9e108 and the like: each warp at its frame $0a goes (state 4)
		// and is waited for
		const SceneObject warp = object(4 + (step - 8) / 3);
		switch ((step - 8) % 3) {
		case 0:
			if (warp.frame() == 0x0a)
				advance();
			break;
		case 1:
			set_state(warp, 0x04);
			advance();
			break;
		case 2:
			if (!warp.state())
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
		load_pals1(pals::PLAY.bank, pals::PLAY.addr);
		load_pals2(pals::PLAY.bank, pals::PLAY.addr);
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
		uint8_t &y = object(2).y();
		y -= 2;
		++object(2).x();
		if (y == 0x50) {
			play_sfx(gb_, SFX_SWITCH);
			break;
		}
		if (y == 0x4c)
			advance();
		break;
	}
	case 5: // .Func_9e0b6
		if (frame() < 0x2d)
			break;
		place(object(3), 0x3d, 0x52, 0x02); // Func_9ccf9
		advance();
		break;
	case 6: // .Func_9e0c8
		if (frame() < 0x8c)
			break;
		collection_.row() = 0x08;
		object(3).state() = 0;
		object(2).state() = 0;
		stop_sfx();
		for (int n = 4; n <= 7; n++)
			set_state(object(n), 0x03);
		advance();
		break;
	case 7: // .Func_9e103
		wait(80);
		break;
	case 20:
		end(60);
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_scene();
}

// Func_9f638: object 2 to 7; state 4 ends in 0; state 2 hums
// (object 3 counts, whichever object)
void RemoveWarps::draw_scene()
{
	for (const SceneObject obj : {object(2), object(3), object(4), object(5), object(6),
		     object(7)}) {
		for (;;) {
			uint8_t s = obj.state();
			if (!s)
				break;
			animate(obj, frameset(frames::DRAW_SCENE, s));
			uint8_t now = obj.state();
			if (now == 0x04 && next_state_when_done(obj, 0x00))
				continue;
			if (now == 0x02)
				loop_sound(object(3).script_var(), 0x48, SFX_10E); // .Func_9f689
			draw(obj, sprites::DRAW_SCENE);
			break;
		}
	}
}

} // namespace

const Scene remove_warps = scene<RemoveWarps>();

} // namespace wl3::cutscenes
