// What the demonstrations show (common1.asm and common2.asm): the prompts,
// Wario's looks, the enemies and objects, and their sprites; see demo.hpp.
#include "demo.hpp"
#include "pals.hpp"
#include "../data/action_help/helpers.hpp"

namespace wl3::action_help {

// ---------------------------------------------------------------------------
// The shared states

void Demo::init_demo()
{
	animation_.tiles_frame_duration() = 0;
	animation_.tiles_gfx() = 0;
	animation_.tiles_frame_count() = 0;
	animation_.tiles_frame() = 0;
	action_help_.frozen() = 0;
	animation_.animated_tiles_enabled() = 0;
	screen_.scy() = 0x04;
	load_blacked_out_bg_pals(gb_);
	load_ob_pals_4_to_7(gb_);
	clear_dpad();
	clear_buttons();
	timer() = 0x60;
	next_state();
}

void Demo::flash(MenuObject obj, uint16_t off, uint16_t on)
{
	action_help_.frozen() = TRUE;
	if (action_help_.counter() & 0x03)
		return;
	uint8_t t = ++timer();
	if (!(t & 0x01)) {
		obj.set_frameset(off);
		return;
	}
	play_sfx(gb_, SFX_0EC);
	obj.set_frameset(on);
	if (t < 0x07)
		return;
	timer() = 0;
	action_help_.frozen() = 0;
	next_state();
}

// ---------------------------------------------------------------------------
// Wario

void Demo::set_wario_oam(uint16_t oam)
{
	action_help_.wario_oam_ptr() = oam;
}

void Demo::set_wario_oam(uint16_t oam, uint8_t bank)
{
	set_wario_oam(oam);
	action_help_.wario_oam_bank() = bank;
}

void Demo::show_wario(uint16_t sfx, uint8_t gfx_bank, uint16_t gfx, uint16_t frameset, uint16_t oam)
{
	if (sfx)
		play_sfx(gb_, sfx);
	queue_wario_gfx(gfx_bank, gfx);
	wario_frameset(frameset);
	set_wario_oam(oam);
}

void Demo::show_initial_wario_walk()
{
	queue_wario_gfx(rom::WARIO_WALK_GFX.bank, rom::WARIO_WALK_GFX.addr);
	wario().init(0x40, 0x40, frames::INITIAL_WARIO_WALK);
	wario_var() = 0;
	sound_.sfx_timer() = 0;
	set_wario_oam(sprites::INITIAL_WARIO_WALK);
}

void Demo::show_wario_idle()
{
	show_wario(0, rom::WARIO_IDLE_GFX.bank, rom::WARIO_IDLE_GFX.addr, frames::WARIO_IDLE, sprites::WARIO_IDLE.addr);
}

void Demo::show_wario_walk()
{
	show_wario(0, rom::WARIO_WALK_GFX.bank, rom::WARIO_WALK_GFX.addr, frames::INITIAL_WARIO_WALK, sprites::INITIAL_WARIO_WALK);
}

void Demo::show_wario_jump()
{
	show_wario(SFX_JUMP, rom::WARIO_AIRBORNE_GFX.bank, rom::WARIO_AIRBORNE_GFX.addr, frames::WARIO_JUMP, sprites::WARIO_JUMP.addr);
	wario_var() = 0;
}

void Demo::show_wario_jump_left()
{
	show_wario(SFX_JUMP, rom::WARIO_AIRBORNE_GFX.bank, rom::WARIO_AIRBORNE_GFX.addr, frames::WARIO_JUMP_LEFT, sprites::WARIO_JUMP.addr);
	wario_var() = 0;
}

void Demo::show_wario_attack()
{
	queue_wario_gfx(rom::WARIO_ATTACK_GFX.bank, rom::WARIO_ATTACK_GFX.addr);
	sound_.sfx_timer() = 0;
	bool garlic = action_help_.power_up() >= GARLIC;
	wario_frameset(garlic ? frames::WARIO_ATTACK_GARLIC : frames::WARIO_ATTACK_NOT_GARLIC);
	set_wario_oam(sprites::WARIO_ATTACK);
}

void Demo::show_wario_smash_attack()
{
	bool super = action_help_.power_up() >= SUPER_JUMP_SLAM_OVERALLS;
	wario_frameset(super ? frames::WARIO_SMASH_ATTACK_SUPER : frames::WARIO_SMASH_ATTACK_NOT_SUPER);
	wario_var() = 0x18;
}

void Demo::show_wario_ground_pound()
{
	play_sfx(gb_, SFX_GROUND_POUND);
	wario_frameset(frames::WARIO_GROUND_POUND);
}

void Demo::show_wario_ground_shake()
{
	play_sfx(gb_, SFX_GROUND_SHAKE);
	wario_frameset(frames::WARIO_GROUND_SHAKE);
}

void Demo::show_wario_land()
{
	play_sfx(gb_, SFX_LAND);
	wario_frameset(frames::WARIO_LAND);
}

void Demo::show_wario_swim()
{
	show_wario(SFX_SPLASH, rom::WARIO_SWIM_GFX.bank, rom::WARIO_SWIM_GFX.addr, frames::WARIO_SWIM, sprites::WARIO_SWIM);
}

void Demo::show_wario_submerge()
{
	wario_frameset(frames::WARIO_SUBMERGE);
	sound_.sfx_timer() = 0;
}

void Demo::show_wario_underwater_thrust()
{
	wario_frameset(frames::WARIO_UNDERWATER_THRUST);
	sound_.sfx_timer() = 0;
}

void Demo::show_wario_grab()
{
	show_wario(SFX_GRAB, rom::WARIO_THROW_GFX.bank, rom::WARIO_THROW_GFX.addr, frames::WARIO_GRAB, sprites::WARIO_GRAB);
}

void Demo::show_wario_slow_grab()
{
	show_wario(SFX_GRAB, rom::WARIO_THROW_GFX.bank, rom::WARIO_THROW_GFX.addr, frames::WARIO_SLOW_GRAB, sprites::WARIO_GRAB);
}

void Demo::show_wario_begin_grab()
{
	show_wario(0, rom::WARIO_WALK_GFX.bank, rom::WARIO_WALK_GFX.addr, frames::WARIO_BEGIN_GRAB, sprites::INITIAL_WARIO_WALK);
}

void Demo::show_wario_begin_throw()
{
	show_wario(SFX_02C, rom::WARIO_THROW_GFX.bank, rom::WARIO_THROW_GFX.addr, frames::WARIO_BEGIN_THROW, sprites::WARIO_GRAB);
}

void Demo::show_wario_bump()
{
	show_wario(SFX_BUMP, rom::WARIO_AIRBORNE_GFX.bank, rom::WARIO_AIRBORNE_GFX.addr, frames::WARIO_BUMP, sprites::WARIO_JUMP.addr);
}

void Demo::show_wario_slide()
{
	show_wario(0, rom::WARIO_SLIDE_GFX.bank, rom::WARIO_SLIDE_GFX.addr, frames::WARIO_SLIDE, sprites::WARIO_SLIDE);
}

void Demo::show_wario_charge_throw()
{
	wario_frameset(frames::WARIO_CHARGE_THROW);
	sound_.sfx_timer() = 0;
}

// ---------------------------------------------------------------------------
// The enemies and objects

void Demo::show_paragoom_walk()
{
	init_object(enemy(), 0x40, 0xe8, frames::PARAGOOM_WALK, sprites::PARAGOOM_WALK.addr, sprites::PARAGOOM_WALK.bank);
}

void Demo::show_count_richtertoff_idle()
{
	init_object(enemy(), 0x40, 0xe8, frames::COUNT_RICHTERTOFF_IDLE, sprites::PARAGOOM_WALK.addr, sprites::PARAGOOM_WALK.bank, false);
}

void Demo::show_enemy_vanish(MenuObject obj)
{
	obj.set_frameset(frames::ENEMY_VANISH);
	obj.oam_data() = sprites::ENEMY_VANISH.addr;
	obj.frameset_bank() = sprites::ENEMY_VANISH.bank;
	play_sfx(gb_, SFX_VANISH);
}

void Demo::show_vertical_block_pair()
{
	init_object(enemy(), 0x40, 0xe8, frames::VERTICAL_BLOCK_PAIR, sprites::VERTICAL_BLOCK_PAIR.addr, sprites::VERTICAL_BLOCK_PAIR.bank, false);
}

void Demo::show_slide()
{
	init_object(enemy(), 0x40, 0xd8, frames::SLIDE, sprites::VERTICAL_BLOCK_PAIR.addr, sprites::VERTICAL_BLOCK_PAIR.bank, false);
}

void Demo::show_overhead_pillar()
{
	init_object(object(6), 0x20, 0xe8, frames::OVERHEAD_PILLAR, sprites::VERTICAL_BLOCK_PAIR.addr, sprites::VERTICAL_BLOCK_PAIR.bank, false);
}

void Demo::hide_block_debris(MenuObject obj)
{
	init_object(obj, 0xa0, 0xe8, frames::HIDE_BLOCK_DEBRIS, sprites::VERTICAL_BLOCK_PAIR.addr, sprites::VERTICAL_BLOCK_PAIR.bank);
}

void Demo::show_block_debris(MenuObject obj, uint8_t y, uint8_t x)
{
	play_sfx(gb_, SFX_BLOCK_BREAK);
	// each read just before its write: obj may be object 4 itself
	obj.y() = static_cast<uint8_t>(enemy().y() - y);
	obj.x() = static_cast<uint8_t>(enemy().x() - x);
	init_object(obj, obj.y(), obj.x(), frames::BLOCK_DEBRIS, sprites::ENEMY_VANISH.addr, sprites::ENEMY_VANISH.bank);
}

// ---------------------------------------------------------------------------
// Sprites

void Demo::load_object_sprite(MenuObject obj)
{
	obj.set_cur_sprite();
	uint16_t oam = obj.oam_data();
	uint8_t bank = obj.frameset_bank();
	game_.temp_bank() = bank;
	home::load_sprite(gb_, RomPtr(gb_, bank, oam));
}

void Demo::load_wario_sprite()
{
	wario().set_cur_sprite();
	home::load_sprite(gb_, RomPtr(gb_, 0x05,
			static_cast<uint16_t>(action_help_.wario_oam_ptr())));
}

void SpecialDemo::load_wario_sprite_from_bank()
{
	wario().set_cur_sprite();
	auto oam = static_cast<uint16_t>(action_help_.wario_oam_ptr());
	uint8_t bank = action_help_.wario_oam_bank();
	game_.temp_bank() = bank;
	home::load_sprite(gb_, RomPtr(gb_, bank, oam));
}

// ---------------------------------------------------------------------------
// The transformations' (common2.asm)




void SpecialDemo::show_wario_idle2()
{
	queue_wario_gfx(rom::WARIO_IDLE_GFX.bank, rom::WARIO_IDLE_GFX.addr);
	wario_frameset(frames::WARIO_IDLE);
	set_wario_oam(sprites::WARIO_IDLE.addr, sprites::WARIO_IDLE.bank);
}

void SpecialDemo::show_wario_walk2()
{
	queue_wario_gfx(rom::WARIO_WALK_GFX.bank, rom::WARIO_WALK_GFX.addr);
	wario_frameset(frames::INITIAL_WARIO_WALK);
	set_wario_oam(sprites::INITIAL_WARIO_WALK);
}

void SpecialDemo::show_wario_from(uint8_t gfx_bank, uint16_t gfx, uint16_t frameset, uint16_t oam, uint8_t oam_bank)
{
	queue_wario_gfx(gfx_bank, gfx);
	wario_frameset(frameset);
	wario_var() = 0;
	set_wario_oam(oam, oam_bank);
}

void SpecialDemo::show_wario_jump2()
{
	show_wario_from(rom::WARIO_AIRBORNE_GFX.bank, rom::WARIO_AIRBORNE_GFX.addr, frames::WARIO_JUMP, sprites::WARIO_JUMP.addr, sprites::WARIO_JUMP.bank);
}

void SpecialDemo::show_wario_hang_stopped()
{
	show_wario_from(rom::WARIO_HANG_GFX.bank, rom::WARIO_HANG_GFX.addr, frames::WARIO_HANG_STOPPED, sprites::WARIO_HANG_STOPPED.addr, sprites::WARIO_HANG_STOPPED.bank);
}

void SpecialDemo::show_wario_hang_rail_right()
{
	show_wario_from(rom::WARIO_HANG_GFX.bank, rom::WARIO_HANG_GFX.addr, frames::WARIO_HANG_RAIL_RIGHT, sprites::WARIO_HANG_STOPPED.addr, sprites::WARIO_HANG_STOPPED.bank);
}

void SpecialDemo::show_wario_bat_transform()
{
	queue_wario_gfx(rom::WARIO_BAT_GFX.bank, rom::WARIO_BAT_GFX.addr);
	wario_frameset(frames::WARIO_BAT_TRANSFORM);
	set_wario_oam(sprites::WARIO_BAT_TRANSFORM);
}

void SpecialDemo::show_wario_bat(uint16_t frameset)
{
	sound_.sfx_timer() = 0;
	wario_frameset(frameset);
}

void SpecialDemo::show_wario_vampire_transform()
{
	play_sfx(gb_, SFX_045);
	wario_frameset(frames::WARIO_VAMPIRE_TRANSFORM);
}

void SpecialDemo::show_owl_fly_up()
{
	uint8_t y = static_cast<uint8_t>(wario().y() - 0x20);
	uint8_t x = static_cast<uint8_t>(wario().x() - 0x08);
	init_object(enemy(), y, x, frames::OWL_FLY_UP, sprites::OWL_FLY_UP.addr, sprites::OWL_FLY_UP.bank);
}

} // namespace wl3::action_help
