#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene1eFunc: the switch is pressed, and the bombs go off
class ExplodeBombs final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene1e, Func_9d536
void ExplodeBombs::load()
{
	load_pals1(BANK_Pals_b80c0, ADDR_Pals_b80c0);
	load_pals2(BANK_Pals_b8cc0, ADDR_Pals_b8cc0);
	load_cutscenes3_gfx(gb_);
	decompress(BANK_Cutscene09Attrmap, ADDR_Cutscene09Attrmap, v1BGMap0, true);
	decompress(BANK_Cutscene09Tilemap, ADDR_Cutscene09Tilemap, v0BGMap0);
	place(object(2), 83, 80, 0x04);
	place(object(3), 54, 80, 0x02);
	place(object(4), 83, 80, 0x03);
	animate_all({object(2), object(4), object(3)}, ADDR_Func_9f2a2__framesets, ADDR_OAM_bd971);
}

void ExplodeBombs::play()
{
	switch (mem_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d589
		wait(15);
		break;
	case 2: // .Func_9d58e
		if (++object(3).y() != 0x3b)
			break;
		play_sfx(mem_, SFX_SWITCH);
		advance();
		break;
	case 3: // .Func_9d5a1
		wait(60);
		break;
	case 4: // .Func_9d5a6
		set_state(object(2), 0x01);
		play_sfx(mem_, SFX_10E);
		advance();
		break;
	case 5: // .Func_9d5b9
		wait(70);
		break;
	case 6: // .Func_9d5be
		if (object(2).frame() == 0x03)
			advance();
		break;
	case 7: // .Func_9d5c7
		set_state(object(2), 0x05);
		advance();
		break;
	case 8: // .Func_9d5d2
		wait(30);
		break;
	case 9:
		whiten();
		break;
	case 10:
		finish();
		break;
	default:
		impossible(gb_);
		return;
	}
	// Func_9f2a2
	animate_all({object(2), object(4), object(3)}, ADDR_Func_9f2a2__framesets, ADDR_OAM_bd971);
}

} // namespace

const Scene explode_bombs = scene<ExplodeBombs>();

} // namespace wl3::cutscenes
