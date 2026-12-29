#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/expel_tornado.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene04Func: the tornado is blown away
class ExpelTornado final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

void ExpelTornado::load()
{
	load_north(pals::LOAD.addr, pals::LOAD.bank, load_cutscenes8_gfx_vram0);
}

void ExpelTornado::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9db1b
		if (frame() < 0x14)
			break;
		place(object(2), 128, 80, 0x02);
		advance();
		break;
	case 2: // .Func_9db32: up
		rise(object(2), 0x70, 0x4a);
		break;
	case 3: // .Func_9db46
		if (frame() < 0x32)
			break;
		place(object(3), 128, 80, 0x03);
		advance();
		break;
	case 4: { // .Func_9db5d
		uint8_t &y = object(3).y();
		--y;
		if (y != 0x4a)
			break;
		play_sfx(gb_, SFX_113);
		advance();
		break;
	}
	case 5: // .Func_9db71
		set_state(object(2), 0x01);
		object(3).state() = 0;
		collection_.row() = 0x08;
		advance();
		break;
	case 6:
		end(60);
		break;
	default:
		impossible(gb_);
		return;
	}
	animate_all({object(3), object(2)}, frames::PLAY, sprites::PLAY); // Func_9f3cd
}

} // namespace

const Scene expel_tornado = scene<ExpelTornado>();

} // namespace wl3::cutscenes
