// The Owl demonstration; see demo.hpp.
#include "demo.hpp"
#include "pals.hpp"
#include "../data/action_help/owl.hpp"

namespace wl3::action_help {

void OwlDemo::run()
{
	run_state();
	if (action_help_.blacked_out())
		return;
	if (!action_help_.frozen()) {
		animate_object(enemy());
		animate_object(wario(), action_help_.wario_oam_bank(), false);
	}
	load_wario_sprite_from_bank();
	load_object_sprite(enemy());
}

void OwlDemo::run_state()
{
	switch (action_help_.state()) {
	case 0: init_demo(); break;
	case 1:
		if (timer_done())
			start();
		break;
	case 2: fly_left(); break;
	case 3: fly_up(); break;
	case 4: fly_down(); break;
	case 5: fly_left_again(); break;
	case 6: fly_right(); break;
	case 7: glide_left(); break;
	case 8: glide_right(); break;
	case 9: flash_b(); break;
	case 10: drop(); break;
	case 11:
		enemy().y() -= 2;
		if (!timer_done())
			break;
		show_dright();
		show_wario_walk2();
		next_state();
		break;
	case 12:
		if (++wario().x() >= 0xb0)
			finish_special([this] { start(); });
		break;
	default: impossible(gb_); break;
	}
}

// Wario flies in from the right, hanging from the owl.
void OwlDemo::start()
{
	queue_wario_gfx(rom::WARIO_HANG_GFX.bank, rom::WARIO_HANG_GFX.addr);
	MenuObject w = wario();
	w.init(0x38, 0xc0, frames::START);
	w.var() = 0;
	sound_.sfx_timer() = 0;
	action_help_.wario_oam_ptr() = sprites::START.addr;
	action_help_.wario_oam_bank() = sprites::START.bank;
	hide_block_debris(enemy());
	action_help::load_pals_without_water(gb_);
	next_state();
}

bool OwlDemo::flap(uint8_t frames, bool every_other)
{
	play_sfx_rept(frames, SFX_FLAP);
	return !every_other || !(action_help_.counter() & 0x01);
}

void OwlDemo::fly_left()
{
	if (!flap(32, true))
		return;
	if (--wario().x() >= 0x60)
		return;
	show_dup();
	show_wario_hang_vertical();
	next_state();
}

void OwlDemo::fly_up()
{
	if (!flap(32, true))
		return;
	uint8_t y = --wario().y();
	if (y == 0x34) {
		clear_dpad();
		return;
	}
	if (y < 0x20)
		next_state();
}

void OwlDemo::fly_down()
{
	if (!flap(32, true))
		return;
	if (++wario().y() < 0x38)
		return;
	show_dleft();
	show_wario_hang_horizontal();
	next_state();
}

void OwlDemo::fly_left_again()
{
	if (!flap(32, true))
		return;
	uint8_t x = --wario().x();
	if (x == 0x5c) {
		clear_dpad();
		return;
	}
	if (x >= 0x10)
		return;
	show_wario_hang_owl_right();
	next_state();
}

void OwlDemo::fly_right()
{
	if (!flap(32, true))
		return;
	if (++wario().x() < 0x60)
		return;
	sound_.sfx_timer() = 0;
	show_dleft();
	show_wario_owl_move_hang();
	next_state();
}

void OwlDemo::glide_left()
{
	flap(16, false);
	if (--wario().x() >= 0x20)
		return;
	show_dright();
	show_wario_owl_move_hang_right();
	next_state();
}

void OwlDemo::glide_right()
{
	flap(16, false);
	if (++wario().x() < 0x80)
		return;
	clear_dpad();
	show_wario_hang_drop();
	show_owl_fly_up();
	next_state();
}

// B: Wario lets go and drops; the owl flies off.
void OwlDemo::drop()
{
	enemy().y() -= 2;
	if (++wario().y() < 0x40)
		return;
	clear_buttons();
	show_wario_idle2();
	timer() = 0x30;
	next_state();
}

} // namespace wl3::action_help
