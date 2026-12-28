#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene43Func: the propeller drops in and spins
class PlacePropeller final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene43
void PlacePropeller::load()
{
	load_pals1(BANK_Pals_b8440, ADDR_Pals_b8440);
	load_pals2(BANK_Pals_b8440, ADDR_Pals_b8440);
	home::load_far_tiles(gb_, BANK_LevelMainTiles36, ADDR_LevelMainTiles36);
	load_cutscene_bg_maps(gb_, 20);
}

void PlacePropeller::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e272
		place(wSceneObj2, 0x20, 0x50, 0x01);
		advance();
		break;
	case 2: // .Func_9e280: down on even frames
		if (frame() & 1)
			break;
		if (++mem_.scene_obj2_y_coord() != 0x50)
			break;
		play_sfx(mem_, SFX_CLICK);
		advance();
		break;
	case 3: // .Func_9e297
		if (frame() < 0x3c)
			break;
		set_state(wSceneObj2, 0x02);
		advance();
		break;
	case 4: // .Func_9e2a6
		if (frame() < 0x2d)
			break;
		place(wSceneObj3, 0x48, 0x50, 0x03);
		advance();
		break;
	case 5:
		end(120);
		break;
	default:
		unrealistic();
		return;
	}
	// Func_9f6f8: state 2 whirs (wSceneObj2Unk7)
	for (uint16_t state : {wSceneObj2State, wSceneObj3State}) {
		uint8_t s = mem_[state];
		if (!s)
			continue;
		uint16_t obj = animate(state, frameset(ADDR_Func_9f6f8 + 0x1f, s));
		if (mem_[state] == 0x02)
			loop_sound(wSceneObj2Unk7, 0x0c, SFX_07D); // .Func_9f722
		draw(obj, ADDR_OAM_bebef);
	}
}

} // namespace

const Scene place_propeller = scene<PlacePropeller>();

} // namespace wl3::cutscenes
