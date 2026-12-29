#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/feed_octohon.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene44Func: the food drops in; the Octohon swims up to it, eats,
// and swims off; the screen shakes
class FeedOctohon final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	uint8_t octohon_step();
};

// InitCutscene44
void FeedOctohon::load()
{
	vblank_.lcdc_flags_to_flip() = LCDC_BG_MAP;
	load_pals1(pals::LOAD.bank, pals::LOAD.addr);
	load_pals2(pals::LOAD_2.bank, pals::LOAD_2.addr);
	load_cutscenes7_5_gfx(gb_);
	decompress(rom::OCTOHON_GFX.bank, rom::OCTOHON_GFX.addr, v1Tiles1 + 0x40 * TILE_SIZE, true);
	load_cutscene_bg_maps(gb_, 1);
	load_cutscene_bg_maps(gb_, 4);
	set_bg_priority_on_top_rows_bg_map1(gb_);
	set_bg_priority_on_top_rows_vram0(gb_);
	set_bg_priority_on_block(gb_);
}

void FeedOctohon::play()
{
	// .Func_9ebbc: the food sinks a pixel every 4 frames (wGlobalCounter)
	auto sink = [&] {
		if (!(game_.global_counter() & 0x03))
			++object(2).y();
	};
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9eaf7
		place(object(2), 0x20, 0x4c, 0x01);
		advance();
		break;
	case 2: // .Func_9eb05: down on even frames, out of sight
		if (frame() & 1)
			break;
		if (++object(2).y() != 0xa8)
			break;
		object(2).state() = 0;
		advance();
		break;
	case 3: // .Func_9eb18
		if (frame() < 0x1e)
			break;
		collection_.row() = 0x08;
		advance();
		break;
	case 4: // .Func_9eb24
		place(object(2), 0x20, 0x50, 0x02);
		place(object(3), 0x48, 0x20, 0x01);
		advance();
		break;
	case 5: // .Func_9eb3d
		if (frame() == 0x50)
			advance();
		sink();
		break;
	case 6: // .Func_9eb47
		sink();
		if (octohon_step() != 0x48)
			break;
		play_sfx(gb_, SFX_FAT_WALK);
		advance();
		break;
	case 7: // .Func_9eb5c
		if (frame() < 0x02)
			break;
		object(3).x() -= 2;
		advance();
		break;
	case 8: // .Func_9eb68
		if (frame() < 0x06)
			break;
		object(2).state() = 0;
		advance();
		break;
	case 9: // .Func_9eb73
		if (frame() < 0x3c)
			break;
		set_state(object(3), 0x02);
		play_sfx(gb_, SFX_11A);
		advance();
		break;
	case 10: // .Func_9eb8a
		if (object(3).state() != 0x03)
			break;
		object(3).script_var() = 0;
		object(4).y() = 0;
		advance();
		break;
	case 11: // .Func_9eb9a
		wait(60);
		break;
	case 12: // .Func_9eb9f
		if (octohon_step() != 0x88)
			break;
		object(3).state() = 0;
		advance();
		break;
	case 13: // .Func_9ebad
		if (frame() < 0x2d)
			break;
		play_sfx(gb_, SFX_08D);
		advance();
		break;
	case 14:
		shake_screen();
		break;
	case 15:
		end(60);
		break;
	default:
		impossible(gb_);
		return;
	}
	// Func_9fab4: the food, bubbling in state 1
	uint8_t state = object(2).state();
	if (state) {
		const SceneObject obj = animate(object(2), frameset(frames::PLAY, state));
		if (object(2).state() == 0x01)
			periodic_sound(object(2).script_var(), 0x30, SFX_08E); // .Func_9fad6
		draw(obj, sprites::PLAY);
	}
	// Func_9faea: the Octohon (bank $1a's animations, bank $62's sprites);
	// state 2 ends in 3; states 1 and 3 make sounds every $28 frames
	// (counted in object 4)
	for (;;) {
		uint8_t s = object(3).state();
		if (!s)
			break;
		const SceneObject obj = animate(object(3), frameset(frames::PLAY_2, s), 0x1a);
		uint8_t now = object(3).state();
		if (now == 0x01)
			periodic_sound(object(4).y(), 0x28, SFX_08F); // .Func_9fb1f
		else if (now == 0x03)
			periodic_sound(object(4).y(), 0x28, SFX_083); // .Func_9fb38
		else if (now == 0x02 && next_state_when_done(obj, 0x03))
			continue;
		draw(obj, sprites::PLAY_2, 0x62);
		break;
	}
}

// .Func_9ebc7: the Octohon right by .data_9ebe6's steps (by object 3,
// round every $30 frames); its new x
uint8_t FeedOctohon::octohon_step()
{
	uint8_t &i = object(3).script_var(); // .Func_9ebd3
	uint8_t index = i;
	++i;
	if (index >= 0x30) {
		i = 0;
		index = 0;
		++i;
	}
	uint8_t dx = rom::CUTSCENE44_FUNC.at(gb_)[0x11c + index];
	uint8_t &x = object(3).x();
	x += dx;
	return x;
}

} // namespace

const Scene feed_octohon = scene<FeedOctohon>();

} // namespace wl3::cutscenes
