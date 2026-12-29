#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"
#include "../data/cutscenes/cart_wheels.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene27Func: the wheels go on, click by click
class CartWheels final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

// InitCutscene27, Func_9d64b
void CartWheels::load()
{
	home::load_far_tiles(gb_, rom::LEVEL_MAIN_TILES14.bank, rom::LEVEL_MAIN_TILES14.addr);
	display_.use_vram(1);
	home::load_far_tiles(gb_, rom::SPECIAL_TILES1.bank, rom::SPECIAL_TILES1.addr);
	display_.use_vram(0);
	decompress(rom::CUTSCENE11_ATTRMAP.bank, rom::CUTSCENE11_ATTRMAP.addr, v1BGMap0, true);
	decompress(rom::CUTSCENE11_TILEMAP.bank, rom::CUTSCENE11_TILEMAP.addr, v0BGMap0);
	copy_far(pals::LOAD.bank, pals::LOAD.addr, screen_.bg_pals(), 8 * PAL_SIZE);
	decompress(rom::CART_GFX.bank, rom::CART_GFX.addr, v0Tiles1, true);
	routines_.copy(rom::INIT_CUTSCENE27.at(gb_) + 0x91, screen_.ob_pals(6), PAL_SIZE); // .palette
	place(object(2), 86, 88, 0x01);
	draw_scene();
}

void CartWheels::play()
{
	switch (map_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d674
		set_state(object(2), 0x02);
		play_sfx(gb_, SFX_CLICK);
		advance();
		break;
	case 2: // .Func_9d687
		wait(50);
		break;
	case 3: // .Func_9d68c
		set_state(object(2), 0x03);
		play_sfx(gb_, SFX_CLICK);
		advance();
		break;
	case 4: // .Func_9d69f
		wait(180);
		break;
	case 5:
		finish();
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_scene();
}

// Func_9f2f3: the cart (bank $1a's animations, bank $62's sprites); a sound
// when state 3's animation ends
void CartWheels::draw_scene()
{
	uint8_t state = object(2).state();
	if (!state)
		return;
	const SceneObject obj = animate(object(2), frameset(frames::DRAW_SCENE, state), 0x1a);
	if (object(2).state() == 0x03 && map_.animation_finished() == 0xff) // .Func_9f30e
		play_sfx(gb_, SFX_06D);
	draw(obj, sprites::DRAW_SCENE, 0x62);
}

} // namespace

const Scene place_cart_wheels = scene<CartWheels>();

} // namespace wl3::cutscenes
