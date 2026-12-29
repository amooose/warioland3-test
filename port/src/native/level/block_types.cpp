// What each kind of block does (block_functions.asm). See block_types.hpp.
#include "block_types.hpp"
#include "wario/transitions.hpp"
#include "object.hpp"
#include "../home/sprites.hpp"
#include "../home/wario.hpp"
#include "../data/level/block_types.hpp"

namespace wl3::level {

BlockTypes::Touch BlockTypes::touch()
{
	wario_.is_in_water_or_sand() = FALSE;
	map_sram(blocks_state_.block_ptr_bank());
	const uint8_t block = mem_[blocks_state_.block_pointer()];
	return touch_as(blocks_state_.block_function(static_cast<uint8_t>(block & 0x7f)));
}

BlockTypes::Touch BlockTypes::touch_as(uint16_t address)
{
	const Kind *kind = find(address);
	if (!kind) {
		// The levels' tables have none: only a fuzzed one, or a code patch
		impossible(gb_);
		return FREE;
	}
	if (kind->replacement != KEEP)
		replacement_ = static_cast<uint8_t>(kind->replacement);
	return kind->touch(*this);
}

// ---- Free and solid ----

// How every touch but fire ends
BlockTypes::Touch BlockTypes::free(uint8_t kind)
{
	map_sram(0);
	blocks_state_.block_func_break_flag() = FALSE;
	blocks_state_.block_func_special_collision() = 0;
	blocks_state_.unused_c18d() = kind;
	return kind;
}

// Moves the position up to the block's top. On a slope he walks through
// the side of the block at its end.
BlockTypes::Touch BlockTypes::solid()
{
	if (wario() && wario_.slope_interaction() && at(FRONT))
		return free();
	blocks_state_.pos_y().lo() &= 0xf0;
	return free(SOLID);
}

BlockTypes::Touch BlockTypes::floor()
{
	wario_.touched_floor() = TRUE;
	if (!at(FEET | FEET_SIDE)) {
		if (at(HEAD_SIDE | FRONT | HEAD | BODY) || in_block(blocks_state_.pos_y()) >= 5)
			return free();
	}
	if (wario()) {
		const uint8_t state = wario_.state();
		if (state == WST_ZOMBIE_LANDING || state == WST_ZOMBIE_SLIPPING_THROUGH_FLOOR)
			return free();
	}
	return solid();
}

BlockTypes::Touch BlockTypes::floor_for_objects()
{
	if (wario())
		return free();
	wario_.touched_floor() = TRUE;
	if (at(FEET | FEET_SIDE))
		return solid();
	if (at(HEAD_SIDE | FRONT | HEAD | BODY) || in_block(blocks_state_.pos_y()) >= 5)
		return free();
	return solid();
}

BlockTypes::Touch BlockTypes::slippery(Touch (BlockTypes::*ground)())
{
	if (wario() && at(FEET))
		wario_.is_on_slippery_ground() = TRUE;
	return (this->*ground)();
}

BlockTypes::Touch BlockTypes::small_gap()
{
	return !wario() || become() == TRANSFORMATION_FLAT_WARIO ? free() : solid();
}

// ---- Slopes ----

void BlockTypes::set_slope(uint8_t slope)
{
	(wario() ? wario_.slope_interaction() : object_.slope_interaction()) = ON_SLOPE | slope;
}

void BlockTypes::put_on_slope(uint8_t height)
{
	blocks_state_.pos_y() = static_cast<uint16_t>((blocks_state_.pos_y() & 0xfff0) + height);
}

BlockTypes::Touch BlockTypes::on_slope(Rise rise)
{
	const uint8_t x = in_block(blocks_state_.pos_x());
	if (rise == RISES_RIGHT) {
		put_on_slope(static_cast<uint8_t>(0x10 - x));
		if (at(FEET | LANDING))
			set_slope(RIGHT_SLOPE);
	} else if (at(FEET | LANDING)) {
		put_on_slope(static_cast<uint8_t>(x + 2));
		set_slope(LEFT_SLOPE);
	}
	return free(SLOPED);
}

BlockTypes::Touch BlockTypes::slope(Rise rise)
{
	if (!at(FEET | LANDING))
		return free();
	if (at(LANDING)) {
		const uint16_t x = in_block(blocks_state_.pos_x()), y = in_block(blocks_state_.pos_y());
		if (rise == RISES_RIGHT ? x + y < 0x10 : x >= y)
			return free(); // still over it
	}
	return on_slope(rise);
}

BlockTypes::Touch BlockTypes::above_slope(Rise rise)
{
	if (!at(FEET))
		return free();
	blocks_state_.pos_y() = static_cast<uint16_t>(blocks_state_.pos_y() + 0x10);
	return on_slope(rise);
}

BlockTypes::Touch BlockTypes::below_slope(Rise rise)
{
	if (wario() && wario_.state() == WST_ATTACKING_AIRBORNE)
		return solid();
	if (!at(FEET | LANDING))
		return free();
	blocks_state_.pos_y() = static_cast<uint16_t>(blocks_state_.pos_y() - 0x10);
	return on_slope(rise);
}

// ---- What he's in ----

BlockTypes::Touch BlockTypes::in(Byte var, uint8_t value)
{
	wario_.is_in_water_or_sand() = TRUE;
	if (wario_in())
		var = value;
	return free();
}

BlockTypes::Touch BlockTypes::water() { return in(blocks_state_.water_interaction(), SUBMERSIBLE_WATER); }

BlockTypes::Touch BlockTypes::current(uint8_t direction)
{
	if (at(BODY))
		blocks_state_.water_current() = direction;
	return water();
}

// Landing, he floats on it
BlockTypes::Touch BlockTypes::water_surface()
{
	if (at(LANDING))
		return floor();
	if ((blocks_state_.pos_y().lo() & 0x0e) || !at(FEET | FEET_SIDE))
		return water();
	wario_.is_in_water_or_sand() = TRUE;
	return solid();
}

BlockTypes::Touch BlockTypes::fence()
{
	if (wario_in())
		wario_.is_near_fence() = TRUE;
	return free();
}

BlockTypes::Touch BlockTypes::air_current()
{
	if (!wario_in() || wario_.invincible_counter())
		return free();
	wario_.is_in_air_current() = TRUE;
	if (become())
		return free();
	wario_.transformation() = TRANSFORMATION_FAN;
	wario_.touch_state() = TOUCH_BUMP;
	wario_.sting_touch_state() = TOUCH_VULNERABLE;
	wario_.spike_reaction() = 1;
	wario::go(gb_, wario::RIDE_FAN);
	return free();
}

BlockTypes::Touch BlockTypes::ladder()
{
	if (wario_in())
		wario_.ladder_interaction() = LADDER_COLLISION;
	return free();
}

BlockTypes::Touch BlockTypes::ladder_to_room(uint8_t transition)
{
	if (wario_in()) {
		wario_.ladder_interaction() = LADDER_COLLISION;
		room_.transition_param() = transition;
	}
	return free();
}

BlockTypes::Touch BlockTypes::on_ladder_top()
{
	if (!at(BODY))
		return floor();
	wario_.ladder_interaction() = LADDER_UNDERNEATH;
	return free();
}

// ---- What hurts or changes him ----

BlockTypes::Touch BlockTypes::spike(Touch (BlockTypes::*block)())
{
	const uint8_t state = wario_.state();
	if (!wario() || wario_.invincible_counter() || wario_.spike_reaction() == 2 || state == WST_STUNG || state == WST_STUNG_RECOVERY)
		return (this->*block)();
	wario_.direction() = wario_.direction() ? DIRECTION_LEFT : DIRECTION_RIGHT;
	if (!wario_.spike_reaction())
		wario::go(gb_, wario::GET_STUNG);
	else if (wario_.spike_reaction() == 1)
		wario::go(gb_, wario::RECOVER_STUNG);
	return (this->*block)();
}

BlockTypes::Touch BlockTypes::water_spike()
{
	if (wario() && !wario_.invincible_counter() && wario_.state() != WST_WATER_STUNG)
		wario::go(gb_, wario::GET_STUNG_IN_WATER);
	return water();
}

// From the side or above
BlockTypes::Touch BlockTypes::fire()
{
	if (!wario() || at(FEET | LANDING | FEET_SIDE | LANDING_SIDE) || wario_.invincible_counter()
		|| (become() & (1 << TRANSFORMATIONF_PERSISTENT_F)))
		return free();
	wario_.transformation() = TRANSFORMATION_HOT_WARIO;
	wario_.transformation_progress() = 1;
	wario_.touch_state() = TOUCH_BUMP;
	wario_.sting_touch_state() = TOUCH_BUMP;
	wario_.spike_reaction() = 2;
	wario_.transformation_duration() = HOT_WARIO_DURATION;
	home::update_level_music(gb_);
	wario::go(gb_, wario::CATCH_FIRE_AFRESH);
	return static_cast<uint8_t>(HOT_WARIO_DURATION); // (the asm leaves it in a, which stops him)
}

BlockTypes::Touch BlockTypes::light()
{
	if (wario() && become() == TRANSFORMATION_ZOMBIE_WARIO)
		wario::go(gb_, wario::ZOMBIE_RECOVERS);
	else if (wario() && become() == TRANSFORMATION_VAMPIRE_WARIO)
		home::recover_from_transformation(gb_, false);
	return free();
}

BlockTypes::Touch BlockTypes::invisibility_ends()
{
	if (wario() && become() == TRANSFORMATION_INVISIBLE_WARIO)
		home::recover_from_transformation(gb_, false);
	return free();
}

// He's pushed out of it, on the side he's nearer
BlockTypes::Touch BlockTypes::vampire_wall()
{
	if (!wario() || become() != TRANSFORMATION_VAMPIRE_WARIO)
		return free();
	if (at(BODY)) {
		const uint16_t left = wario_.x() & 0xfff0;
		if (in_block(wario_.x()) < 8)
			wario_.x() = static_cast<uint16_t>(left - wario_.collision_box_right());
		else
			wario_.x() = static_cast<uint16_t>(left + static_cast<uint8_t>(0x10 - wario_.collision_box_left()));
	}
	return solid();
}

// ---- Ways out ----

// His idle graphics, for a way out he goes into the screen by
void BlockTypes::stand_facing_away(uint16_t frameset)
{
	vblank_.dma_source_bank() = rom::WARIO_IDLE_GFX.bank;
	vblank_.dma_source_ptr() = rom::WARIO_IDLE_GFX.addr;
	home::load_wario_gfx(gb_);
	wario_.oam_bank() = sprites::STAND_FACING_AWAY.bank;
	wario_.oam_ptr() = sprites::STAND_FACING_AWAY.addr;
	wario_.frameset_ptr() = frameset;
	home::update_wario_animation(gb_, sprites::STAND_FACING_AWAY_2);
}

BlockTypes::Touch BlockTypes::enter_pipe(bool down)
{
	room_.transition_param() = ROOMTRANSITION_PIPE | ROOMTRANSITIONF_RELOAD_OBJECTS | ROOMTRANSITIONF_DELAY;
	play_sfx(gb_, SFX_PIPE_ENTER);
	wario_.state() = down ? WST_PIPE_GOING_DOWN : WST_PIPE_GOING_UP;
	zero(wario_.frame_duration(), wario_.animation_frame(), wario_.state_counter(), wario_.state_cycles(),
		wario_.grab_state(), wario_.attack_counter(), wario_.jump_vel_index(), wario_.jump_vel_table(), wario_.is_crouching());
	if (down)
		wario_.is_smash_attacking() = FALSE;
	stand_facing_away(frames::PIPE);
	return solid();
}

BlockTypes::Touch BlockTypes::use_pipe(bool down, bool left_half)
{
	const uint8_t state = wario_.state();
	const bool ready = down ? state == WST_IDLING || state == WST_GRAB_IDLING
				: state == WST_AIRBORNE || state == WST_GRAB_AIRBORNE;
	if (!wario() || !ready || !at(down ? FEET : HEAD) || !(input_.down() & (down ? PAD_DOWN : PAD_UP)))
		return solid();
	// To its middle. (Only the left half carries into the high byte.)
	const auto x = static_cast<uint16_t>((wario_.x() & 0xfff0) + (left_half ? 0x18 : 0x08));
	wario_.x() = x;
	return enter_pipe(down);
}

BlockTypes::Touch BlockTypes::down_pipe(bool left_half) { return use_pipe(true, left_half); }
BlockTypes::Touch BlockTypes::up_pipe(bool left_half) { return use_pipe(false, left_half); }

BlockTypes::Touch BlockTypes::enter_door()
{
	wario_.x().lo() = static_cast<uint8_t>((wario_.x().lo() & 0xf0) + 8);
	play_sfx(gb_, SFX_0E6);
	wario_.state() = WST_ENTERING_DOOR;
	zero(sound_.sfx_loop_counter(), wario_.state_counter(), wario_.grab_state(), wario_.attack_counter(),
		wario_.jump_vel_index(), wario_.jump_vel_table(), wario_.is_crouching(), wario_.frame_duration(),
		wario_.animation_frame());
	stand_facing_away(wario_.direction() ? frames::DOOR_DIRECTION : frames::DOOR_NOT_DIRECTION);
	return free();
}

BlockTypes::Touch BlockTypes::door(uint8_t transition, bool even_slipping)
{
	const uint8_t state = wario_.state();
	const bool standing = state == WST_IDLING || state == WST_GRAB_IDLING || (even_slipping && state == WST_SLIPPING);
	if (!wario_in() || !pressed_up() || !standing)
		return free();
	room_.transition_param() = transition;
	return enter_door();
}

BlockTypes::Touch BlockTypes::underwater_door(uint8_t transition)
{
	if (!wario_in() || (become() && become() != TRANSFORMATION_INVISIBLE_WARIO))
		return water();
	blocks_state_.water_interaction() = SUBMERSIBLE_WATER;
	return swimming_exit(transition);
}

BlockTypes::Touch BlockTypes::swimming_exit(uint8_t transition)
{
	if (wario_in() && pressed_up() && (!become() || become() == TRANSFORMATION_INVISIBLE_WARIO))
		room_.transition_param() = transition;
	return free();
}

// Out of the level
BlockTypes::Touch BlockTypes::treasure_door()
{
	const uint8_t state = wario_.state();
	if (wario() && pressed_up() && !become()
		&& (state == WST_IDLING || state == WST_SLIPPING || state == WST_GRAB_IDLING)) {
		wario_.grab_state() = 0;
		progress_.level_end_screen() = LVLEND_NO_TREASURE;
	}
	return free();
}

BlockTypes::Touch BlockTypes::way_out(uint8_t transition, Touch (BlockTypes::*block)())
{
	if (wario_in())
		room_.transition_param() = transition;
	return (this->*block)();
}

// ---- Breaking ----

// Debris there, and a coin 1 time in 4 (not again for a while), or a
// colour coin. (The position and the current object are kept.)
void BlockTypes::spill(uint16_t block, bool colour_coin)
{
	const uint16_t y = blocks_state_.pos_y(), x = blocks_state_.pos_x();
	blocks_state_.y_pos_hi_backup() = static_cast<uint8_t>(y >> 8);
	blocks_state_.y_pos_lo_backup() = static_cast<uint8_t>(y);
	blocks_state_.x_pos_hi_backup() = static_cast<uint8_t>(x >> 8);
	blocks_state_.x_pos_lo_backup() = static_cast<uint8_t>(x);

	create_particle_in_block(gb_, block, PARTICLE_DEBRIS);
	if (colour_coin || (!(random_byte(gb_) & 3) && !room_.coin_cooldown())) {
		if (!colour_coin)
			room_.coin_cooldown() = COIN_COOLDOWN;
		home::copy(gb_, &object_.map_spot_lo(), &object_.backup(), OBJ_ID - OBJ_UNK_01);
		object_.map_spot_lo() = 0;
		object_.map_spot_hi() = 0;
		object_.y() = blocks_state_.pos_y();
		object_.x() = blocks_state_.pos_x();
		create_object_from_cur_obj_pos(gb_, colour_coin ? rom::OBJ_PARAMS_COLOUR_COIN : rom::OBJ_PARAMS_COIN);
		home::copy(gb_, &object_.backup(), &object_.map_spot_lo(), OBJ_ID - OBJ_UNK_01);
	}

	blocks_state_.pos_y() = y;
	blocks_state_.pos_x() = x;
}

// Puts the replacement in the map (an object there stays), and gives its
// place
uint16_t BlockTypes::replace()
{
	const uint16_t at = blocks_state_.block_pointer();
	mem_[at] = (mem_[at] & BLOCK_HAS_OBJECT) | replacement_;
	home::queue_block_update(gb_, at);
	return at;
}

BlockTypes::Touch BlockTypes::break_free()
{
	replace_and_spill();
	return free();
}

// Rolling, he goes on through it
BlockTypes::Touch BlockTypes::break_and_stop()
{
	replace_and_spill();
	return wario_.is_rolling() ? free() : solid();
}

BlockTypes::Touch BlockTypes::break_by_object()
{
	if (object_.flags() & OBJFLAG_ON_SCREEN) {
		replace_and_spill();
		return free();
	}
	const uint16_t at = blocks_state_.block_pointer();
	mem_[at] = (mem_[at] & BLOCK_HAS_OBJECT) | replacement_;
	play_sfx(gb_, SFX_BLOCK_BREAK);
	return free();
}

// Whether he goes on through what he broke
BlockTypes::Touch BlockTypes::stop_unless_strong()
{
	if (wario_.is_rolling() || become() == TRANSFORMATION_FAT_WARIO)
		return free();
	const uint8_t takes = wario_.is_smash_attacking() ? SUPER_JUMP_SLAM_OVERALLS : GARLIC;
	return progress_.power_up_level() < takes ? solid() : free();
}

// ---- What breaks ----

BlockTypes::Touch BlockTypes::toggle_switch()
{
	if (wario() && at(HEAD_SIDE | HEAD)) {
		const uint16_t block = blocks_state_.block_pointer();
		bosses_.switch_state() = mem_[block];
		mem_[block] = bosses_.switch_state() ^ 8;
		home::queue_block_update(gb_, block);
		bosses_.switch_state_updated() ^= 1;
		play_sfx(gb_, SFX_SWITCH);
		home::do_ground_shake(gb_, 16);
	}
	return solid();
}

// With an attack or a roll from the side, a head smash (with the helmet),
// or a landing (that he only checks for when he's smash attacking)
bool BlockTypes::breaks_cracked() const
{
	if (at(FRONT))
		return attacks_side();
	if (at(HEAD | HEAD_SIDE))
		return smashes_head();
	return at(LANDING | LANDING_SIDE);
}

// The same with garlic, and the overalls to land. Fat Wario always lands
// through it. rolls_through: a roll doesn't take the overalls.
bool BlockTypes::breaks_strong(bool rolls_through) const
{
	const bool lands = at(LANDING | LANDING_SIDE), overalls = progress_.power_up_level() >= SUPER_JUMP_SLAM_OVERALLS;
	if (become() == TRANSFORMATION_FAT_WARIO)
		return lands;
	if (progress_.power_up_level() < GARLIC)
		return false;
	if (at(FRONT))
		return wario_.attack_counter() || (wario_.is_rolling() && (rolls_through || overalls));
	if (at(HEAD | HEAD_SIDE))
		return smashes_head();
	return lands && overalls;
}

BlockTypes::Touch BlockTypes::break_cracked(bool colour_coin)
{
	if (!blocks_state_.block_func_break_flag() || !breaks_cracked())
		return solid();
	spill(replace(), colour_coin);
	return stop_unless_strong();
}

BlockTypes::Touch BlockTypes::cracked()
{
	if (robo_mouse_breaks())
		return break_by_object();
	return robo_mouse_passes() ? free() : break_cracked(false);
}

BlockTypes::Touch BlockTypes::cracked_with_coin() { return break_cracked(true); }

BlockTypes::Touch BlockTypes::strong()
{
	if (robo_mouse_breaks())
		return break_by_object();
	if (robo_mouse_passes())
		return free();
	return blocks_state_.block_func_break_flag() && breaks_strong(true) ? break_and_stop() : solid();
}

BlockTypes::Touch BlockTypes::doughnut()
{
	if (wario() && become() == TRANSFORMATION_FAT_WARIO && at(LANDING | LANDING_SIDE))
		replace_and_spill();
	return solid();
}

BlockTypes::Touch BlockTypes::enemy_block()
{
	return blocks_state_.block_func_special_collision() == COLLISION_THROWN_OBJ ? break_by_object() : solid();
}

// Once he's all in flames
BlockTypes::Touch BlockTypes::bonfire()
{
	const bool burns = wario() && become() == TRANSFORMATION_HOT_WARIO && wario_.transformation_progress() >= 2;
	return burns ? break_free() : solid();
}

BlockTypes::Touch BlockTypes::yarn()
{
	return wario() && become() == TRANSFORMATION_BALL_O_STRING_WARIO ? break_free() : solid();
}

// ---- Big blocks ----

// The one broken, for LevelFrame to go on from
void BlockTypes::remember()
{
	blocks_state_.multi_block_sram_bank() = game_.sram_bank();
	blocks_state_.multi_block() = blocks_state_.block_pointer();
	blocks_state_.multi_block_id() = mem_[blocks_state_.block_pointer()];
}

BlockTypes::Touch BlockTypes::break_next()
{
	remember();
	return break_free();
}

BlockTypes::Touch BlockTypes::break_first()
{
	remember();
	room_.is_floor_transition() = TRUE; // the level waits
	replace_and_spill();
	return stop_unless_strong();
}

BlockTypes::Touch BlockTypes::break_first_strong()
{
	remember();
	room_.is_floor_transition() = TRUE;
	return break_and_stop();
}

// Whether one is breaking. The low bits of wMultiBlockParam are set from
// touching a quarter to when the level steps on from it; then touching the
// next one goes on (the high bits).
BlockTypes::Broken BlockTypes::breaking_big(uint8_t other)
{
	const uint8_t param = blocks_state_.multi_block_param();
	if (param & 0x07)
		return TOUCHED;
	if (!param)
		return NO;
	blocks_state_.multi_block_param() = param | other;
	return NEXT;
}

BlockTypes::Touch BlockTypes::big_cracked(uint8_t other)
{
	const Broken breaking = breaking_big(other);
	if (breaking == NEXT)
		return break_next();
	if (breaking == TOUCHED || robo_mouse_passes())
		return free();
	if (!robo_mouse_breaks() && (!blocks_state_.block_func_break_flag() || !breaks_cracked()))
		return solid();
	blocks_state_.multi_block_param() = other;
	return robo_mouse_breaks() ? break_next() : break_first();
}

BlockTypes::Touch BlockTypes::big_strong(uint8_t other)
{
	const Broken breaking = breaking_big(other);
	if (breaking == NEXT)
		return break_next();
	if (breaking == TOUCHED)
		return solid();
	if (robo_mouse_passes())
		return free();
	// (rolling into the quarter with its next on the right takes the overalls)
	if (!robo_mouse_breaks() && (!blocks_state_.block_func_break_flag() || !breaks_strong(other != 1)))
		return solid();
	blocks_state_.multi_block_param() = other;
	return robo_mouse_breaks() ? break_next() : break_first_strong();
}

BlockTypes::Touch BlockTypes::big_snow(uint8_t other, bool whole_snowball)
{
	const Broken breaking = breaking_big(other);
	if (breaking != NO)
		return breaking == NEXT ? break_next() : free();
	const uint8_t grown = wario_.transformation_progress();
	if (!wario() || become() != TRANSFORMATION_SNOWMAN_WARIO || (whole_snowball ? grown != 3 : grown < 1))
		return solid();
	blocks_state_.multi_block_param() = other;
	return break_next();
}

BlockTypes::Touch BlockTypes::big_yarn(uint8_t other)
{
	const Broken breaking = breaking_big(other);
	if (breaking != NO)
		return breaking == NEXT ? break_next() : free();
	if (!wario() || become() != TRANSFORMATION_BALL_O_STRING_WARIO)
		return solid();
	blocks_state_.multi_block_param() = other;
	return break_next();
}

uint8_t process_block(GB *gb, uint8_t b) { return BlockTypes(gb, b).touch(); }

} // namespace wl3::level
