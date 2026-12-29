#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/mix_chemicals.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene51Func: the flask comes down and pours; the mix sinks, bubbling
class MixChemicals final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene51, Func_9e655
void MixChemicals::load()
{
	load_pals1(pals::LOAD.bank, pals::LOAD.addr);
	load_pals2(pals::LOAD.bank, pals::LOAD.addr);
	load_cutscenes7_5_gfx(gb_);
	load_cutscene_bg_maps(gb_, 18);
	load_cutscene_bg_maps(gb_, 19);
	set_bg_priority_on_top_rows_vram0(gb_);
	place(object(2), 0x40, 0x58, 0x02);
	place(object(3), 0x58, 0x58, 0x01);
	draw_scene();
}

void MixChemicals::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: { // .Func_9e688: down on even frames
		if (frame() & 1)
			break;
		uint8_t y = ++object(2).y();
		if (y == 0x45) {
			play_sfx(gb_, SFX_112); // Func_9ce1f
			break;
		}
		if (y == 0x58)
			advance();
		break;
	}
	case 2: // .Func_9e69c
		set_state(object(2), 0x03);
		advance();
		break;
	case 3: // .Func_9e6a7
		if (object(2).frame() != 0x04)
			break;
		play_sfx(gb_, SFX_0A1);
		advance();
		break;
	case 4: // .Func_9e6b8
		if (!object(2).state())
			advance();
		break;
	case 5: // .Func_9e6c0
		wait(45);
		break;
	case 6: // .Func_9e6c5: down a pixel every 4 frames, bubbling
		loop_sound(object(3).script_var(), 0x10, SFX_01F); // .Func_9e6d7
		if (frame() & 0x03)
			break;
		if (++object(3).y() == 0x78)
			advance();
		break;
	case 7:
		end(60);
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_scene();
}

// Func_9f8da: object 2 and 3. State 3 (pouring) ends in 0; at its frame 7
// the BG map flips, once (object 2).
void MixChemicals::draw_scene()
{
	for (const SceneObject obj : {object(2), object(3)}) {
		uint8_t s = obj.state();
		if (!s)
			continue;
		animate(obj, frameset(frames::DRAW_SCENE, s));
		if (obj.state() != 0x03) {
			draw(obj, sprites::DRAW_SCENE);
			continue;
		}
		// .Func_9f912: when it ends, state 0 (and nothing to draw)
		if (!next_state_when_done(obj, 0x00))
			draw(obj, sprites::DRAW_SCENE);
		uint8_t &flipped = object(2).script_var();
		if (flipped || object(2).frame() != 0x07)
			continue;
		vblank_.lcdc_flags_to_flip() = LCDC_BG_MAP;
		flipped = 0x01;
	}
}

} // namespace

const Scene mix_chemicals = scene<MixChemicals>();

} // namespace wl3::cutscenes
