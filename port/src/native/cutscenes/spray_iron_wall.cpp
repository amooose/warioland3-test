#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/spray_iron_wall.hpp"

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
	load_pals1(pals::LOAD.bank, pals::LOAD.addr);
	load_pals2(pals::LOAD.bank, pals::LOAD.addr);
	home::load_far_tiles(gb_, rom::LEVEL_MAIN_TILES23.bank, rom::LEVEL_MAIN_TILES23.addr);
	load_cutscene_bg_maps(gb_, 22);
	place(object(2), 0x20, 0x4c, 0x01);
	place(object(3), 0x50, 0x60, 0x04);
	draw_scene();
}

void SprayIronWall::play()
{
	// .Func_9e60a / .Func_9e61f: down to y $5c / up to y $44, a pixel every
	// 4 frames
	auto move = [&](bool down) {
		if (frame() & 0x03)
			return;
		uint8_t &y = object(2).y();
		if (down)
			++y;
		else
			--y;
		if (y == (down ? 0x5c : 0x44))
			advance();
	};
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: { // .Func_9e5e2: down on even frames
		if (frame() & 1)
			break;
		uint8_t y = ++object(2).y();
		if (y == 0x31) {
			play_sfx(gb_, SFX_112); // Func_9ce1f
			break;
		}
		if (y == 0x44)
			advance();
		break;
	}
	case 2: // .Func_9e5f6
		if (frame() < 0x3c)
			break;
		set_state(object(2), 0x02);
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
		set_state(object(2), 0x01);
		advance();
		break;
	case 12: // .Func_9e63d
		if (frame() < 0x3c)
			break;
		set_state(object(3), 0x03);
		advance();
		break;
	case 13: // .Func_9e64c
		if (object(3).state() == 0x05)
			advance();
		break;
	case 14:
		end(40);
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_scene();
}

// Func_9f86a: object 2 and 3. State 2 hisses (object 2); state 3
// crumbles (object 3) and ends in 5.
void SprayIronWall::draw_scene()
{
	for (const SceneObject obj : {object(2), object(3)}) {
		for (;;) {
			uint8_t s = obj.state();
			if (!s)
				break;
			animate(obj, frameset(frames::DRAW_SCENE, s));
			uint8_t now = obj.state();
			if (now == 0x02) {
				loop_sound(object(2).script_var(), 0x1a, SFX_076); // .Func_9f8a8
			} else if (now == 0x03) {
				loop_sound(object(3).script_var(), 0x0a, SFX_0C4); // .Func_9f8c1
				if (next_state_when_done(obj, 0x05))
					continue;
			}
			draw(obj, sprites::DRAW_SCENE);
			break;
		}
	}
}

} // namespace

const Scene spray_iron_wall = scene<SprayIronWall>();

} // namespace wl3::cutscenes
