// The levels' objects: the object being updated. See object.hpp.
#include "object.hpp"
#include "object_engine/shared_states.hpp"
#include "../home/wario.hpp"
#include "../home/floor_transition.hpp"

namespace wl3::level {

void Object::set_frameset(uint16_t frameset)
{
	home::set_object_frameset_ptr(gb_, frameset);
}

void Object::vanish()
{
	SharedStates(gb_).vanish_for_good();
}

void Object::vanish_for_now()
{
	SharedStates(gb_).vanish(true);
}

void Object::despawn()
{
	despawn_object(gb_, mem_.current_object());
}

void Object::set_block_object(uint8_t nybble)
{
	set_object_block(gb_, mem_.current_object(), nybble);
}

void Object::collect()
{
	clear_object_block(gb_, mem_.current_object());
}

void Object::start(uint16_t update, uint16_t frameset)
{
	flags() = (flags() & ~OBJFLAG_INVISIBLE) | OBJFLAG_NO_COLLISION;
	set_update(update);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_frameset(frameset);
}

} // namespace wl3::level
