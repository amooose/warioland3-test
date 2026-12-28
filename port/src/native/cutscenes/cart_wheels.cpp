#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "loaders.hpp"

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
	home::load_far_tiles(gb_, BANK_LevelMainTiles14, ADDR_LevelMainTiles14);
	mem_[rVBK] = 1;
	home::load_far_tiles(gb_, BANK_SpecialTiles1, ADDR_SpecialTiles1);
	mem_[rVBK] = 0;
	decompress(BANK_Cutscene11Attrmap, ADDR_Cutscene11Attrmap, v1BGMap0, true);
	decompress(BANK_Cutscene11Tilemap, ADDR_Cutscene11Tilemap, v0BGMap0);
	copy_far(BANK_Pals_cc5c0, ADDR_Pals_cc5c0, wTempPals1, 8 * PAL_SIZE);
	decompress(BANK_CartGfx, ADDR_CartGfx, v0Tiles1, true);
	routines_.copy(ROM(gb_, InitCutscene27) + 0x91, wTempPals2 + 6 * PAL_SIZE, PAL_SIZE); // .palette
	place(wSceneObj2, 86, 88, 0x01);
	draw_scene();
}

void CartWheels::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d674
		set_state(wSceneObj2, 0x02);
		play_sfx(mem_, SFX_CLICK);
		advance();
		break;
	case 2: // .Func_9d687
		wait(50);
		break;
	case 3: // .Func_9d68c
		set_state(wSceneObj2, 0x03);
		play_sfx(mem_, SFX_CLICK);
		advance();
		break;
	case 4: // .Func_9d69f
		wait(180);
		break;
	case 5:
		finish();
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// Func_9f2f3: the cart (bank $1a's animations, bank $62's sprites); a sound
// when state 3's animation ends
void CartWheels::draw_scene()
{
	uint8_t state = mem_.scene_obj2_state();
	if (!state)
		return;
	uint16_t obj = animate(wSceneObj2State, frameset(ADDR_Func_9f2f3 + 0x2a, state), 0x1a);
	if (mem_.scene_obj2_state() == 0x03 && wram_.ow_animation_finished() == 0xff) // .Func_9f30e
		play_sfx(mem_, SFX_06D);
	draw(obj, ADDR_OAM_188279, 0x62);
}

} // namespace

const Scene place_cart_wheels = scene<CartWheels>();

} // namespace wl3::cutscenes
