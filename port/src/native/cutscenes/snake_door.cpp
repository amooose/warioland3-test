#include "cutscene.hpp"
#include "loaders.hpp"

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
	static_assert(BANK_Pals_b81c0 == BANK_Pals_b8180 && BANK_Pals_b8e80 == BANK_Pals_b8e40);
	load_pals1(BANK_Pals_b81c0, pals1_);
	load_pals2(BANK_Pals_b8e80, pals2_);
	wram_.lcdc_flags_to_flip() = LCDC_WINDOW; // .asm_9c367
	mem_[rWY] = 0x28;
	wram_.cutscene_wy() = 0x28;
	mem_[rWX] = 80 + WX_OFS;
	wram_.cutscene_wx() = 80 + WX_OFS;
	load_cutscenes2_gfx(gb_);
	load_cutscene_bg_maps(gb_, 14);
	load_cutscene_bg_maps(gb_, 13);
	// Func_9da0e
	set_state(wSceneObj4, 0x05);
	mem_.scene_obj4() = 96;
	mem_.scene_obj4_x_coord() = 80;
	set_state(wSceneObj5, 0x06);
	mem_.scene_obj5() = 96;
	mem_.scene_obj5_x_coord() = 80;
	draw_scene();
}

void SnakeDoor::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9da4d
		wait(20);
		break;
	case 2: // .Func_9da52
		set_state(wSceneObj2, 0x01);
		mem_.scene_obj2_y_coord() = 0;
		mem_.scene_obj2_x_coord() = 80;
		advance();
		break;
	case 3: // .Func_9da65: down on even frames
		if (frame() & 1)
			break;
		if (++mem_.scene_obj2_y_coord() != 0x45)
			break;
		play_sfx(mem_, SFX_CLICK);
		advance();
		break;
	case 4: // .Func_9da7c
		if (frame() < 0x14)
			break;
		set_state(wSceneObj2, 0x04);
		advance();
		break;
	case 5: // .Func_9da8b: the bite (its sound at frame 3), until state 1
		if (mem_.scene_obj2_state() != 0x01) {
			if (mem_.scene_obj2_frame() == 0x03 && !mem_.scene_obj2_duration())
				play_sfx(mem_, SFX_12C);
			break;
		}
		set_state(wSceneObj2, 0x02);
		set_state(wSceneObj3, 0x03);
		mem_.scene_obj3_y_coord() = mem_.scene_obj2_y_coord();
		mem_.scene_obj3_x_coord() = mem_.scene_obj2_x_coord();
		advance();
		break;
	case 6: // .Func_9dac4
		wait(40);
		break;
	case 7: { // .Func_9dac9: apart a pixel every 8 frames, rumbling
		uint8_t &rumble = mem_.scene_obj4_unk7(); // .Func_9daf0
		++rumble;
		if (rumble >= 0x11) {
			rumble = 0;
			play_sfx(mem_, SFX_01F);
		}
		if (frame() & 0x07)
			break;
		++wram_.cutscene_wx();
		++mem_.scene_obj5_x_coord();
		++mem_.scene_obj3_x_coord();
		++wram_.scx();
		--mem_.scene_obj4_x_coord();
		if (--mem_.scene_obj2_x_coord() == 0x40)
			advance();
		break;
	}
	case 8:
		end(40);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// Func_9f38d: wSceneObj2 to 5; state 4 goes back to 1
void SnakeDoor::draw_scene()
{
	for (uint16_t state : {wSceneObj2State, wSceneObj3State, wSceneObj4State, wSceneObj5State}) {
		for (;;) {
			uint8_t s = mem_[state];
			if (!s)
				break;
			uint16_t obj = animate(state, frameset(ADDR_Func_9f38d + 0x34, s));
			if (mem_[state] == 0x04 && next_state_when_done(obj, 0x01))
				continue;
			draw(obj, ADDR_OAM_bdce6);
			break;
		}
	}
}

} // namespace

const Scene open_blue_snake_door = scene<SnakeDoor, ADDR_Pals_b81c0, ADDR_Pals_b8e80>();
const Scene open_golden_snake_door = scene<SnakeDoor, ADDR_Pals_b8180, ADDR_Pals_b8e40>();

} // namespace wl3::cutscenes
