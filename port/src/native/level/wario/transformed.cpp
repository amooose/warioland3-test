#include "transformed.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look SWIMMING_LOOK{BANK_WarioSwimGfx, ADDR_WarioSwimGfx, BANK_OAM_15254, ADDR_OAM_15254, OAM1};
constexpr Animation COME_ROUND{ADDR_Frameset_155a6, ADDR_Frameset_155ab};
constexpr uint8_t INVINCIBLE_FRAMES = 16;

} // namespace

void Transformed::recover_in_water()
{
	home::clear_transformation_values(gb_);
	mem_.invincible_counter() = INVINCIBLE_FRAMES;
	home::update_level_music(gb_);
	go(SUBMERGE);
	mem_.wario_state_cycles() = 1;
	set_pal(ADDR_WarioDefaultPal);
	animate(SWIMMING_LOOK, COME_ROUND);
	play_sfx(SFX_RECOVERY);
}

} // namespace wl3::level::wario
