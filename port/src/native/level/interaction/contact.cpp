// Which object Wario touches, and on which side.
#include "interactions.hpp"

namespace wl3::level {

namespace {

constexpr uint8_t NO_DEPTH = 0xff;

// A collision box on screen, along one axis
struct Span {
	uint8_t start, end;
	Span(uint8_t pos, uint8_t from, uint8_t to) : start(edge(pos, from)), end(edge(pos, to)) {}

private:
	static uint8_t edge(uint8_t pos, uint8_t offset) { return static_cast<uint8_t>(pos + offset - 0xd0); }
};

// How far `wario` goes into `object` from its start and from its end: the
// smaller depth, or both if equal. False if they don't overlap.
bool overlap(const Span &wario, const Span &object, Byte from_start, Byte from_end)
{
	if (wario.end < object.start || object.end < wario.start)
		return false;
	const uint8_t start_depth = static_cast<uint8_t>(wario.end - object.start);
	const uint8_t end_depth = static_cast<uint8_t>(object.end - wario.start);
	if (start_depth <= end_depth)
		from_start = start_depth;
	if (end_depth <= start_depth)
		from_end = end_depth;
	return true;
}

} // namespace

void Interactions::process()
{
	if (mem_.is_intangible() || mem_.is_floor_transition() || mem_.auto_move_state())
		return;
	mem_.is_on_steppable_object() = FALSE;
	mem_.obj_ptr() = static_cast<uint16_t>(mem_.object_slot(0).addr() - OBJ_STRUCT_LENGTH);
	do {
		if (!next_contact())
			return;
		const uint8_t type = mem_.obj_interaction_type() & INTERACTION_MASK;
		keep_looking_ = false;
		if (type < NUM_OBJ_INTERACTIONS)
			(this->*HANDLERS[type])();
		else if (gb_->test.active) // the asm jumps through what follows its table
			gb_->test.unrealistic = true;
	} while (keep_looking_);
}

// On from the object at wObjPtr
bool Interactions::next_contact()
{
	for (uint16_t slot = mem_.obj_ptr() + OBJ_STRUCT_LENGTH; slot <= mem_.object_slot(NUM_OBJECTS - 1).addr();
		slot += OBJ_STRUCT_LENGTH) {
		mem_.obj_ptr() = slot;
		const uint8_t here = OBJFLAG_ACTIVE | OBJFLAG_ON_SCREEN;
		if ((mem_.object(slot).flags() & here) == here && touches(slot))
			return true;
	}
	return false;
}

bool Interactions::touches(uint16_t slot)
{
	const ObjectSlot object = mem_.object(slot);
	mem_.unused_c1b8() = object.touched_side();
	if (object.action()) // it's busy with one
		return false;
	mem_.obj_interaction_type() = object.interaction_type();
	mem_.obj_coll_box_top() = object.coll_box_top();
	mem_.obj_coll_box_bottom() = object.coll_box_bottom();
	mem_.obj_coll_box_left() = object.coll_box_left();
	mem_.obj_coll_box_right() = object.coll_box_right();
	mem_.obj_screen_y_pos() = object.screen_y();
	mem_.obj_screen_x_pos() = object.screen_x();
	mem_.obj_direction() = object.sub_state() & OBJSUBFLAG_HDIR ? DIRECTION_RIGHT : DIRECTION_LEFT;

	mem_.interaction_side() = 0;
	depth_above() = NO_DEPTH;
	depth_below() = NO_DEPTH;
	depth_on_right() = NO_DEPTH;
	depth_on_left() = NO_DEPTH;
	if (!overlap(Span(mem_.wario_screen_y_pos(), mem_.collision_box_top(), mem_.collision_box_bottom()),
		    Span(object.screen_y(), object.coll_box_top(), object.coll_box_bottom()), depth_above(), depth_below()))
		return false;
	if (!overlap(Span(mem_.wario_screen_x_pos(), mem_.collision_box_left(), mem_.collision_box_right()),
		    Span(object.screen_x(), object.coll_box_left(), object.coll_box_right()), depth_on_right(), depth_on_left()))
		return false;
	find_side();
	return true;
}

// The side he's in the least from; more than one if they're equal
void Interactions::find_side()
{
	const uint8_t above = depth_above(), below = depth_below(), right = depth_on_right(), left = depth_on_left();
	const uint8_t vertical = above < below ? above : below;
	const uint8_t horizontal = right < left ? right : left;
	uint8_t sides = 0;
	if (vertical <= horizontal)
		sides |= (above <= below ? INTERACTION_UP : 0) | (below <= above ? INTERACTION_DOWN : 0);
	if (horizontal <= vertical)
		sides |= (right <= left ? INTERACTION_RIGHT : 0) | (left <= right ? INTERACTION_LEFT : 0);
	mem_.interaction_side() = sides;
}

void Interactions::set_action(uint8_t action)
{
	object().action() = action;
	object().touched_side() = static_cast<uint8_t>((object().touched_side() & 0x0f) | mem_.interaction_side());
}

// Crouched, whether he can stand up where he is (his collision box does)
bool Interactions::room_to_stand()
{
	if (!mem_.is_crouching())
		return true;
	set_collision_top(wario::STANDING_TOP);
	if (!up_collision())
		return true;
	set_collision_top(wario::CROUCHING_TOP);
	return false;
}

} // namespace wl3::level
