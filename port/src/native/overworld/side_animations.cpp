// The map sides' scene objects between scenes (bank2d.asm). See
// overworld.hpp.
#include "side_animations.hpp"
#include "map_functions.hpp"
#include "overworld.hpp"

namespace wl3::overworld {

// UpdateMapSideOWAnimations: each of the side's objects, by its state
void SideAnimations::update()
{
	switch (wram_.cur_map_side()) {
	case NORTH:
		for (const SceneObject obj : {object(2), object(3), object(6),
			object(7), object(14), object(15)})
			north(obj.state());
		return;
	case WEST:
		for (const SceneObject obj : {object(1), object(7), object(8), object(5)})
			west(obj.state());
		return;
	case SOUTH:
		for (const SceneObject obj : {object(7), object(14), object(15)})
			south(obj.state());
		return;
	case EAST:
		for (const SceneObject obj : {object(5), object(7)})
			east(obj.state());
		return;
	default:
		unrealistic();
		return;
	}
}

// Func_b7a32 / Func_b7b26 / Func_b7c5c: something peeking out at its
// levels (.Func_b7a5a and the like) every 0x78 frames, while the map's idle
void SideAnimations::peek(const Peek &peek)
{
	const StepTimer timer = mem_[peek.timer]; // out (step 1) or not
	auto idle = [&] {
		if (wram_.cur_event() || timer.step)
			return false;
		uint8_t level = wram_.map_side_level_id();
		return level == peek.level_a || level == peek.level_b;
	};
	if (!idle()) {
		++timer.frames;
		if (timer.frames < 0x78)
			return;
	}
	timer.frames = 0;
	timer.step = 0;
	uint8_t state = peek.hide;
	if (idle()) {
		timer.step = 0x01;
		state = peek.show;
	}
	set_state(object(peek.obj), state);
}

// ---------------------------------------------------------------------------
// The north

// Func_b7984
void SideAnimations::north(uint8_t state)
{
	switch (state) {
	case 0x05: // .Func_b79de: the block breaks, from level 6
		if (wram_.cur_event() || mem_.level2() != 0x06)
			return;
		set_state(object(3), 0x06);
		play_sfx(mem_, SFX_BLOCK_BREAK);
		return;
	case 0x0e: // .Func_b7a32: the snake
		peek({{&GameState::unk_2d124, &GameState::unk_2d125}, 0x02, 0x07, 2, 0x1d, 0x0d});
		return;
	case 0x10: case 0x11: case 0x12: case 0x13:
		fall_leaves();
		return;
	case 0x18: // .Func_b79fa: day and night
		if (by_day())
			set_state(object(15), 0x17);
		return;
	case 0x19: // .Func_b7a08
		if (!by_day())
			set_state(object(15), 0x16);
		return;
	case 0x1a: // .Func_b7a16
		if (by_day())
			set_state(object(14), 0x1b);
		return;
	case 0x1b: // .Func_b7a24
		if (!by_day())
			set_state(object(14), 0x1a);
		return;
	default:
		if (state >= 44)
			unrealistic();
		return; // Func_b791d
	}
}

// Func_b542e: the two leaves, each (counting frames after its phase) to
// a branch, waiting, falling, lying, drifting down, then back up once
// they're off it
void SideAnimations::fall_leaves()
{
	leaf({mem_.unk_2d12c(), mem_.unk_2d12d()}, object(6)); // .Func_b5435
	leaf({mem_.unk_2d12e(), mem_.unk_2d12f()}, object(7)); // .Func_b54ba
}

void SideAnimations::leaf(StepTimer timer, SceneObject obj)
{
	uint8_t &phase = timer.step;
	if (!phase)
		return;
	uint8_t &frames = timer.frames;
	++frames;
	switch (phase) {
	case 1: // .Func_b544a
		if (frames < 0x78)
			return;
		set_state(obj, 0x12);
		timer.next();
		return;
	case 2: // .Func_b5461
		if (frames < 0x5a)
			return;
		set_state(obj, 0x13);
		timer.next();
		return;
	case 3: // .Func_b5471
		if (frames < 0x28)
			return;
		set_state(obj, 0x10);
		obj.y() = 0x38;
		timer.next();
		return;
	case 4: // .Func_b5486
		if (frames >= 0x5a)
			timer.next();
		return;
	case 5: { // .Func_b548e: down a pixel every 16 frames, to 0x48
		if (frames & 0x0f)
			return;
		uint8_t &y = obj.y();
		++y;
		if (y == 0x48)
			timer.next();
		return;
	}
	case 6: // .Func_b549e
		if (obj.frame() != 0x46 || !obj.y())
			return;
		set_state(obj, 0x11);
		phase = 0x01;
		frames = 0;
		return;
	default:
		unrealistic();
		return;
	}
}

// ---------------------------------------------------------------------------
// The west

// Func_b7a6d
void SideAnimations::west(uint8_t state)
{
	switch (state) {
	case 0x02: // Func_b7ab7: the tornado, but in event 4
		if (wram_.cur_event() == 0x04)
			return;
		MapFunctions(gb_).update_tornado();
		return;
	case 0x06: { // Func_b7ac0: the elevator, by night
		if (wram_.cur_event())
			return;
		uint8_t &waiting = object(8).unk7();
		if (!waiting) {
			if (object(7).state() || mem_.ow_pal_transition_state())
				return;
			++waiting;
		}
		uint8_t value = 0x07;
		if (!by_day()) { // .asm_b7af0
			object(8).state() = 0x08;
			object(8).duration() = 0;
			value = 0;
		} else if (mem_.ow_pal_transition_state() != 0x02) {
			return;
		}
		set_state(object(7), value); // .asm_b7ae5
		waiting = 0;
		return;
	}
	case 0x08: { // Func_b7afb: and by day
		if (wram_.cur_event())
			return;
		uint8_t &waiting = object(8).unk7();
		if (!waiting) {
			if (mem_.ow_pal_transition_state())
				return;
			++waiting;
		}
		if (!by_day() && mem_.ow_pal_transition_state() != 0x02)
			return;
		object(8).state() = 0x06;
		object(8).duration() = 0;
		waiting = 0;
		return;
	}
	case 0x11: // Func_b7b26
		peek({{&GameState::unk_2d12a, &GameState::unk_2d12b}, 0x01, 0x02, 5, 0x13, 0x10});
		return;
	default:
		if (state >= 36)
			unrealistic();
		return;
	}
}

// ---------------------------------------------------------------------------
// The south

// Func_b7c18
void SideAnimations::south(uint8_t state)
{
	switch (state) {
	case 0x15: // Func_b7c5c
		peek({{&GameState::unk_2d12e, &GameState::unk_2d12f}, 0x00, 0x01, 7, 0x1d, 0x14});
		return;
	case 0x1e: // Func_b7c97
		if (by_day())
			set_state(object(15), 0x1f);
		return;
	case 0x1f: // Func_b7ca5
		if (!by_day())
			set_state(object(15), 0x1e);
		return;
	case 0x20: // Func_b7cb3
		moon();
		return;
	default:
		if (state >= 33)
			unrealistic();
		return;
	}
}

// Func_b7cb3: the moon (scene object 14) rising up-right, a pixel every
// 4 frames: once to 0x80 (w2d07c), or again and again to 0x88
void SideAnimations::moon()
{
	if (wram_.cur_event())
		return;
	uint8_t x = object(14).x();
	uint8_t &started = mem_.unk_2d07d();
	if (mem_.unk_2d07c()) { // .asm_b7cc0
		if (x == 0x80)
			return;
		if (!started) { // .Func_b7cda
			++started;
			object(14).y() = 0x25;
			object(14).x() = 0x70;
		}
		if (wram_.global_counter() & 0x03)
			return;
		--object(14).y();
		++object(14).x();
		return;
	}
	if (x == 0x70) // .asm_b7ce7
		return;
	if (!started) // .Func_b7d0d
		++started;
	if (wram_.global_counter() & 0x03)
		return;
	--object(14).y();
	uint8_t &moved = object(14).x();
	++moved;
	if (moved != 0x88)
		return;
	object(14).y() = 0x25;
	object(14).x() = 0x70;
}

// ---------------------------------------------------------------------------
// The east

// Func_b7be9: in a scene unlocking or highlighting a level (it's hidden),
// or in an event
bool SideAnimations::east_busy()
{
	uint8_t action = wram_.ow_scene_action();
	if (action == UNLOCK_LEVEL || action == HIGHLIGHT_LEVEL) {
		set_state(object(7), 0x00);
		return true;
	}
	return wram_.cur_event();
}

// Func_b7b61
void SideAnimations::east(uint8_t state)
{
	switch (state) {
	case 0x12: case 0x13: { // Func_b7ba9 / Func_b7bc9: to the other state,
		// once the palettes reach the other time of day (2) or straight
		// away (0)
		if (east_busy())
			return;
		bool other = state == 0x12 ? !by_day() : by_day();
		if (mem_.ow_pal_transition_state() != (other ? 0x02 : 0x00))
			return;
		set_state(object(7), state == 0x12 ? 0x13 : 0x12);
		return;
	}
	case 0x19: // Func_b7c05: every 256 frames
		if (wram_.cur_event())
			return;
		if (++mem_.unk_2d12b())
			return;
		set_state(object(5), 0x1a);
		return;
	default:
		if (state >= 35)
			unrealistic();
		return;
	}
}

} // namespace wl3::overworld

