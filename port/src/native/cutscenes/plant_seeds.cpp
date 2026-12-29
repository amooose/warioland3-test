#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/plant_seeds.hpp"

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
	load_pals1(pals::LOAD.bank, pals::LOAD.addr);
	load_pals2(pals::LOAD_2.bank, pals::LOAD_2.addr);
	load_cutscenes2_gfx(gb_);
	load_cutscene_bg_maps(gb_, 3);
}

void PlantSeeds::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d6b6
		place(object(2), 176, 74, 0x01);
		object(1).y() = 1;
		advance();
		break;
	case 2: // .Func_9d6ce
		rise(object(2), 0x88, 0x62);
		break;
	case 3:
		end(60);
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_scene();
}

// Func_9fbfa
void PlantSeeds::draw_scene()
{
	draw_shadow(object(2), SHADOW_1, 0x01, 0x00); // Func_9fb4c
	if (object(2).state()) // .Func_9fc09
		draw(animate(object(2), frames::DRAW_SCENE), sprites::DRAW_SCENE);
	draw_shadow(object(2), SHADOW_2, 0x01, 0x01); // Func_9fb6c
}

} // namespace

const Scene plant_seeds = scene<PlantSeeds>();

} // namespace wl3::cutscenes
