#include "cutscene.hpp"
#include "loaders.hpp"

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
	load_pals1(BANK_Pals_b8040, ADDR_Pals_b8040);
	load_pals2(BANK_Pals_b8a00, ADDR_Pals_b8a00);
	load_cutscenes1_gfx_vram0(gb_);
	load_cutscene_bg_maps(gb_, 3);
	mem_.scene_obj1_y_coord() = 3; // the shadows (draw_shadow)
	place(wSceneObj2, 130, 113, 0x01);
	place(wSceneObj3, 130, 47, 0x02);
	draw_scene();
}

void RaiseTower::play()
{
	switch (wram_.scene_step()) {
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
		play_sfx(mem_, SFX_106);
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
		unrealistic();
		return;
	}
	draw_scene();
}

// .Func_9d133: both up a pixel, apart a pixel; their new y
uint8_t RaiseTower::raise_tower_step()
{
	uint8_t y = static_cast<uint8_t>(mem_.scene_obj2_y_coord() - 1);
	mem_.scene_obj2_y_coord() = y;
	--mem_.scene_obj2_x_coord();
	mem_.scene_obj3_y_coord() = y;
	++mem_.scene_obj3_x_coord();
	return y;
}

// Func_9f146: wSceneObj2 and 3, and their shadows
void RaiseTower::draw_scene()
{
	animate_all({wSceneObj2State, wSceneObj3State}, ADDR_Func_9f146 + 0x2a, ADDR_OAM_bd453);
	draw_shadow(wSceneObj2, wCurSceneObj, 0x03, 0x05); // Func_9fb97
	draw_shadow(wSceneObj3, wCurSceneObjDuration, 0x03, 0x06); // Func_9fba0
}

} // namespace

const Scene raise_tower = scene<RaiseTower>();

} // namespace wl3::cutscenes
