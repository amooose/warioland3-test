#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene4fFunc: the spray can comes down, sprays up and down twice, and
// the wall rusts away
class SprayIronWall final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene4f, Func_9e5a1
void SprayIronWall::load()
{
	load_pals1(BANK_Pals_b8480, ADDR_Pals_b8480);
	load_pals2(BANK_Pals_b8480, ADDR_Pals_b8480);
	home::load_far_tiles(gb_, BANK_LevelMainTiles23, ADDR_LevelMainTiles23);
	load_cutscene_bg_maps(gb_, 22);
	place(wSceneObj2, 0x20, 0x4c, 0x01);
	place(wSceneObj3, 0x50, 0x60, 0x04);
	draw_scene();
}

void SprayIronWall::play()
{
	// .Func_9e60a / .Func_9e61f: down to y $5c / up to y $44, a pixel every
	// 4 frames
	auto move = [&](bool down) {
		if (frame() & 0x03)
			return;
		uint8_t &y = mem_.scene_obj2_y_coord();
		if (down)
			++y;
		else
			--y;
		if (y == (down ? 0x5c : 0x44))
			advance();
	};
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: { // .Func_9e5e2: down on even frames
		if (frame() & 1)
			break;
		uint8_t y = ++mem_.scene_obj2_y_coord();
		if (y == 0x31) {
			play_sfx(mem_, SFX_112); // Func_9ce1f
			break;
		}
		if (y == 0x44)
			advance();
		break;
	}
	case 2: // .Func_9e5f6
		if (frame() < 0x3c)
			break;
		set_state(wSceneObj2, 0x02);
		advance();
		break;
	case 3: // .Func_9e605
		wait(45);
		break;
	case 4: // .Func_9e60a
	case 8:
		move(true);
		break;
	case 5: // .Func_9e61a
	case 7:
	case 9:
		wait(8);
		break;
	case 6: // .Func_9e61f
	case 10:
		move(false);
		break;
	case 11: // .Func_9e62e
		if (frame() < 0x1e)
			break;
		set_state(wSceneObj2, 0x01);
		advance();
		break;
	case 12: // .Func_9e63d
		if (frame() < 0x3c)
			break;
		set_state(wSceneObj3, 0x03);
		advance();
		break;
	case 13: // .Func_9e64c
		if (mem_.scene_obj3_state() == 0x05)
			advance();
		break;
	case 14:
		end(40);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// Func_9f86a: wSceneObj2 and 3. State 2 hisses (wSceneObj2Unk7); state 3
// crumbles (wSceneObj3Unk7) and ends in 5.
void SprayIronWall::draw_scene()
{
	for (uint16_t state : {wSceneObj2State, wSceneObj3State}) {
		for (;;) {
			uint8_t s = mem_[state];
			if (!s)
				break;
			uint16_t obj = animate(state, frameset(ADDR_Func_9f86a + 0x2f, s));
			uint8_t now = mem_[state];
			if (now == 0x02) {
				loop_sound(wSceneObj2Unk7, 0x1a, SFX_076); // .Func_9f8a8
			} else if (now == 0x03) {
				loop_sound(wSceneObj3Unk7, 0x0a, SFX_0C4); // .Func_9f8c1
				if (next_state_when_done(obj, 0x05))
					continue;
			}
			draw(obj, ADDR_OAM_bf157);
			break;
		}
	}
}

} // namespace

const Scene spray_iron_wall = scene<SprayIronWall>();

} // namespace wl3::cutscenes
