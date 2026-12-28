#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene06Func: a cloud bobs, rises, and rains
class Rainstorm final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene06
void Rainstorm::load()
{
	load_cutscenes3_gfx(gb_);
	decompress(BANK_Cutscene08Attrmap, ADDR_Cutscene08Attrmap, v1BGMap0, true);
	decompress(BANK_Cutscene08Tilemap, ADDR_Cutscene08Tilemap, v0BGMap0);
	load_pals1(BANK_Pals_b8080, ADDR_Pals_b8080);
	load_pals2(BANK_Pals_b8900, ADDR_Pals_b8900);
	place(wSceneObj2, 72, 80, 0x01); // Func_9d01a
	draw_scene();
}

void Rainstorm::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: { // .Func_9d04b: bob a pixel every 4 frames, until frame $20
		uint8_t f = frame();
		if (f == 1) {
			play_sfx(mem_, SFX_102);
			break;
		}
		if (f & 0x03)
			break;
		mem_.scene_obj2_y_coord() += (f & (1 << 2)) ? 0xff : 0x01;
		if (f >= 0x20)
			advance();
		break;
	}
	case 2: // .Func_9d071
	case 4:
		wait(30);
		break;
	case 3: { // .Func_9d076: up, faster and faster, to y $20
		uint8_t f = frame();
		if (f == 1) {
			play_sfx(mem_, SFX_TEMPLE_ROCK);
			break;
		}
		uint8_t dy = f < 0x08 ? 0xff : f < 0x10 ? 0xfe : 0xfd;
		uint8_t &y = mem_.scene_obj2_y_coord();
		y += dy;
		if (y < 0x20)
			advance();
		break;
	}
	case 5: // .Func_9d09c
		place(wSceneObj2, 64, 80, 0x02);
		advance();
		break;
	case 6: // .Func_9d0af
		if (mem_.scene_obj2_state() != 0x03)
			break;
		wram_.colour_fade_diff() = 0;
		advance();
		break;
	case 7: // .Func_9d0bc
		wait(100);
		break;
	case 8: { // .Func_9d0c1: the rain's sound every 14 frames, and the cloud
		// up a pixel every 4
		uint8_t &rain = wram_.colour_fade_diff(); // .Func_9d0d3
		++rain;
		if (rain >= 0x0e) {
			rain = 0;
			play_sfx(mem_, SFX_023);
		}
		if (frame() & 0x03)
			break;
		uint8_t &y = mem_.scene_obj2_y_coord();
		--y;
		if (y == 0x28)
			advance();
		break;
	}
	case 9:
		end(40);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// Func_9f11e: wSceneObj2; state 2 ends in 3
void Rainstorm::draw_scene()
{
	uint16_t obj;
	for (;;) {
		uint8_t s = mem_.scene_obj2_state();
		if (!s)
			return;
		obj = animate(wSceneObj2State, frameset(ADDR_Func_9f11e + 0x22, s));
		if (mem_.scene_obj2_state() != 0x02 || !next_state_when_done(obj, 0x03))
			break;
	}
	draw(obj, ADDR_OAM_bd377);
}

} // namespace

const Scene rainstorm = scene<Rainstorm>();

} // namespace wl3::cutscenes
