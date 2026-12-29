#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "../overworld/palettes.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/summon_sun.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene1bFunc: two halves close in, the palettes fade and change, and
// the owl comes down
class SummonSun final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene1b
void SummonSun::load()
{
	load_cutscenes4_gfx(gb_);
	decompress(rom::OWL_GFX.bank, rom::OWL_GFX.addr, v1Tiles0, true);
	display_.use_vram(1);
	home::load_far_tiles(gb_, rom::LEVEL_MAIN_TILES28.bank, rom::LEVEL_MAIN_TILES28.addr);
	display_.use_vram(0);
	load_cutscene_bg_maps(gb_, 3);
	decompress(rom::CUTSCENE33_ATTRMAP.bank, rom::CUTSCENE33_ATTRMAP.addr, v1BGMap1, true);
	decompress(rom::CUTSCENE33_TILEMAP.bank, rom::CUTSCENE33_TILEMAP.addr, v0BGMap1);
	load_pals1(pals::LOAD.bank, pals::LOAD.addr);
	load_pals2(pals::LOAD_2.bank, pals::LOAD_2.addr);
	set_bg_priority_on_top_rows_bg_map1(gb_);
}

void SummonSun::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d46c
		place(object(2), 50, 80, 0x01);
		place(object(3), 130, 80, 0x02);
		advance();
		break;
	case 2: { // .Func_9d48f: together, on odd frames
		if (!(frame() & 1))
			break;
		uint8_t y = ++object(2).y(); // .Func_9d4a4
		--object(3).y();
		if (y != 0x5a)
			break;
		play_sfx(gb_, SFX_CLICK);
		advance();
		break;
	}
	case 3: // .Func_9d4ae
		wait(90);
		break;
	case 4: // Func_9cd9d
		overworld::Palettes(gb_).whiten_objects_to_next_step();
		break;
	case 5: // .Func_9d4b3
		wait(8);
		break;
	case 6: // Func_9cdad
		overworld::Palettes(gb_).whiten_bg_to_next_step();
		break;
	case 7: // .Func_9d4b8
		wait(60);
		break;
	case 8: // .Func_9d4bd: the new palettes, BG and OB
		object(2).state() = 0;
		object(3).state() = 0;
		copy_far(pals::PLAY.bank, pals::PLAY.addr, screen_.bg_pals(), 8 * PAL_SIZE);
		set_bg_pals_to_load();
		copy_far(pals::PLAY.bank, pals::PLAY.addr, screen_.ob_pals(), 8 * PAL_SIZE);
		set_ob_pals_to_load();
		collection_.row() = 0x08;
		advance();
		break;
	case 9: // .Func_9d4ec
		place(object(5), 32, 80, 0x02);
		advance();
		break;
	case 10: // .Func_9d4ff
		wait(20);
		break;
	case 11: { // .Func_9d504: the owl down, every 4 frames, then every 8
		uint8_t &y = object(5).y();
		uint8_t mask = y < 0x44 ? 0x03 : 0x07;
		if (map_.scene_frames() & mask)
			break;
		++y;
		if (y == 0x4e)
			advance();
		break;
	}
	case 12: // .Func_9d51d
		if (frame() < 0x1e)
			break;
		set_state(object(5), 0x01);
		object(5).y() = object(5).y(); // add [hl] with a = 0
		advance();
		break;
	case 13: // .Func_9d531
		wait(100);
		break;
	case 14:
		end(120);
		break;
	default:
		impossible(gb_);
		return;
	}
	animate_all({object(2), object(3)}, frames::PLAY, sprites::PLAY); // Func_9f225
	draw_scene();
}

// Func_9f244: the owl (bank $1a's animations, bank $62's sprites): flapping
// (state 2) or perched (state 1, a hoot when its frame goes back to 1)
void SummonSun::draw_scene()
{
	uint8_t state = object(5).state();
	if (!state)
		return;
	const SceneObject obj = animate(object(5), frameset(frames::DRAW_SCENE, state), 0x1a); // Func_9f0b5
	uint8_t now = object(5).state();
	if (now == 0x02) { // .Func_9f26b
		if (map_.animation_finished() == 0xff)
			play_sfx(gb_, SFX_FLAP);
	} else if (now == 0x01) { // .Func_9f27f: script_var tracks frame 1
		uint8_t frame = obj.frame();
		uint8_t &seen = obj.script_var();
		if (!seen) {
			if (frame != 1)
				seen = 1;
		} else if (frame == 1) {
			seen = 0;
			play_sfx(gb_, SFX_011);
		}
	}
	draw(obj, sprites::DRAW_SCENE, 0x62); // Func_9f0c1
}

} // namespace

const Scene summon_sun = scene<SummonSun>();

} // namespace wl3::cutscenes
