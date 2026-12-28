#include "cutscene.hpp"
#include "loaders.hpp"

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
	decompress(BANK_FireGfx, ADDR_FireGfx, v1Tiles1, true);
	load_level_main_tiles29_vram1(gb_);
	load_cutscene_bg_maps(gb_, 32);
	place(wSceneObj2, 0x80, 0x40, 0x01);
	place(wSceneObj3, 0x50, 0x5c, 0x01);
	mem_.scene_obj3_attributes() |= 1 << 1;
	draw_scene();
}

void ExtinguishFire::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e4f0
		clear_temp_bg_ob_pals(gb_);
		load_pals1(BANK_Pals_b86c0, ADDR_Pals_b86c0);
		load_pals2(BANK_Pals_b86c0, ADDR_Pals_b86c0);
		advance();
		break;
	case 2: // Func_9cdbd
		fade();
		break;
	case 3: // .Func_9e506
		wait(40);
		break;
	case 4: // .Func_9e50b
		rise(wSceneObj2, 0x7e, 0x58);
		break;
	case 5: // .Func_9e51b
		if (frame() < 0x3c)
			break;
		set_state(wSceneObj2, 0x02);
		advance();
		break;
	case 6: // .Func_9e52a: cp $03, but advances anyway
		advance();
		break;
	case 7: // .Func_9e532
		if (frame() < 0x64)
			break;
		set_state(wSceneObj3, 0x02);
		advance();
		break;
	case 8: // .Func_9e541
		if (frame() < 0x3c)
			break;
		mem_.scene_obj3_state() = 0;
		advance();
		break;
	case 9:
		end(60);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

void ExtinguishFire::draw_scene()
{
	// Func_9f7dc: the extinguisher; state 2 ends in 3, which hisses
	for (;;) {
		uint8_t s = mem_.scene_obj2_state();
		if (!s)
			break;
		uint16_t obj = animate(wSceneObj2State, frameset(ADDR_Func_9f7dc + 0x26, s));
		uint8_t now = mem_.scene_obj2_state();
		if (now == 0x02 && next_state_when_done(obj, 0x03))
			continue;
		if (now == 0x03)
			periodic_sound(wSceneObj2Unk7, 0x1a, SFX_076); // .Func_9f80d
		draw(obj, ADDR_OAM_befd5);
		break;
	}
	// Func_9f821: the fire (bank $1a's animations, bank $62's sprites),
	// crackling in state 1
	uint8_t state = mem_.scene_obj3_state();
	if (!state)
		return;
	uint16_t obj = animate(wSceneObj3State, frameset(ADDR_Func_9f821 + 0x19, state), 0x1a);
	if (mem_.scene_obj3_state() == 0x01)
		periodic_sound(wSceneObj3Unk7, 0x0e, SFX_01E); // .Func_9f843
	draw(obj, ADDR_OAM_18aba0, 0x62);
}

} // namespace

const Scene extinguish_fire = scene<ExtinguishFire>();

} // namespace wl3::cutscenes