using wl3::overworld::SideAnimations;

// Farcalled by the map's walking and scenes (C++), which read no registers
// after.
PORT_EX(UpdateMapSideOWAnimations, 0, ALL_REGISTERS) { SideAnimations(gb).update(); }
PORT_EX(Func_b542e, 0, ALL_REGISTERS) { SideAnimations(gb).fall_leaves(); }

// Only UpdateMapSideOWAnimations runs these.
PORT_COVERED(Func_b7984);
PORT_COVERED(Func_b7a6d);
PORT_COVERED(Func_b7ab7);
PORT_COVERED(Func_b7ac0);
PORT_COVERED(Func_b7afb);
PORT_COVERED(Func_b7b26);
PORT_COVERED(Func_b7b4e);
PORT_COVERED(Func_b7b61);
PORT_COVERED(Func_b7ba9);
PORT_COVERED(Func_b7bc9);
PORT_COVERED(Func_b7be9);
PORT_COVERED(Func_b7c05);
PORT_COVERED(Func_b7c18);
PORT_COVERED(Func_b7c5c);
PORT_COVERED(Func_b7c84);
PORT_COVERED(Func_b7c97);
PORT_COVERED(Func_b7ca5);
PORT_COVERED(Func_b7cb3);
PORT_COVERED(Func_b791d);
PORT_COVERED(UpdateOWTornado);
