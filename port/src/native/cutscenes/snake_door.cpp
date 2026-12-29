#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/snake_door.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene15Func / Cutscene49Func: the snake drops in, bites the lock,
// and the door slides open
class SnakeDoor final : public Cutscene {
public:
	explicit SnakeDoor(GB *gb, uint16_t pals1, uint16_t pals2) : Cutscene(gb), pals1_(pals1), pals2_(pals2) {}

	void load() override;
	void play() override;

private:
	void draw_scene();

	uint16_t pals1_;
	uint16_t pals2_;
};

// InitCutscene15, InitCutscene49: the door's halves in the window and the
// BG, which scroll apart
void SnakeDoor::load()
{
	static_assert(pals::LOAD == pals::LOAD_2 && pals::LOAD_3 == pals::LOAD_4);
	load_pals1(pals::LOAD, pals1_);
	load_pals2(pals::LOAD_3, pals2_);
	vblank_.lcdc_flags_to_flip() = LCDC_WINDOW; // .asm_9c367
	display_.set_window_y(0x28);
	screen_.cutscene_wy() = 0x28;
	display_.set_window_x(80 + WX_OFS);
	screen_.cutscene_wx() = 80 + WX_OFS;
	load_cutscenes2_gfx(gb_);
	load_cutscene_bg_maps(gb_, 14);
	load_cutscene_bg_maps(gb_, 13);
	// Func_9da0e
	set_state(object(4), 0x05);
	object(4).y() = 96;
	object(4).x() = 80;
	set_state(object(5), 0x06);
	object(5).y() = 96;
	object(5).x() = 80;
	draw_scene();
}

void SnakeDoor::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9da4d
		wait(20);
		break;
	case 2: // .Func_9da52
		set_state(object(2), 0x01);
		object(2).y() = 0;
		object(2).x() = 80;
		advance();
		break;
	case 3: // .Func_9da65: down on even frames
		if (frame() & 1)
			break;
		if (++object(2).y() != 0x45)
			break;
		play_sfx(gb_, SFX_CLICK);
		advance();
		break;
	case 4: // .Func_9da7c
		if (frame() < 0x14)
			break;
		set_state(object(2), 0x04);
		advance();
		break;
	case 5: // .Func_9da8b: the bite (its sound at frame 3), until state 1
		if (object(2).state() != 0x01) {
			if (object(2).frame() == 0x03 && !object(2).duration())
				play_sfx(gb_, SFX_12C);
			break;
		}
		set_state(object(2), 0x02);
		set_state(object(3), 0x03);
		object(3).y() = object(2).y();
		object(3).x() = object(2).x();
		advance();
		break;
	case 6: // .Func_9dac4
		wait(40);
		break;
	case 7: { // .Func_9dac9: apart a pixel every 8 frames, rumbling
		uint8_t &rumble = object(4).script_var(); // .Func_9daf0
		++rumble;
		if (rumble >= 0x11) {
			rumble = 0;
			play_sfx(gb_, SFX_01F);
		}
		if (frame() & 0x07)
			break;
		++screen_.cutscene_wx();
		++object(5).x();
		++object(3).x();
		++screen_.scx();
		--object(4).x();
		if (--object(2).x() == 0x40)
			advance();
		break;
	}
	case 8:
		end(40);
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_scene();
}

// Func_9f38d: object 2 to 5; state 4 goes back to 1
void SnakeDoor::draw_scene()
{
	for (const SceneObject obj : {object(2), object(3), object(4), object(5)}) {
		for (;;) {
			uint8_t s = obj.state();
			if (!s)
				break;
			animate(obj, frameset(frames::DRAW_SCENE, s));
			if (obj.state() == 0x04 && next_state_when_done(obj, 0x01))
				continue;
			draw(obj, sprites::DRAW_SCENE);
			break;
		}
	}
}

} // namespace

const Scene open_blue_snake_door = scene<SnakeDoor, ADDR_Pals_b81c0, ADDR_Pals_b8e80>();
const Scene open_golden_snake_door = scene<SnakeDoor, ADDR_Pals_b8180, ADDR_Pals_b8e40>();

} // namespace wl3::cutscenes
