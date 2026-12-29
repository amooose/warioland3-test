// The High Jump Boots demonstration; see demo.hpp.
#include "demo.hpp"
#include "../data/action_help/high_jump_boots.hpp"

namespace wl3::action_help {

void HighJumpBootsDemo::run()
{
	run_state();
	if (action_help_.blacked_out())
		return;
	MenuObject block = object(5);
	if (!action_help_.frozen()) {
		animate_object(block);
		animate_object(enemy());
		animate_wario(0x05);
		wario().animation_ended() = action_help_.obj_anim_was_reset();
	}
	load_object_sprite(block);
	load_object_sprite(enemy());
	load_wario_sprite();
}

uint8_t HighJumpBootsDemo::jump_by(uint16_t table, Step step)
{
	uint8_t &var = wario_var();
	uint8_t index;
	if (step == Step::Current) {
		index = var;
		++var;
	} else {
		++var;
		if (step == Step::NextCapped && var >= 0x28)
			var = 0x27;
		index = var;
	}
	wario().y() += mem_[static_cast<uint16_t>(table + index)];
	return wario().y();
}

void HighJumpBootsDemo::run_state()
{
	switch (action_help_.state()) {
	case 0: init_demo(); break;
	case 1:
		if (timer_done())
			start();
		break;
	case 2:
		if (--object(5).x() >= 0x58)
			break;
		show_wario_idle();
		next_state();
		break;
	case 3: flash_dup(); break;
	case 4:
		if (++timer() < 0x30)
			break;
		timer() = 0;
		start_jump();
		break;
	case 5: rise(); break;
	case 6: high_jump_up(); break;
	case 7:
		if (!timer_done())
			break;
		show_dright();
		show_wario_jump();
		wario_var() = 0x18;
		next_state();
		break;
	case 8: jump_down(); break;
	case 9:
		if (--enemy().x() >= 0x68)
			break;
		start_jump();
		break;
	case 10: jump_on_paragoom(); break;
	case 11: bounce_back(); break;
	case 12: jump_on_block(); break;
	case 13: jump_smash(); break;
	case 14: smash_paragoom(); break;
	case 15: bounce_up(); break;
	case 16: bounce_on(); break;
	case 17: fall(); break;
	case 18:
		if (timer_done())
			start_jump();
		break;
	case 19: land_after_jump(); break;
	case 20:
		if (!wario().animation_ended())
			break;
		show_dright();
		show_wario_jump();
		next_state();
		break;
	case 21:
		--object(5).x();
		jump_by(rom::JUMP_VEL_TABLE_HIGH_JUMP, Step::Next);
		if (wario_var() < 0x18)
			break;
		clear_buttons();
		next_state();
		break;
	case 22: high_jump_up(); break;
	case 23:
		if (!timer_done())
			break;
		show_a();
		show_dright();
		show_wario_jump();
		next_state();
		break;
	case 24: jump_off(); break;
	default: impossible(gb_); break;
	}
}

// Wario walks in; a tall block comes in.
void HighJumpBootsDemo::start()
{
	show_initial_wario_walk();
	show_dright();
	show_paragoom_walk();
	init_object(object(5), 0x40, 0xe8, frames::START, sprites::START.addr, sprites::START.bank, false);
	load_pals_without_water();
	next_state();
}

void HighJumpBootsDemo::rise()
{
	--object(5).x();
	jump_by(rom::JUMP_VEL_TABLE_HIGH_JUMP, Step::Next);
	if (wario_var() < 0x18)
		return;
	clear_buttons();
	wario_var() = 0x18;
	next_state();
}

void HighJumpBootsDemo::high_jump_up()
{
	object(5).x() -= 2;
	if (jump_by(rom::JUMP_VEL_TABLE_HIGH_JUMP, Step::Current) < 0x10)
		return;
	land_on_top(false);
}

// on top of the block, at y $10
void HighJumpBootsDemo::land_on_top(bool dright)
{
	wario().y() = 0x10;
	if (dright)
		show_dright();
	else
		clear_dpad();
	show_wario_idle();
	wario_var() = 0;
	timer() = 0x30;
	next_state();
}

void HighJumpBootsDemo::jump_down()
{
	--object(5).x();
	if (jump_by(rom::JUMP_VEL_TABLE_HIGH_JUMP, Step::NextCapped) < 0x40)
		return;
	wario().y() = 0x40;
	clear_dpad();
	show_wario_idle();
	wario_var() = 0;
	next_state();
}

void HighJumpBootsDemo::jump_on_paragoom()
{
	--enemy().x();
	jump_by(rom::JUMP_VEL_TABLE_NORMAL.addr, Step::Next);
	if (wario_var() < 0x18 || wario().y() < 0x34)
		return;
	show_dleft();
	show_paragoom_stun();
	show_wario_jump_left();
	wario_var() = 0;
	next_state();
}

void HighJumpBootsDemo::bounce_back()
{
	uint8_t &block_x = object(5).x();
	if (block_x < 0x3c) {
		++block_x;
		++enemy().x();
	}
	jump_by(rom::JUMP_VEL_TABLE_NORMAL.addr, Step::Next);
	if (wario_var() < 0x18)
		return;
	clear_buttons();
	wario_var() = 0x18;
	next_state();
}

void HighJumpBootsDemo::jump_on_block()
{
	if (jump_by(rom::JUMP_VEL_TABLE_NORMAL.addr, Step::Next) < 0x10)
		return;
	land_on_top(true);
}

void HighJumpBootsDemo::jump_smash()
{
	clear_dpad();
	if (!timer_done())
		return;
	show_a();
	show_dright_and_ddown();
	show_wario_jump();
	show_wario_smash_attack();
	wario_var() = 0x18;
	next_state();
}

void HighJumpBootsDemo::smash_paragoom()
{
	--enemy().x();
	--object(5).x();
	if (jump_by(rom::JUMP_VEL_TABLE_NORMAL.addr, Step::NextCapped) < 0x34)
		return;
	wario().y() = 0x30;
	show_dleft();
	show_obj4_enemy_vanish();
	show_wario_jump_left();
	wario_var() = 0;
	next_state();
}

void HighJumpBootsDemo::bounce_up()
{
	++enemy().x();
	++object(5).x();
	jump_by(rom::JUMP_VEL_TABLE_NORMAL.addr, Step::Next);
	if (wario_var() < 0x18)
		return;
	clear_buttons();
	wario_var() = 0x18;
	next_state();
}

void HighJumpBootsDemo::bounce_on()
{
	enemy().x() += 2;
	object(5).x() += 2;
	if (jump_by(rom::JUMP_VEL_TABLE_NORMAL.addr, Step::Next) < 0x10)
		return;
	wario().y() = 0x10;
	wario_var() = 0x0e;
	next_state();
}

void HighJumpBootsDemo::fall()
{
	if (object(4).animation_ended()) {
		hide_block_debris(object(4));
	}
	++object(5).x();
	if (jump_by(rom::JUMP_VEL_TABLE_NORMAL.addr, Step::NextCapped) < 0x40)
		return;
	wario().y() = 0x40;
	clear_dpad();
	show_wario_idle();
	wario_var() = 0;
	timer() = 0x30;
	next_state();
}

void HighJumpBootsDemo::land_after_jump()
{
	jump_wario();
	if (wario_var() == 0x18) {
		clear_buttons();
		return;
	}
	if (wario_var() < 0x18 || wario().y() < 0x40)
		return;
	show_a();
	wario_var() = 0;
	show_wario_land();
	next_state();
}

void HighJumpBootsDemo::jump_off()
{
	object(5).x() -= 2;
	uint8_t y = jump_by(rom::JUMP_VEL_TABLE_NORMAL.addr, Step::NextCapped);
	if (static_cast<uint8_t>(y + 0x20) < 0x60)
		return;
	wario().y() = 0x40;
	finish([this] { start(); });
}

} // namespace wl3::action_help
