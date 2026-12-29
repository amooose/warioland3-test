#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/reveal_dark_room.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene56Func: fade in; the lamp lights, and the room brightens in two
// fades
class RevealDarkRoom final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene56, Func_9e6ef
void RevealDarkRoom::load()
{
	clear_temp_pals(gb_);
	home::load_far_tiles(gb_, rom::LEVEL_MAIN_TILES11.bank, rom::LEVEL_MAIN_TILES11.addr);
	load_cutscenes8_10_gfx_vram1(gb_);
	load_cutscene_bg_maps(gb_, 24);
	load_cutscene_bg_maps(gb_, 25);
	place(object(2), 0x56, 0x50, 0x01);
	draw_scene();
}

void RevealDarkRoom::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e71f
		clear_temp_bg_ob_pals(gb_);
		load_pals1(pals::PLAY.bank, pals::PLAY.addr);
		load_pals2(pals::PLAY.bank, pals::PLAY.addr);
		advance();
		break;
	case 2: // Func_9cdbd
		fade();
		break;
	case 3: // .Func_9e735
		if (frame() < 0x2d)
			break;
		place(object(2), 0x56, 0x50, 0x01);
		advance();
		break;
	case 4: // .Func_9e747
		if (object(2).state() == 0x02)
			advance();
		break;
	case 5: // .Func_9e750
		if (object(2).state() == 0x01)
			advance();
		break;
	case 6: // .Func_9e759
		if (frame() < 0x14)
			break;
		object(2).state() = 0;
		collection_.row() = 0x08;
		copy_far(pals::PLAY_2.bank, pals::PLAY_2.addr, screen_.bg_pals(), 8 * PAL_SIZE);
		set_bg_pals_to_load();
		advance();
		break;
	case 7: // .Func_9e779
		next_fade(pals::PLAY_3.bank, pals::PLAY_3.addr);
		break;
	case 8: // .Func_9e787: the fade, on even frames
		if (!(frame() & 1))
			fade();
		break;
	case 9: // .Func_9e78e
		next_fade(pals::PLAY_3.bank, pals::PLAY_4);
		break;
	case 10: // .Func_9e793: every 4 frames
		if (!(frame() & 0x03))
			fade();
		break;
	case 11:
		finish();
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_scene();
}

// Func_9f91f: the lamp flickers between states 1 and 2, with sounds at its
// frames 2 (and 4 or 5), once each (object 2)
void RevealDarkRoom::draw_scene()
{
	for (;;) {
		uint8_t s = object(2).state();
		if (!s)
			return;
		const SceneObject obj = animate(object(2), frameset(frames::DRAW_SCENE, s));
		uint8_t now = object(2).state();
		if (now == 0x01 || now == 0x02) {
			// .Func_9f953
			uint8_t frame = object(2).frame();
			uint8_t &heard = object(2).script_var();
			bool key = frame == 0x02 || frame == 0x04 || frame == 0x05;
			if (heard) {
				if (!key)
					heard = static_cast<uint8_t>(heard ^ 1);
			} else if (key) {
				play_sfx(gb_, frame == 0x02 ? SFX_011 : SFX_0F1);
				heard = static_cast<uint8_t>(heard ^ 1);
			}
			if (next_state_when_done(obj, now == 0x01 ? 0x02 : 0x01))
				continue;
		}
		draw(obj, sprites::DRAW_SCENE);
		return;
	}
}

} // namespace

const Scene reveal_dark_room = scene<RevealDarkRoom>();

} // namespace wl3::cutscenes
