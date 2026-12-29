// The Grab Gloves demonstration; see demo.hpp.
#include "demo.hpp"
#include "../data/action_help/grab_gloves.hpp"

namespace wl3::action_help {

void GrabGlovesDemo::run()
{
	run_state();
	if (action_help_.blacked_out())
		return;
	MenuObject debris = object(5);
	animate_object(debris);
	load_object_sprite(debris);
	if (!action_help_.frozen()) {
		animate_object(enemy());
		animate_wario(0x05);
		wario().animation_ended() = action_help_.obj_anim_was_reset();
	}
	load_object_sprite(enemy());
	load_wario_sprite();
	MenuObject pillar = object(6);
	animate_object(pillar, pillar.frameset_bank(), false);
	load_object_sprite(pillar);
}

void GrabGlovesDemo::run_state()
{
	switch (action_help_.state()) {
	case 0: init_demo(); break;
	case 1:
		if (timer_done())
			start();
		break;
	case 2: {
		uint8_t &x = enemy().x();
		dec_twice_odd(x);
		if (x < 0x70)
			start_jump();
		break;
	}
	case 3: stomp(); break;
	case 4: bounce_off(); break;
	case 5: wait_then_walk(); break;
	case 6: grab(); break;
	case 7: lift(); break;
	case 8:
		if (!timer_done())
			break;
		show_wario_begin_throw();
		next_state();
		break;
	case 9: flash_b(); break;
	case 10: throw_after_wait(); break;
	case 11: throw_arc(&GrabGlovesDemo::show_paragoom_stun); break;
	case 12: wait_then_walk(); break;
	case 13: grab(); break;
	case 14: lift(); break;
	case 15:
		if (timer_done())
			next_state();
		break;
	case 16: flash_dup(); break;
	case 17: throw_up(); break;
	case 18: high_throw_arc(&GrabGlovesDemo::show_paragoom_stun); break;
	case 19: wait_then_walk(); break;
	case 20: grab(); break;
	case 21: lift(); break;
	case 22: grab_walk(); break;
	case 23:
		if (walk_to_pillar(0x5c))
			next_state();
		break;
	case 24: throw_after_wait(); break;
	case 25: throw_arc(&GrabGlovesDemo::show_paragoom_stun, true); break;
	case 26:
		if (object(5).animation_ended())
			hide_obj5_debris();
		wait_then_walk();
		break;
	case 27: grab(); break;
	case 28: lift(); break;
	case 29: grab_walk(); break;
	case 30:
		if (!walk_to_pillar(0x80))
			break;
		timer() = 0x50;
		next_state();
		break;
	case 31:
		if (!timer_done())
			break;
		show_wario_charge_throw();
		next_state();
		break;
	case 32: charged(); break;
	case 33: charged_throw(&GrabGlovesDemo::show_paragoom_thrown); break;
	case 34: hit_wall(); break;
	case 35: enemy_gone(); break;
	case 36: walk_off([this] { start(); }); break;
	default: impossible(gb_); break;
	}
}

// Wario walks in towards a Para-Goom; a pillar (object 6) comes later.
void GrabGlovesDemo::start()
{
	show_initial_wario_walk();
	show_dright();
	show_paragoom_walk();
	hide_obj5_debris();
	init_object(object(6), 0x40, 0xe8, frames::START, sprites::START.addr, sprites::START.bank, false);
	load_pals_without_water();
	next_state();
}

// Wario lands on the Para-Goom, stunning it.
void GrabGlovesDemo::stomp()
{
	jump_wario();
	dec_twice_odd(enemy().x());
	if (wario_var() < 0x18 || wario().y() < 0x36)
		return;
	clear_dpad();
	clear_buttons();
	play_sfx(gb_, SFX_014);
	wario_var() = 0x0a;
	show_paragoom_stun();
	next_state();
}

// Wario bounces off; the Para-Goom flies up with him and both land.
void GrabGlovesDemo::bounce_off()
{
	MenuObject paragoom = enemy();
	++paragoom.x();
	if (action_help_.counter() & 0x01)
		++paragoom.x();
	uint8_t velocity = jump_velocity(wario_var());
	uint8_t paragoom_y = static_cast<uint8_t>(paragoom.y() + velocity);
	if (paragoom_y < 0x40)
		paragoom.y() = paragoom_y;
	if ((wario().y() += velocity) < 0x40)
		return;
	wario().y() = 0x40;
	paragoom.y() = 0x40;
	wario_var() = 0;
	show_wario_idle();
	timer() = 0x20;
	next_state();
}

void GrabGlovesDemo::grab()
{
	uint8_t &x = enemy().x();
	dec_twice_odd(x);
	if (x >= 0x48)
		return;
	hold(0x05, 0x10);
	show_wario_grab();
	clear_dpad();
	next_state();
}

// Wario lifts the Para-Goom over his head.
void GrabGlovesDemo::lift()
{
	switch (++timer()) {
	case 0x03: hold(0x0c, 0x10); return;
	case 0x06: hold(0x1c, 0x06); return;
	}
	if (!wario().animation_ended())
		return;
	timer() = 0x30;
	show_wario_begin_grab();
	next_state();
}

void GrabGlovesDemo::throw_paragoom()
{
	show_wario_throw();
	show_paragoom_thrown();
	clear_buttons();
	next_state();
}

void GrabGlovesDemo::throw_after_wait()
{
	if (++timer() < 0x30)
		return;
	timer() = 0;
	throw_paragoom();
}

// Up and B: the high throw.
void GrabGlovesDemo::throw_up()
{
	uint8_t t = ++timer();
	if (t == 0x01) {
		show_wario_begin_throw();
		show_b();
		return;
	}
	if (t < 0x30)
		return;
	timer() = 0;
	throw_paragoom();
}

void GrabGlovesDemo::grab_walk()
{
	if (!timer_done())
		return;
	show_wario_grab_walk();
	show_dright();
	next_state();
}

bool GrabGlovesDemo::walk_to_pillar(uint8_t x)
{
	uint8_t &pillar_x = object(6).x();
	dec_twice_odd(pillar_x);
	if (pillar_x >= x)
		return false;
	show_wario_begin_throw();
	clear_dpad();
	show_b();
	return true;
}

} // namespace wl3::action_help
