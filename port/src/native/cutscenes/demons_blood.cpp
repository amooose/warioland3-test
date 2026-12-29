#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/demons_blood.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene3cFunc: the bottle comes down, tips, a drop falls and splashes,
// and something appears
class DemonsBlood final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene3c
void DemonsBlood::load()
{
	load_pals1(pals::LOAD.bank, pals::LOAD.addr);
	load_pals2(pals::LOAD.bank, pals::LOAD.addr);
	load_cutscenes8_5_gfx_vram1(gb_);
	home::load_far_tiles(gb_, rom::LEVEL_MAIN_TILES31.bank, rom::LEVEL_MAIN_TILES31.addr);
	load_cutscene_bg_maps(gb_, 23);
	set_bg_priority_on_top_rows_vram1(gb_);
}

void DemonsBlood::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e18f
		place(object(2), 0x20, 0x42, 0x01);
		place(object(3), 0x3e, 0x50, 0x00);
		advance();
		break;
	case 2: { // .Func_9e1a8: down on odd frames
		if (!(frame() & 1))
			break;
		uint8_t y = ++object(2).y();
		if (y == 0x27) {
			play_sfx(gb_, SFX_112); // Func_9ce1f
			break;
		}
		if (y == 0x3a)
			advance();
		break;
	}
	case 3: // .Func_9e1bc
		if (frame() < 0x3c)
			break;
		set_state(object(2), 0x02);
		advance();
		break;
	case 4: // .Func_9e1cb
		if (object(2).state() == 0x03)
			advance();
		break;
	case 5: { // .Func_9e1d4: the drop falls by .data_9e205's speeds, to y $58
		uint8_t &f = map_.scene_frames(); // .Func_9e1f4
		if (f >= 0x2c)
			f = 0x28;
		uint8_t dy = rom::CUTSCENE3C_FUNC.at(gb_)[0x94 + f];
		uint8_t &y = object(3).y();
		y += dy;
		if (y < 0x58)
			break;
		y = 0x58;
		set_state(object(3), 0x05);
		play_sfx(gb_, SFX_0A1);
		advance();
		break;
	}
	case 6: // .Func_9e231
		if (!object(3).state())
			advance();
		break;
	case 7: // .Func_9e239
		if (frame() < 0x3c)
			break;
		place(object(4), 0x58, 0x50, 0x06);
		play_sfx(gb_, SFX_074);
		advance();
		break;
	case 8: // .Func_9e253
		if (object(4).state() == 0x07)
			advance();
		break;
	case 9:
		end(40);
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_scene();
}

// Func_9f6a2: object 4, 2 and 3. State 2 ends in 3, and starts the drop
// (object 3 in state 4); states 5 and 6 end in 0 and 7.
void DemonsBlood::draw_scene()
{
	for (const SceneObject obj : {object(4), object(2), object(3)}) {
		for (;;) {
			uint8_t s = obj.state();
			if (!s)
				break;
			animate(obj, frameset(frames::DRAW_SCENE, s));
			uint8_t now = obj.state();
			bool again = false;
			if (now == 0x02) {
				again = next_state_when_done(obj, 0x03);
				if (again)
					object(3).state() = 0x04;
			} else if (now == 0x05 || now == 0x06) {
				again = next_state_when_done(obj, now == 0x05 ? 0x00 : 0x07);
			}
			if (again)
				continue;
			draw(obj, sprites::DRAW_SCENE);
			break;
		}
	}
}

} // namespace

const Scene collect_demons_blood = scene<DemonsBlood>();

} // namespace wl3::cutscenes
