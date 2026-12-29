#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/raise_tower.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene0aFunc: the tower's two halves rise
class RaiseTower final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	uint8_t raise_tower_step();
	void draw_scene();
};

// InitCutscene0a, Func_9d0e6
void RaiseTower::load()
{
	load_pals1(pals::LOAD.bank, pals::LOAD.addr);
	load_pals2(pals::LOAD_2.bank, pals::LOAD_2.addr);
	load_cutscenes1_gfx_vram0(gb_);
	load_cutscene_bg_maps(gb_, 3);
	object(1).y() = 3; // the shadows (draw_shadow)
	place(object(2), 130, 113, 0x01);
	place(object(3), 130, 47, 0x02);
	draw_scene();
}

void RaiseTower::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d126: every other frame
		if (!(frame() & 1))
			break;
		if (raise_tower_step() == 0x63)
			advance();
		break;
	case 2: // .Func_9d140
		wait(50);
		break;
	case 3: // .Func_9d145
		raise_tower_step();
		play_sfx(gb_, SFX_106);
		advance();
		break;
	case 4: // .Func_9d153
		wait(30);
		break;
	case 5:
		whiten();
		break;
	case 6:
		end(20);
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_scene();
}

// .Func_9d133: both up a pixel, apart a pixel; their new y
uint8_t RaiseTower::raise_tower_step()
{
	uint8_t y = static_cast<uint8_t>(object(2).y() - 1);
	object(2).y() = y;
	--object(2).x();
	object(3).y() = y;
	++object(3).x();
	return y;
}

// Func_9f146: object 2 and 3, and their shadows
void RaiseTower::draw_scene()
{
	animate_all({object(2), object(3)}, frames::DRAW_SCENE, sprites::DRAW_SCENE);
	draw_shadow(object(2), SHADOW_1, 0x03, 0x05); // Func_9fb97
	draw_shadow(object(3), SHADOW_2, 0x03, 0x06); // Func_9fba0
}

} // namespace

const Scene raise_tower = scene<RaiseTower>();

} // namespace wl3::cutscenes
