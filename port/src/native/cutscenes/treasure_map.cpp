#include "cutscene.hpp"
#include "loaders.hpp"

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
	decompress(BANK_Cutscene10Attrmap, ADDR_Cutscene10Attrmap, v1BGMap0, true);
	decompress(BANK_Cutscene10Tilemap, ADDR_Cutscene10Tilemap, v0BGMap0);
	clear_temp_pals(gb_);
}

void TreasureMap::play()
{
	switch (mem_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d5f1: the palettes to fade to, from black
		copy_far(BANK_Pals_b8100, ADDR_Pals_b8100, mem_.bg_pals(), 8 * PAL_SIZE);
		copy_far(BANK_Pals_b8d00, ADDR_Pals_b8d00, mem_.ob_pals(), 8 * PAL_SIZE);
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
		play_sfx(mem_, SFX_103);
		advance();
		break;
	case 5: // .Func_9d631
		if (object(2).frame() != 0x05)
			break;
		play_sfx(mem_, SFX_107);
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
	animate_all({object(2)}, ADDR_Func_9f2cd__framesets, ADDR_OAM_bda01, {{0x01, 0x02}});
}

} // namespace

const Scene treasure_map = scene<TreasureMap>();

} // namespace wl3::cutscenes
