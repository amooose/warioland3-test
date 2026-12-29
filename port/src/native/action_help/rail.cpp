// The Rail demonstration; see demo.hpp.
#include "demo.hpp"
#include "pals.hpp"
#include "../data/action_help/rail.hpp"

namespace wl3::action_help {

void RailDemo::run()
{
	run_state();
	if (action_help_.blacked_out())
		return;
	if (!action_help_.frozen()) {
		animate_object(enemy(), enemy().frameset_bank(), false);
		animate_object(wario(), action_help_.wario_oam_bank(), true);
	}
	load_wario_sprite_from_bank();
	load_object_sprite(enemy());
}

void RailDemo::run_state()
{
	switch (action_help_.state()) {
	case 0: init_demo(); break;
	case 1:
		if (timer_done())
			start();
		break;
	case 2: ride_left(); break;
	case 3:
		if (!ride_right())
			break;
		wario_var() = 0x18;
		next_state();
		break;
	case 4: flash_b(); break;
	case 5:
		++enemy().x();
		if (!jump_above(0x40))
			land();
		break;
	case 6: rail_leaves(); break;
	case 7: rail_back(); break;
	case 8: grab_rail(true); break;
	case 9:
		if (!wario().animation_ended())
			break;
		show_wario_hang_rail_right();
		next_state();
		break;
	case 10: ride_left(); break;
	case 11:
		if (ride_right())
			next_state();
		break;
	case 12: flash_a(); break;
	case 13: fall(); break;
	case 14: rail_leaves(); break;
	case 15: rail_back(); break;
	case 16: grab_rail(false); break;
	case 17:
		if (wario().animation_ended())
			finish_special([this] { start(); });
		break;
	default: impossible(gb_); break;
	}
}

// Wario hangs from the rail (object 4).
void RailDemo::start()
{
	queue_wario_gfx(rom::WARIO_HANG_GFX.bank, rom::WARIO_HANG_GFX.addr);
	MenuObject w = wario();
	w.init(0x38, 0x50, frames::START);
	w.var() = 0;
	sound_.sfx_timer() = 0;
	action_help_.wario_oam_ptr() = sprites::START.addr;
	action_help_.wario_oam_bank() = sprites::START.bank;
	init_object(enemy(), 0x20, 0x4c, frames::START_2, sprites::START_2.addr, sprites::START_2.bank);
	action_help::load_pals_without_water(gb_);
	next_state();
}

void RailDemo::ride_left()
{
	play_sfx_rept(30, SFX_08C);
	--wario().x();
	if (--enemy().x() >= 0x1c)
		return;
	show_rail_rotate_right();
	next_state();
}

bool RailDemo::ride_right()
{
	play_sfx_rept(30, SFX_08C);
	++wario().x();
	if (++enemy().x() < 0x4c)
		return false;
	sound_.sfx().hi() = 0xff; // stop_sfx
	sound_.sfx().lo() = 0x00;
	show_wario_jump2();
	return true;
}

void RailDemo::land()
{
	wario().y() = 0x40;
	wario_var() = 0;
	clear_buttons();
	show_wario_idle2();
	next_state();
}

void RailDemo::rail_leaves()
{
	if (++enemy().x() < 0x7c)
		return;
	show_rail_rotate_left();
	next_state();
}

void RailDemo::rail_back()
{
	if (--enemy().x() >= 0x4c)
		return;
	show_a();
	show_wario_jump2();
	next_state();
}

// Wario jumps up and grabs the rail.
void RailDemo::grab_rail(bool reset_sfx_timer)
{
	if (!jump_above(0x38))
		return;
	wario().y() = 0x38;
	wario_var() = 0;
	if (reset_sfx_timer)
		sound_.sfx_timer() = 0;
	clear_buttons();
	show_wario_hang_stopped();
	next_state();
}

// A: Wario lets go and falls to the ground.
void RailDemo::fall()
{
	++enemy().x();
	uint8_t &step = wario_var();
	if (step != 0x27)
		++step;
	wario().y() += rom::JUMP_VEL_TABLE_NORMAL.at(gb_)[step];
	if (step < 0x18 || wario().y() < 0x40)
		return;
	land();
}

} // namespace wl3::action_help
