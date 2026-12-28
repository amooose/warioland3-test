#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene09Func: the seeds' pot rises
class PlantSeeds final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene09
void PlantSeeds::load()
{
	load_pals1(BANK_Pals_b8200, ADDR_Pals_b8200);
	load_pals2(BANK_Pals_b8a80, ADDR_Pals_b8a80);
	load_cutscenes2_gfx(gb_);
	load_cutscene_bg_maps(gb_, 3);
}

void PlantSeeds::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d6b6
		place(wSceneObj2, 176, 74, 0x01);
		mem_.scene_obj1_y_coord() = 1;
		advance();
		break;
	case 2: // .Func_9d6ce
		rise(wSceneObj2, 0x88, 0x62);
		break;
	case 3:
		end(60);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// Func_9fbfa
void PlantSeeds::draw_scene()
{
	draw_shadow(wSceneObj2, wCurSceneObj, 0x01, 0x00); // Func_9fb4c
	if (mem_.scene_obj2_state()) // .Func_9fc09
		draw(animate(wSceneObj2State, ADDR_Frameset_bd1b4), ADDR_OAM_bcfb3);
	draw_shadow(wSceneObj2, wCurSceneObjDuration, 0x01, 0x01); // Func_9fb6c
}

} // namespace

const Scene plant_seeds = scene<PlantSeeds>();

} // namespace wl3::cutscenes
