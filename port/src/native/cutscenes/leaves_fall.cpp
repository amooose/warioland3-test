#include "cutscene.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/leaves_fall.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene1fFunc: a leaf drifts down, and the creature walks off
class LeavesFall final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene1f, Func_9dc6a
void LeavesFall::load()
{
	load_pals1(pals::LOAD.bank, pals::LOAD.addr);
	load_pals2(pals::LOAD_2.bank, pals::LOAD_2.addr);
	load_cutscenes7_5_gfx(gb_);
	load_cutscene_bg_maps(gb_, 16);
	set_bg_priority_on_top_rows_vram0(gb_);
	set_bg_priority_on_block(gb_);
	place(object(3), 96, 112, 0x04);
	draw_scene();
}

void LeavesFall::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9dc99
		place(object(2), 36, 42, 0x01);
		advance();
		break;
	case 2: { // .Func_9dcac: down and right, on odd frames
		if (!(frame() & 1))
			break;
		++object(2).y();
		uint8_t x = ++object(2).x();
		if (x == 0x2e) {
			play_sfx(gb_, SFX_11D);
			break;
		}
		if (x == 0x4a)
			advance();
		break;
	}
	case 3: // .Func_9dcca
		if (frame() < 0x46)
			break;
		object(2).state() = 0;
		advance();
		break;
	case 4: // .Func_9dcd5
		if (frame() < 0x1e)
			break;
		set_state(object(3), 0x02);
		advance();
		break;
	case 5: // .Func_9dce4
		if (object(3).frame() != 0x0a)
			break;
		play_sfx(gb_, SFX_FAT_WALK);
		advance();
		break;
	case 6: // .Func_9dcf5
		if (object(3).state() == 0x03)
			advance();
		break;
	case 7: // .Func_9dcfe
		wait(40);
		break;
	case 8:
		end(120);
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_scene();
}

// Func_9f423: object 2 and 3. In state 2 (on to 3), object 3 steps at
// frames 7 and 8 in turn; in state 3, a sound every $1a frames (both kept
// in object 3, whichever object is drawn).
void LeavesFall::draw_scene()
{
	for (const SceneObject obj : {object(2), object(3)}) {
		for (;;) {
			uint8_t s = obj.state();
			if (!s)
				break;
			animate(obj, frameset(frames::DRAW_SCENE, s));
			uint8_t now = obj.state();
			if (now == 0x02) {
				// .Func_9f45a
				uint8_t frame = object(3).frame();
				uint8_t &foot = object(3).script_var();
				if (frame == (foot ? 0x08 : 0x07)) {
					foot = static_cast<uint8_t>(foot ^ 1);
					play_sfx(gb_, SFX_FAT_WALK);
				}
				if (next_state_when_done(obj, 0x03))
					continue;
			} else if (now == 0x03) {
				loop_sound(object(3).script_var(), 0x1a, SFX_076); // .Func_9f483
			}
			draw(obj, sprites::DRAW_SCENE);
			break;
		}
	}
}

} // namespace

const Scene leaves_fall = scene<LeavesFall>();

} // namespace wl3::cutscenes
