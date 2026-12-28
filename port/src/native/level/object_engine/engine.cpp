// The object engine (src/engine/level/update_objects.asm): all the level's
// objects updated and drawn, and thrown ones hitting the others.
#include "../frame.hpp"
#include "current_object.hpp"

namespace wl3::level {

namespace {

void init_objects(GB *gb, bool level_start)
{
	Memory mem(gb);
	for (uint16_t at = wObjects; at < wObjects + NUM_OBJECTS * OBJ_STRUCT_LENGTH; at++)
		mem[at] = 0;
	for (uint16_t at = wObjDataPointers; at < wObjDataPointersEnd; at++)
		mem[at] = 0;
	if (level_start)
		mem.flame_block_cleared() = 0;
	mem.doll_boy_no_flashing_barrel() = 0;
	mem.doll_boy_remaining_parts() = 0;
	mem.num_lit_torches() = 0;
	mem.shoot_goals() = 0;
	mem.wario_goals() = 0;
}

void draw_objects(GB *gb, bool behind)
{
	Memory mem(gb);
	const uint8_t shown = OBJFLAG_ACTIVE | OBJFLAG_ON_SCREEN | (behind ? OBJFLAG_PRIORITY : 0);
	for (int n = 0; n < NUM_OBJECTS; n++) {
		const ObjectSlot object = mem.object_slot(n);
		if ((object.flags() & (OBJFLAG_ACTIVE | OBJFLAG_ON_SCREEN | OBJFLAG_INVISIBLE | OBJFLAG_PRIORITY)) == shown)
			home::update_obj_sprite(gb, static_cast<uint16_t>(object.addr() + OBJ_ID), static_cast<uint16_t>(object.addr() + OBJ_SCREEN_Y_POS));
	}
}

// -- A thrown object hitting another ----------------------------------------

// A collision box on screen (its sides from 42 pixels off the screen on, so
// that they're positive)
struct Box {
	uint8_t top, bottom, left, right;

