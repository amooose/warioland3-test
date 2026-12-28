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
	switch (mem_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e272
		place(object(2), 0x20, 0x50, 0x01);
		advance();
		break;
	case 2: // .Func_9e280: down on even frames
		if (frame() & 1)
			break;
		if (++object(2).y() != 0x50)
			break;
		play_sfx(mem_, SFX_CLICK);
		advance();
		break;
	case 3: // .Func_9e297
		if (frame() < 0x3c)
			break;
		set_state(object(2), 0x02);
		advance();
		break;
	case 4: // .Func_9e2a6
		if (frame() < 0x2d)
			break;
		place(object(3), 0x48, 0x50, 0x03);
		advance();
		break;
	case 5:
		end(120);
		break;
	default:
		impossible(gb_);
		return;
	}
	// Func_9f6f8: state 2 whirs (object 2)
	for (const SceneObject obj : {object(2), object(3)}) {
		uint8_t s = obj.state();
		if (!s)
			continue;
		animate(obj, frameset(ADDR_Func_9f6f8__framesets, s));
		if (obj.state() == 0x02)
			loop_sound(object(2).script_var(), 0x0c, SFX_07D); // .Func_9f722
		draw(obj, ADDR_OAM_bebef);
	}
}

} // namespace

const Scene place_propeller = scene<PlacePropeller>();

} // namespace wl3::cutscenes
