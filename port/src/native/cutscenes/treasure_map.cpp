#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/treasure_map.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene22Func: fade in from black, and the map is opened
class TreasureMap final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene22
void TreasureMap::load()
{
	load_cutscenes3_gfx(gb_);
	decompress(rom::CUTSCENE10_ATTRMAP.bank, rom::CUTSCENE10_ATTRMAP.addr, v1BGMap0, true);
	decompress(rom::CUTSCENE10_TILEMAP.bank, rom::CUTSCENE10_TILEMAP.addr, v0BGMap0);
	clear_temp_pals(gb_);
}

void TreasureMap::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d5f1: the palettes to fade to, from black
		copy_far(pals::PLAY.bank, pals::PLAY.addr, screen_.bg_pals(), 8 * PAL_SIZE);
		copy_far(pals::PLAY_2.bank, pals::PLAY_2.addr, screen_.ob_pals(), 8 * PAL_SIZE);
		clear_temp_bg_ob_pals(gb_);
		advance();
		break;
	case 2: // Func_9cdbd
		fade();
		break;
	case 3: // .Func_9d611
		wait(45);
		break;
	case 4: // .Func_9d616
		place(object(2), 76, 83, 0x01);
		play_sfx(gb_, SFX_103);
		advance();
		break;
	case 5: // .Func_9d631
		if (object(2).frame() != 0x05)
			break;
		play_sfx(gb_, SFX_107);
		advance();
		break;
	case 6: // .Func_9d642
		if (object(2).state() == 0x02)
			advance();
		break;
	case 7:
		end(20);
		break;
	default:
		impossible(gb_);
		return;
	}
	// Func_9f2cd
	animate_all({object(2)}, frames::PLAY, sprites::PLAY, {{0x01, 0x02}});
}

} // namespace

const Scene treasure_map = scene<TreasureMap>();

} // namespace wl3::cutscenes