	explicit Box(ObjectSlot object)
		: top(at(object.screen_y(), object.coll_box_top())), bottom(at(object.screen_y(), object.coll_box_bottom())),
		  left(at(object.screen_x(), object.coll_box_left())), right(at(object.screen_x(), object.coll_box_right()))
	{
	}
	bool overlaps(const Box &other) const
	{
		return other.bottom >= top && other.top < bottom && other.right >= left && other.left < right;
	}

private:
	static uint8_t at(uint8_t pos, uint8_t offset) { return static_cast<uint8_t>(pos + 42 + offset); }
};

// A pair of states, one for each side Wario faces
bool is_either(uint8_t state, uint8_t left) { return (state & ~1) == left; }

// The states of what it hits and of itself, if that's light or heavy
struct Hit {
	uint8_t other, itself, heavy_other, itself_off_heavy;
};

// By the thrown one's direction (left, right) and weight
constexpr Hit HITS[2][2] = {
	{
		{OBJSTATE_28, OBJSTATE_29, OBJSTATE_WOBBLE_RIGHT_START, OBJSTATE_29},
		{OBJSTATE_28, OBJSTATE_WOBBLE_LEFT_START, OBJSTATE_28, OBJSTATE_29},
	},
	{
		{OBJSTATE_29, OBJSTATE_28, OBJSTATE_WOBBLE_LEFT_START, OBJSTATE_28},
		{OBJSTATE_29, OBJSTATE_WOBBLE_RIGHT_START, OBJSTATE_29, OBJSTATE_28},
	},
};

} // namespace

void hit_with_thrown_object(GB *gb)
{
	Memory mem(gb);
	const ObjectSlot thrown = mem.find_object([](ObjectSlot object) {
		return (object.flags() & (OBJFLAG_ACTIVE | OBJFLAG_GRABBED)) == (OBJFLAG_ACTIVE | OBJFLAG_GRABBED);
	});
	if (!thrown)
		return;

	const bool to_right = thrown.state() & 1;
	const bool heavy = thrown.interaction_type() & HEAVY_OBJ;
	const bool held = is_either(thrown.state(), OBJSTATE_48) || is_either(thrown.state(), OBJSTATE_4A); // still, over Wario's head
	mem.thrown_obj_interaction_type() = thrown.interaction_type();
	if (held) {
		mem.collided_obj_state_light() = to_right ? OBJSTATE_WOBBLE_LEFT_START : OBJSTATE_WOBBLE_RIGHT_START;
		mem.thrown_obj_state_light() = to_right ? OBJSTATE_WOBBLE_RIGHT_START : OBJSTATE_WOBBLE_LEFT_START;
	} else {
		const Hit &hit = HITS[to_right][heavy];
		mem.collided_obj_state_light() = hit.other;
		mem.thrown_obj_state_light() = hit.itself;
		mem.collided_obj_state_heavy() = hit.heavy_other;
		mem.thrown_obj_state_heavy() = hit.itself_off_heavy;
	}

	const Box box(thrown);
	const ObjectSlot other = mem.find_object([&box](ObjectSlot object) {
		const uint8_t flags = object.flags() & (OBJFLAG_ACTIVE | OBJFLAG_ON_SCREEN | OBJFLAG_GRABBED
			| OBJFLAG_NO_COLLISION | OBJFLAG_INVISIBLE);
		return flags == (OBJFLAG_ACTIVE | OBJFLAG_ON_SCREEN) && box.overlaps(Box(object));
	});
	if (!other)
		return;

	thrown.flags() &= ~OBJFLAG_GRABBED;
	const uint8_t other_state = other.state();
	if (held || is_either(other_state, OBJSTATE_48) || is_either(other_state, OBJSTATE_PICKED_UP_LEFT))
		mem.grab_state() = GRAB_NONE;
	const bool off_heavy = !held && other.interaction_type() & HEAVY_OBJ;
	thrown.state() = off_heavy ? mem.thrown_obj_state_heavy() : mem.thrown_obj_state_light();
	other.state() = off_heavy ? mem.collided_obj_state_heavy() : mem.collided_obj_state_light();
	other.flags() |= OBJFLAG_NO_COLLISION;
	play_sfx(mem, SFX_016);
}

// -- All of them ------------------------------------------------------------

void update_objects(GB *gb)
{
	Memory mem(gb);
	// (transformed, he throws and attacks at his strongest)
	mem.effective_power_up() = mem.transformation() & TRANSFORMATIONF_SUPER_SMASH ? SUPER_JUMP_SLAM_OVERALLS : mem.power_up_level();
	CurrentObject::Mode mode = CurrentObject::NORMAL;
	if (mem.level() == THE_TEMPLE)
		mode = CurrentObject::IN_TEMPLE;
	else if (mem.is_floor_transition())
		mode = CurrentObject::FLOOR_TRANSITION;
	if (mode != CurrentObject::FLOOR_TRANSITION)
		hit_with_thrown_object(gb);
	for (int n = 0; n < NUM_OBJECTS; n++)
		if (mem.object_slot(n).active())
			CurrentObject(gb).update(mem.object_slot(n), mode);
}

void draw_objects_no_priority(GB *gb) { draw_objects(gb, true); }
void draw_objects_with_priority(GB *gb) { draw_objects(gb, false); }

void init_objects_for_level(GB *gb) { init_objects(gb, true); }
void init_objects_for_room(GB *gb) { init_objects(gb, false); }

// -- Counts -----------------------------------------------------------------

namespace {

template <class F>
uint8_t count_transient(GB *gb, F wanted)
{
	uint8_t count = 0;
	for (int n = 0; n < NUM_OBJECTS; n++) {
		const ObjectSlot object = Memory(gb).object_slot(n);
		const uint8_t both = OBJFLAG_ACTIVE | OBJFLAG_TRANSIENT;
		if ((object.flags() & both) == both && wanted(object))
			count++;
	}
	return count;
}

} // namespace

uint8_t count_active_transient_objects(GB *gb)
{
	return count_transient(gb, [](ObjectSlot) { return true; });
}

// Those the current object made
uint8_t count_same_transient_objects(GB *gb)
{
	const ObjectSlot current = Memory(gb).current_object();
	return count_transient(gb, [current](ObjectSlot object) {
		return object.unk01() == current.unk01() && object.unk02() == current.unk02();
	});
}

} // namespace wl3::level
