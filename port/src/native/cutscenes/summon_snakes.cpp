#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene0dFunc: the flute rises and plays; the snakes come and go
class SummonSnakes final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	bool snake_left();
};

// InitCutscene0d
void SummonSnakes::load()
{
	load_pals1(BANK_Pals_b8040, ADDR_Pals_b8040);
	load_pals2(BANK_Pals_b8dc0, ADDR_Pals_b8dc0);
	load_cutscenes4_gfx(gb_);
	load_cutscene_bg_maps(gb_, 1);
	load_cutscene_bg_maps(gb_, 2);
}

void SummonSnakes::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d8d9
		place(wSceneObj2, 156, 72, 0x01);
		advance();
		break;
	case 2: // .Func_9d8ec
		rise(wSceneObj2, 0x7a, 0x54);
		break;
	case 3: // .Func_9d8fc
		wait(20);
		break;
	case 4: // .Func_9d901
		wram_.collection_row() = 0x08;
		advance();
		break;
	case 5: // .Func_9d909
		wait(60);
		break;
	case 6: // .Func_9d90e
		place(wSceneObj3, 88, 64, 0x02);
		play_sfx(mem_, SFX_117);
		advance();
		break;
	case 7: // .Func_9d929: wSceneObj3 left on odd frames, to x $1c, then
	case 9: // wSceneObj4 takes over
		if (!(frame() & 1))
			break;
		if (--mem_.scene_obj3_x_coord() != 0x1c)
			break;
		mem_.scene_obj3_state() = 0;
		place(wSceneObj4, 80, 60, 0x03);
		advance();
		break;
	case 8: // .Func_9d94c: wSceneObj4 left on even frames, to x $18
		if (!snake_left())
			break;
		mem_.scene_obj4_state() = 0;
		place(wSceneObj3, 88, 64, 0x02);
		advance();
		break;
	case 10: // .Func_9d973
		if (!snake_left())
			break;
		mem_.scene_obj4_state() = 0;
		advance();
		break;
	case 11: // .Func_9d980
		wait(80);
		break;
	case 12:
		end(20);
		break;
	default:
		unrealistic();
		return;
	}
	// Func_9f340
	animate_all({wSceneObj3State, wSceneObj4State, wSceneObj2State}, ADDR_Func_9f340 + 0x21, ADDR_OAM_bdb06);
}

// .Func_9d967: on even frames, wSceneObj4 left a pixel; whether it got to x $18
bool SummonSnakes::snake_left()
{
	if (frame() & 1)
		return false;
	return --mem_.scene_obj4_x_coord() == 0x18;
}

} // namespace

const Scene summon_snakes = scene<SummonSnakes>();

} // namespace wl3::cutscenes
