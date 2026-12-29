#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/extinguish_fire.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene4cFunc: fade in; the extinguisher rises and sprays; the fire
// dies down
class ExtinguishFire final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene4c, Func_9e4ae
void ExtinguishFire::load()
{
	clear_temp_pals(gb_);
	load_cutscenes8_gfx_vram0(gb_);
	decompress(rom::FIRE_GFX.bank, rom::FIRE_GFX.addr, v1Tiles1, true);
	load_level_main_tiles29_vram1(gb_);
	load_cutscene_bg_maps(gb_, 32);
	place(object(2), 0x80, 0x40, 0x01);
	place(object(3), 0x50, 0x5c, 0x01);
	object(3).attributes() |= 1 << 1;
	draw_scene();
}

void ExtinguishFire::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e4f0
		clear_temp_bg_ob_pals(gb_);
		load_pals1(pals::PLAY.bank, pals::PLAY.addr);
		load_pals2(pals::PLAY.bank, pals::PLAY.addr);
		advance();
		break;
	case 2: // Func_9cdbd
		fade();
		break;
	case 3: // .Func_9e506
		wait(40);
		break;
	case 4: // .Func_9e50b
		rise(object(2), 0x7e, 0x58);
		break;
	case 5: // .Func_9e51b
		if (frame() < 0x3c)
			break;
		set_state(object(2), 0x02);
		advance();
		break;
	case 6: // .Func_9e52a: cp $03, but advances anyway
		advance();
		break;
	case 7: // .Func_9e532
		if (frame() < 0x64)
			break;
		set_state(object(3), 0x02);
		advance();
		break;
	case 8: // .Func_9e541
		if (frame() < 0x3c)
			break;
		object(3).state() = 0;
		advance();
		break;
	case 9:
		end(60);
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_scene();
}

void ExtinguishFire::draw_scene()
{
	// Func_9f7dc: the extinguisher; state 2 ends in 3, which hisses
	for (;;) {
		uint8_t s = object(2).state();
		if (!s)
			break;
		const SceneObject obj = animate(object(2), frameset(frames::DRAW_SCENE, s));
		uint8_t now = object(2).state();
		if (now == 0x02 && next_state_when_done(obj, 0x03))
			continue;
		if (now == 0x03)
			periodic_sound(object(2).script_var(), 0x1a, SFX_076); // .Func_9f80d
		draw(obj, sprites::DRAW_SCENE);
		break;
	}
	// Func_9f821: the fire (bank $1a's animations, bank $62's sprites),
	// crackling in state 1
	uint8_t state = object(3).state();
	if (!state)
		return;
	const SceneObject obj = animate(object(3), frameset(frames::DRAW_SCENE_2, state), 0x1a);
	if (object(3).state() == 0x01)
		periodic_sound(object(3).script_var(), 0x0e, SFX_01E); // .Func_9f843
	draw(obj, sprites::DRAW_SCENE_2, 0x62);
}

} // namespace

const Scene extinguish_fire = scene<ExtinguishFire>();

} // namespace wl3::cutscenes
