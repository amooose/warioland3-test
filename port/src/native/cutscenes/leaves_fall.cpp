#include "cutscene.hpp"
#include "loaders.hpp"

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
	load_pals1(BANK_Pals_b8280, ADDR_Pals_b8280);
	load_pals2(BANK_Pals_b8f00, ADDR_Pals_b8f00);
	load_cutscenes7_5_gfx(gb_);
	load_cutscene_bg_maps(gb_, 16);
	set_bg_priority_on_top_rows_vram0(gb_);
	set_bg_priority_on_block(gb_);
	place(wSceneObj3, 96, 112, 0x04);
	draw_scene();
}

void LeavesFall::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9dc99
		place(wSceneObj2, 36, 42, 0x01);
		advance();
		break;
	case 2: { // .Func_9dcac: down and right, on odd frames
		if (!(frame() & 1))
			break;
		++mem_.scene_obj2_y_coord();
		uint8_t x = ++mem_.scene_obj2_x_coord();
		if (x == 0x2e) {
			play_sfx(mem_, SFX_11D);
			break;
		}
		if (x == 0x4a)
			advance();
		break;
	}
	case 3: // .Func_9dcca
		if (frame() < 0x46)
			break;
		mem_.scene_obj2_state() = 0;
		advance();
		break;
	case 4: // .Func_9dcd5
		if (frame() < 0x1e)
			break;
		set_state(wSceneObj3, 0x02);
		advance();
		break;
	case 5: // .Func_9dce4
		if (mem_.scene_obj3_frame() != 0x0a)
			break;
		play_sfx(mem_, SFX_FAT_WALK);
		advance();
		break;
	case 6: // .Func_9dcf5
		if (mem_.scene_obj3_state() == 0x03)
			advance();
		break;
	case 7: // .Func_9dcfe
		wait(40);
		break;
	case 8:
		end(120);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// Func_9f423: wSceneObj2 and 3. In state 2 (on to 3), wSceneObj3 steps at
// frames 7 and 8 in turn; in state 3, a sound every $1a frames (both kept
// in wSceneObj3Unk7, whichever object is drawn).
void LeavesFall::draw_scene()
{
	for (uint16_t state : {wSceneObj2State, wSceneObj3State}) {
		for (;;) {
			uint8_t s = mem_[state];
			if (!s)
				break;
			uint16_t obj = animate(state, frameset(ADDR_Func_9f423 + 0x2f, s));
			uint8_t now = mem_[state];
			if (now == 0x02) {
				// .Func_9f45a
				uint8_t frame = mem_.scene_obj3_frame();
				uint8_t &foot = mem_.scene_obj3_unk7();
				if (frame == (foot ? 0x08 : 0x07)) {
					foot = static_cast<uint8_t>(foot ^ 1);
					play_sfx(mem_, SFX_FAT_WALK);
				}
				if (next_state_when_done(obj, 0x03))
					continue;
			} else if (now == 0x03) {
				loop_sound(wSceneObj3Unk7, 0x1a, SFX_076); // .Func_9f483
			}
			draw(obj, ADDR_OAM_bdfa5);
			break;
		}
	}
}

} // namespace

const Scene leaves_fall = scene<LeavesFall>();

} // namespace wl3::cutscenes
