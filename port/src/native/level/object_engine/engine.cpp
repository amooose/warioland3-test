// The object engine (src/engine/level/update_objects.asm): all the level's
// objects updated and drawn, and thrown ones hitting the others.
#include "../frame.hpp"
#include "current_object.hpp"
#include "../../../coop/coop.hpp"

namespace wl3::level {

namespace {

void init_objects(GB *gb, bool level_start)
{
	const state::Object object(gb);
	const state::Bosses bosses(gb);
	coop::objects_cleared(gb);
	for (int n = 0; n < NUM_OBJECTS; n++)
		object.slot(n).clear();
	for (int n = 0; n < (wObjDataPointersEnd - wObjDataPointers) / 2; n++)
		object.data(n) = 0;
	if (level_start)
		bosses.flame_block_cleared() = 0;
	bosses.doll_boy_no_flashing_barrel() = 0;
	bosses.doll_boy_remaining_parts() = 0;
	bosses.num_lit_torches() = 0;
	bosses.shoot_goals() = 0;
	bosses.wario_goals() = 0;
}

void draw_objects(GB *gb, bool behind)
{
	const state::Object object_state(gb);
	const uint8_t shown = OBJFLAG_ACTIVE | OBJFLAG_ON_SCREEN | (behind ? OBJFLAG_PRIORITY : 0);
	for (int n = 0; n < NUM_OBJECTS; n++) {
		const ObjectSlot object = object_state.slot(n);
		if ((object.flags() & (OBJFLAG_ACTIVE | OBJFLAG_ON_SCREEN | OBJFLAG_INVISIBLE | OBJFLAG_PRIORITY)) == shown)
			home::update_obj_sprite(gb, object.id(), &object.screen_y());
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
	const state::Object object_state(gb);
	const state::Wario wario(gb);
	const ObjectSlot thrown = object_state.find([](ObjectSlot object) {
		return (object.flags() & (OBJFLAG_ACTIVE | OBJFLAG_GRABBED)) == (OBJFLAG_ACTIVE | OBJFLAG_GRABBED)
			&& !coop::is_partners(object.gb(), object.number());
	});
	if (!thrown)
		return;

	const bool to_right = thrown.state() & 1;
	const bool heavy = thrown.interaction_type() & HEAVY_OBJ;
	const bool held = is_either(thrown.state(), OBJSTATE_48) || is_either(thrown.state(), OBJSTATE_4A); // still, over Wario's head
	object_state.thrown_obj_interaction_type() = thrown.interaction_type();
	if (held) {
		object_state.collided_obj_state_light() = to_right ? OBJSTATE_WOBBLE_LEFT_START : OBJSTATE_WOBBLE_RIGHT_START;
		object_state.thrown_obj_state_light() = to_right ? OBJSTATE_WOBBLE_RIGHT_START : OBJSTATE_WOBBLE_LEFT_START;
	} else {
		const Hit &hit = HITS[to_right][heavy];
		object_state.collided_obj_state_light() = hit.other;
		object_state.thrown_obj_state_light() = hit.itself;
		object_state.collided_obj_state_heavy() = hit.heavy_other;
		object_state.thrown_obj_state_heavy() = hit.itself_off_heavy;
	}

	const Box box(thrown);
	const ObjectSlot other = object_state.find([&box](ObjectSlot object) {
		const uint8_t flags = object.flags() & (OBJFLAG_ACTIVE | OBJFLAG_ON_SCREEN | OBJFLAG_GRABBED
			| OBJFLAG_NO_COLLISION | OBJFLAG_INVISIBLE);
		return flags == (OBJFLAG_ACTIVE | OBJFLAG_ON_SCREEN) && box.overlaps(Box(object));
	});
	if (!other)
		return;

	thrown.flags() &= ~OBJFLAG_GRABBED;
	const uint8_t other_state = other.state();
	if (held || is_either(other_state, OBJSTATE_48) || is_either(other_state, OBJSTATE_PICKED_UP_LEFT))
		wario.grab_state() = GRAB_NONE;
	const bool off_heavy = !held && other.interaction_type() & HEAVY_OBJ;
	thrown.state() = off_heavy ? object_state.thrown_obj_state_heavy() : object_state.thrown_obj_state_light();
	other.state() = off_heavy ? object_state.collided_obj_state_heavy() : object_state.collided_obj_state_light();
	other.flags() |= OBJFLAG_NO_COLLISION;
	play_sfx(gb, SFX_016);
}

// -- All of them ------------------------------------------------------------

void update_objects(GB *gb)
{
	const state::Object object(gb);
	const state::Bosses bosses(gb);
	const state::Wario wario(gb);
	const state::Progress progress(gb);
	const state::Room room(gb);
	// (transformed, he throws and attacks at his strongest)
	bosses.effective_power_up() = wario.transformation() & TRANSFORMATIONF_SUPER_SMASH ? SUPER_JUMP_SLAM_OVERALLS : progress.power_up_level();
	CurrentObject::Mode mode = CurrentObject::NORMAL;
	if (progress.level() == THE_TEMPLE)
		mode = CurrentObject::IN_TEMPLE;
	else if (room.is_floor_transition())
		mode = CurrentObject::FLOOR_TRANSITION;
	if (mode != CurrentObject::FLOOR_TRANSITION)
		hit_with_thrown_object(gb);
	for (int n = 0; n < NUM_OBJECTS; n++)
		if (object.slot(n).active()) {
			if (coop::is_partners(gb, n)) // their game's updated it
				CurrentObject(gb).place(object.slot(n), mode);
			else
				CurrentObject(gb).update(object.slot(n), mode);
		}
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
		const ObjectSlot object = state::Object(gb).slot(n);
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
	const ObjectSlot current = state::Object(gb).current();
	return count_transient(gb, [current](ObjectSlot object) {
		return object.map_spot_lo() == current.map_spot_lo() && object.map_spot_hi() == current.map_spot_hi();
	});
}

} // namespace wl3::level
