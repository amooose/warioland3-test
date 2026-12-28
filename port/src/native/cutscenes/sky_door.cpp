#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene4aFunc: the key comes in from the right and turns in the lock
class SkyDoor final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene4a, Func_9e438
void SkyDoor::load()
{
	load_pals1(BANK_Pals_b83c0, ADDR_Pals_b83c0);
	load_pals2(BANK_Pals_b9040, ADDR_Pals_b9040);
	load_cutscenes7_10_gfx(gb_);
	load_cutscene_bg_maps(gb_, 17);
	place(object(2), 0x40, 0xb0, 0x02);
	place(object(3), 0x44, 0x50, 0x01);
	animate_all({object(2), object(3)}, ADDR_Func_9f7bb__framesets, ADDR_OAM_bee6e);
}

void SkyDoor::play()
{
	auto at_frame = [&](uint8_t f, uint16_t sfx) {
		if (object(2).frame() != f)
			return;
		if (sfx)
			play_sfx(mem_, sfx);
		advance();
	};
	switch (mem_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e469
		if (--object(2).x() == 0x56)
			advance();
		break;
	case 2: // .Func_9e474
		if (frame() < 0x3c)
			break;
		set_state(object(2), 0x03);
		advance();
		break;
	case 3: // .Func_9e483
		at_frame(0x04, SFX_CLICK);
		break;
	case 4: // .Func_9e494
		at_frame(0x06, SFX_132);
		break;
	case 5: // .Func_9e4a5
		at_frame(0x07, 0);
		break;
	case 6:
		end(40);
		break;
	default:
		impossible(gb_);
		return;
	}
	// Func_9f7bb
	animate_all({object(2), object(3)}, ADDR_Func_9f7bb__framesets, ADDR_OAM_bee6e);
}

} // namespace

const Scene open_sky_door = scene<SkyDoor>();

} // namespace wl3::cutscenes
