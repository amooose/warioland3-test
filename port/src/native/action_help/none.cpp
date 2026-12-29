// The demonstration without a power-up; see demo.hpp.
#include "demo.hpp"
#include "../data/action_help/none.hpp"

namespace wl3::action_help {

void NoPowerUpDemo::run()
{
	run_state();
	if (action_help_.blacked_out())
		return;
	if (!action_help_.frozen()) {
		MenuObject debris = object(5);
		animate_object(debris);
		load_object_sprite(debris);
		animate_object(enemy());
		animate_wario(0x05);
	}
	load_object_sprite(enemy());
	load_wario_sprite();
}

void NoPowerUpDemo::run_state()
{
	switch (action_help_.state()) {
	case 0: init_demo(); break;
	case 1:
		if (!--timer())
			start();
		break;
	case 2: approach(); break;
	case 3: stomp(); break;
	case 4: land_on_paragoom(); break;
	case 5: wait_then_attack(); break;
	case 6: flash_b(); break;
	case 7: attack_until_gone(); break;
	case 8: paragoom_falls(); break;
	case 9: approach_block(); break;
	case 10: break_block(); break;
	case 11: bounce_back(); break;
	case 12: wait_then_walk(); break;
	case 13: walk_to_block(); break;
	case 14: bump_solid_block(); break;
	case 15: bounce_back(); break;
	case 16: wait_then_walk(); break;
	case 17: approach_slide(); break;
	case 18: jump_over(); break;
	case 19: slide_comes(); break;
	case 20: approach_slide_again(); break;
	case 21: jump_onto_slide(); break;
	case 22: wait_then_walk(); break;
	case 23: ride_slide(); break;
	case 24: flash_ddown(); break;
	case 25: roll(); break;
	case 26: roll_to_block(); break;
	case 27: bump_while_rolling(); break;
	case 28: bounce_off(); break;
	case 29: wait_then_walk(); break;
	case 30: approach_last_slide(); break;
	case 31: jump_over(); break;
	case 32: slide_leaves(); break;
	default: impossible(gb_); break;
	}
}

// Wario walks in towards a Para-Goom.
void NoPowerUpDemo::start()
{
	show_initial_wario_walk();
	show_dright();
	show_paragoom_walk();
	hide_obj5_debris();
	load_pals_without_water();
	next_state();
}

void NoPowerUpDemo::approach()
{
	dec_twice_odd(enemy().x());
	if (enemy().x() >= 0x60)
		return;
	show_a();
	show_wario_jump();
	next_state();
}

// The Para-Goom walks under Wario as he jumps, and he lands on it.
void NoPowerUpDemo::stomp()
{
	jump_wario();
	if (wario_var() >= 0x18 && wario().y() >= 0x34) {
		play_sfx(gb_, SFX_014);
		wario_var() = 0x0a;
		show_paragoom_stun();
		next_state();
		return;
	}
	MenuObject paragoom = enemy();
	if (wario().x() == paragoom.x())
		return;
	dec_twice_odd(paragoom.x());
	if (wario().x() < paragoom.x())
		return;
	paragoom.x() = wario().x();
	clear_buttons();
	clear_dpad();
}

// Wario bounces off; the stunned Para-Goom flies up with him, then both
// land.
void NoPowerUpDemo::land_on_paragoom()
{
	MenuObject paragoom = enemy();
	paragoom.y() += jump_wario();
	if (paragoom.y() < 0x40) {
		++paragoom.x();
		if (action_help_.counter() & 0x01)
			++paragoom.x();
		return;
	}
	paragoom.y() = 0x40;
	if (wario().y() < 0x40)
		return;
	wario().y() = 0x40;
	wario_var() = 0;
	show_wario_idle();
	timer() = 0x30;
	next_state();
}

void NoPowerUpDemo::wait_then_attack()
{
	if (--timer())
		return;
	show_wario_attack();
	wario_var() = 0x30;
	next_state();
}

// Wario's shoulder charge pushes the Para-Goom left; true once it's past
// x_limit.
bool NoPowerUpDemo::attack_paragoom(uint8_t x_limit)
{
	play_sfx_rept(6, SFX_ATTACK);
	if (--wario_var() >= 0x2b)
		return false;
	dec_twice_odd(enemy().x());
	return enemy().x() < x_limit;
}

void NoPowerUpDemo::attack_until_gone()
{
	if (!attack_paragoom(0x4c))
		return;
	play_sfx(gb_, SFX_017);
	clear_buttons();
	wario_var() = 0;
	show_wario_idle();
	timer() = 0x30;
	next_state();
}

// The Para-Goom is knocked off screen; a cracked and a solid block come in.
void NoPowerUpDemo::paragoom_falls()
{
	MenuObject obj = enemy();
	obj.x() += 2;
	uint8_t &step = wario_var();
	++step;
	if (step >= 0x28)
		step = 0x27;
	obj.y() += rom::JUMP_VEL_TABLE_NORMAL.at(gb_)[step];
	if (obj.y() < 0x80)
		return;

	obj.init(0x40, 0xe8, frames::PARAGOOM_FALLS);
	obj.oam_data() = sprites::PARAGOOM_FALLS;
	wario_var() = 0;
	show_wario_walk();
	show_dright();
	next_state();
}

void NoPowerUpDemo::approach_block()
{
	if (--enemy().x() >= 0x78)
		return;
	show_b();
	show_wario_attack();
	wario_var() = 0x30;
	next_state();
}

void NoPowerUpDemo::break_block()
{
	if (!attack_paragoom(0x60))
		return;
	show_block_debris(object(5), 0x00, 0x10);
	show_single_solid_block();
	clear_dpad();
	clear_buttons();
	show_wario_attack();
	wario_var() = 0x0e;
	next_state();
}

// Wario bounces back from the block and lands.
void NoPowerUpDemo::bounce_back()
{
	dec_twice_odd(wario().x());
	jump_wario();
	if (wario().y() < 0x40)
		return;
	wario_var() = 0;
	wario().y() = 0x40;
	hide_obj5_debris();
	show_wario_idle();
	timer() = 0x30;
	next_state();
}

void NoPowerUpDemo::walk_to_block()
{
	if (++wario().x() < 0x40)
		return;
	show_b();
	show_wario_attack();
	wario_var() = 0x30;
	next_state();
}

void NoPowerUpDemo::bump_solid_block()
{
	if (!attack_paragoom(0x50))
		return;
	clear_dpad();
	clear_buttons();
	show_wario_attack();
	play_sfx(gb_, SFX_BUMP);
	wario_var() = 0x0e;
	next_state();
}

void NoPowerUpDemo::approach_slide()
{
	if (!walk_wario_to_40())
		return;
	uint8_t &x = enemy().x();
	dec_twice_odd(x);
	if (x >= 0x58)
		return;
	--x;
	if (static_cast<uint8_t>(x - 0x40) >= 0x1c)
		return;
	show_a();
	show_wario_jump();
	next_state();
}

void NoPowerUpDemo::slide_comes()
{
	if (--enemy().x() < 0xe8)
		return;
	show_slide();
	wario_var() = 0;
	show_wario_walk();
	show_dright();
	next_state();
}

void NoPowerUpDemo::approach_slide_again()
{
	if (!walk_wario_to_40())
		return;
	uint8_t &x = enemy().x();
	dec_twice_odd(x);
	if (x >= 0x60)
		return;
	show_a();
	show_wario_jump();
	next_state();
}

// Wario jumps onto the slide and stays on top as it moves.
void NoPowerUpDemo::jump_onto_slide()
{
	jump_wario();
	MenuObject slide = enemy();
	dec_twice_odd(slide.x());
	if (wario().x() < slide.x())
		return;
	wario().x() = slide.x();
	clear_dpad();
	if (wario().y() < 0x20)
		return;
	wario().y() = 0x20;
	wario_var() = 0;
	show_wario_idle();
	clear_buttons();
	timer() = 0x30;
	next_state();
}

void NoPowerUpDemo::roll_to_block()
{
	slide_down();
	if (enemy().x() != 0xd8)
		return;
	show_single_solid_block();
	next_state();
}

void NoPowerUpDemo::bump_while_rolling()
{
	uint8_t &x = enemy().x();
	dec_twice_odd(x);
	if (x >= 0x50)
		return;
	show_wario_bump();
	play_sfx(gb_, SFX_BUMP);
	wario_var() = 0x0e;
	next_state();
}

void NoPowerUpDemo::slide_leaves()
{
	if (--enemy().x() < 0xe8)
		return;
	finish([this] { start(); });
}

} // namespace wl3::action_help
