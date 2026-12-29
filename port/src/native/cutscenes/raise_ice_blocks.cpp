#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/raise_ice_blocks.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene30Func: fade in; something is struck three times, then rises,
// letting go of three bubbles that float up
class RaiseIceBlocks final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene30, Func_9ded4
void RaiseIceBlocks::load()
{
	home::load_far_tiles(gb_, rom::LEVEL_MAIN_TILES7.bank, rom::LEVEL_MAIN_TILES7.addr);
	load_cutscenes8_5_gfx_vram1(gb_);
	load_cutscene_bg_maps(gb_, 26);
	clear_temp_pals(gb_);
	place(object(2), 88, 98, 0x03);
	place(object(3), 88, 70, 0x01);
	object(4).y() = 72;
	object(4).x() = 82;
	object(5).y() = 68;
	object(5).x() = 70;
	object(6).y() = 60;
	object(6).x() = 52;
	draw_scene();
}

void RaiseIceBlocks::play()
{
	// .Func_9dfb6, .Func_9dfa6, .Func_9dfae: the bubbles up on even frames,
	// gone at y $20
	for (const SceneObject obj : {object(4), object(5), object(6)}) {
		if (!obj.state() || (map_.scene_frames() & 1))
			continue;
		if (--obj.y() == 0x20)
			obj.state() = 0;
	}
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9df3c
		clear_temp_bg_ob_pals(gb_);
		load_pals1(pals::PLAY.bank, pals::PLAY.addr);
		load_pals2(pals::PLAY.bank, pals::PLAY.addr);
		advance();
		break;
	case 2: // Func_9cdbd
		fade();
		break;
	case 3: // .Func_9df52
		wait(10);
		break;
	case 4: // .Func_9df57
	case 6:
	case 8:
		set_state(object(2), 0x02);
		advance();
		break;
	case 5: // .Func_9df62
	case 7:
	case 9:
		if (object(2).state() == 0x03)
			advance();
		break;
	case 10: // .Func_9df6b
		wait(30);
		break;
	case 11: { // .Func_9df70: up a pixel every 8 frames, letting the bubbles go
		if (map_.scene_frames() & 0x07)
			break;
		uint8_t y = --object(3).y();
		const int bubble = y == 0x48 ? 4 : y == 0x44 ? 5 : y == 0x3c ? 6 : 0;
		if (bubble) {
			object(bubble).y() = 0x04;
			play_sfx(gb_, SFX_00F);
			break;
		}
		if (y == 0x20)
			advance();
		break;
	}
	case 12:
		end(20);
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_scene();
}

// Func_9f5a0: object 4, 6, 2, 3 and 5; state 2 (on to 3) thuds at
// object 2's frame 3, once each time (object 2 remembers)
void RaiseIceBlocks::draw_scene()
{
	for (const SceneObject obj : {object(4), object(6), object(2), object(3), object(5)}) {
		for (;;) {
			uint8_t s = obj.state();
			if (!s)
				break;
			animate(obj, frameset(frames::DRAW_SCENE, s));
			if (obj.state() == 0x02) {
				// .Func_9f5e5
				uint8_t frame = object(2).frame();
				uint8_t &hit = object(2).script_var();
				if (!hit) {
					if (frame == 0x03) {
						play_sfx(gb_, SFX_0BA);
						hit = 1;
					}
				} else if (frame != 0x03) {
					hit = 0;
				}
				if (next_state_when_done(obj, 0x03))
					continue;
			}
			draw(obj, sprites::DRAW_SCENE);
			break;
		}
	}
}

} // namespace

const Scene raise_ice_blocks = scene<RaiseIceBlocks>();

} // namespace wl3::cutscenes
