#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene4eFunc: fade in; the brick rises into place
class PlaceBrick final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene4e
void PlaceBrick::load()
{
	clear_temp_pals(gb_);
	load_cutscenes1_gfx_vram1(gb_);
	home::load_far_tiles(gb_, BANK_LevelMainTiles27, ADDR_LevelMainTiles27);
	load_cutscene_bg_maps(gb_, 30);
}

void PlaceBrick::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e562
		clear_temp_bg_ob_pals(gb_);
		load_pals1(BANK_Pals_b8640, ADDR_Pals_b8640);
		load_pals2(BANK_Pals_b8640, ADDR_Pals_b8640);
		advance();
		break;
	case 2: // Func_9cdbd
		fade();
		break;
	case 3: // .Func_9e578
		if (frame() < 0x14)
			break;
		place(wSceneObj2, 0x78, 0x50, 0x01);
		advance();
		break;
	case 4: // .Func_9e58a: up on even frames
		if (frame() & 1)
			break;
		if (--mem_.scene_obj2_y_coord() != 0x50)
			break;
		play_sfx(mem_, SFX_CLICK);
		advance();
		break;
	case 5:
		end(80);
		break;
	default:
		unrealistic();
		return;
	}
	// Func_9f857: one frameset
	if (mem_.scene_obj2_state())
		draw(animate(wSceneObj2State, ADDR_Frameset_bf154), ADDR_OAM_bf131);
}

} // namespace

const Scene place_brick = scene<PlaceBrick>();

} // namespace wl3::cutscenes
