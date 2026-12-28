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
	homecall(BANK_Func_62e57, ADDR_Func_3173, [&] { SharedStates(gb_).vanish_for_good(); });
}

void Object::vanish_for_now()
{
	homecall(BANK__VanishObject, ADDR_VanishObject, [&] { SharedStates(gb_).vanish(true); });
}

void Object::despawn()
{
	routines_.in_bank(BANK_DespawnObject, ADDR_DespawnObject, [&] { despawn_object(gb_, mem_.current_object()); });
}

void Object::set_block_object(uint8_t nybble)
{
	routines_.in_bank(BANK_Func_ba42, ADDR_Func_ba42, [&] { set_object_block(gb_, mem_.current_object(), nybble); });
}

void Object::collect()
{
	routines_.in_bank(BANK_Func_bb2d, ADDR_Func_bb2d, [&] { clear_object_block(gb_, mem_.current_object()); });
}

void Object::start(uint16_t update, uint16_t frameset)
{
	flags() = (flags() & ~OBJFLAG_INVISIBLE) | OBJFLAG_NO_COLLISION;
	set_update(update);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_frameset(frameset);
}

} // namespace wl3::level
