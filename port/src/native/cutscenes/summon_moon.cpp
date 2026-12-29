#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/summon_moon.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene57Func: fade in; the item drops in and is used; night falls in
// three fades
class SummonMoon final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene57, Func_9e79a
void SummonMoon::load()
{
	clear_temp_pals(gb_);
	load_cutscenes7_10_gfx(gb_);
	load_cutscene_bg_maps(gb_, 29);
	set_bg_priority_on_top_rows_vram0(gb_);
	place(object(3), 0x4e, 0x54, 0x01);
	place(object(2), 0x10, 0x48, 0x03);
	animate_all({object(2), object(3)}, frames::LOAD, sprites::LOAD, {{0x04, 0x03}});
}

void SummonMoon::play()
{
	auto fade_on_even_frames = [&] { // .Func_9e844
		if (!(frame() & 1))
			fade();
	};
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9e7d9
		clear_temp_bg_ob_pals(gb_);
		load_pals1(pals::PLAY.bank, pals::PLAY.addr);
		load_pals2(pals::PLAY.bank, pals::PLAY.addr);
		advance();
		break;
	case 2: // Func_9cdbd
		fade();
		break;
	case 3: { // .Func_9e7ef: down
		uint8_t y = ++object(2).y();
		if (y == 0x2c) {
			play_sfx(gb_, SFX_112); // Func_9ce1f
			break;
		}
		if (y == 0x52)
			advance();
		break;
	}
	case 4: // .Func_9e7ff
		if (frame() < 0x32)
			break;
		set_state(object(2), 0x04);
		advance();
		break;
	case 5: // .Func_9e80e
		if (object(2).state() != 0x03)
			break;
		set_state(object(3), 0x02);
		play_sfx(gb_, SFX_105);
		advance();
		break;
	case 6: // .Func_9e827
		if (frame() < 0x30)
			break;
		set_state(object(3), 0x01);
		advance();
		break;
	case 7: // .Func_9e836
		next_fade(pals::PLAY_2.bank, pals::PLAY_2.addr);
		break;
	case 8: // .Func_9e844
	case 10:
	case 12:
		fade_on_even_frames();
		break;
	case 9: // .Func_9e84b
		next_fade(pals::PLAY_2.bank, pals::PLAY_3);
		break;
	case 11: // .Func_9e850
		next_fade(pals::PLAY_2.bank, pals::PLAY_4);
		break;
	case 13:
		finish();
		break;
	default:
		impossible(gb_);
		return;
	}
	// Func_9f991: state 4 ends in 3
	animate_all({object(2), object(3)}, frames::LOAD, sprites::LOAD, {{0x04, 0x03}});
}

} // namespace

const Scene summon_moon = scene<SummonMoon>();

} // namespace wl3::cutscenes
