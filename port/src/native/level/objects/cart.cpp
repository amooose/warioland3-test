// The carts (cart.asm): platforms that roll off once Wario's on them,
// carrying him, until they hit a wall. The variable ones only roll with
// the truck wheel collected. See object.hpp.
#include "../../home/ow.hpp"
#include "../object.hpp"
#include "../../data/level/objects/cart.hpp"

namespace wl3::level {

namespace {

class Cart : public Object {
public:
	explicit Cart(GB *gb) : Object(gb, BANK_CartFunc) {}

	void init(); // CartFunc
	void waiting(); // .Waiting
	void moving(); // .Moving
	void variable(); // CartVariableFunc
	void variable_waiting(); // CartVariableFunc.Waiting
	void variable_moving(); // CartVariableFunc.Moving

private:
	void set_up(uint16_t update, uint16_t frameset);
	bool stepped_on();
	void roll(bool right, uint16_t stopped);
};

} // namespace

void Cart::set_up(uint16_t update, uint16_t frameset)
{
	start(update, frameset);
	set_sides(-15, 14);
	set_bottom(-12);
}

void Cart::init() { set_up(WAITING, frames::INIT); }

void Cart::variable()
{
	bool collected;
	collected = home::is_treasure_collected(gb_, TRUCK_WHEEL);
	if (collected)
		set_up(VARIABLE_WAITING, frames::VARIABLE);
	else
		set_up(rom::CART_STOPPED_FUNC, frames::VARIABLE_2);
}

bool Cart::stepped_on()
{
	one_way_platform();
	if (!(flags() & OBJFLAG_STEPPED))
		return false;
	flags() &= ~OBJFLAG_STEPPED;
	return true;
}

void Cart::waiting()
{
	if (!stepped_on())
		return;
	set_update(MOVING);
	set_frameset(frames::WAITING);
}

void Cart::variable_waiting()
{
	if (!stepped_on())
		return;
	set_update(VARIABLE_MOVING);
	set_frameset(object_.id() == CART_VARIABLE_RIGHT ? frames::VARIABLE_WAITING_CART_VARIABLE_RIGHT : frames::VARIABLE_WAITING_NOT_CART_VARIABLE_RIGHT);
}

void Cart::moving() { roll(object_.id() == CART_RIGHT, frames::INIT); }
void Cart::variable_moving() { roll(object_.id() == CART_VARIABLE_RIGHT, frames::VARIABLE); }

// a pixel every other frame, and Wario with it (unless he's blocked);
// stops at a wall in front
void Cart::roll(bool right, uint16_t stopped)
{
	one_way_platform();
	uint8_t counter = game_.global_counter();
	if (!(counter & 0x3f))
		play_sfx(SFX_06D);
	if (counter & 1)
		return;
	look_at(y() - 0x04, right ? x() + 0x0e : x() - 0x0f);
	if (solid()) {
		set_frameset(stopped);
		set_update(rom::CART_STOPPED_FUNC);
		return;
	}
	move(right ? RIGHT : LEFT);
	if (!(flags() & OBJFLAG_STEPPED))
		return;
	flags() &= ~OBJFLAG_STEPPED;
	if (wario_bottom_collision(right))
		return;
	move_wario(right ? RIGHT : LEFT, 1);
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(CartFunc), [](GB *gb) { Cart(gb).init(); }},
	{OBJECT_UPDATE(CartFunc__Waiting), [](GB *gb) { Cart(gb).waiting(); }},
	{OBJECT_UPDATE(CartFunc__Moving), [](GB *gb) { Cart(gb).moving(); }},
	{OBJECT_UPDATE(CartStoppedFunc), [](GB *gb) { home::set_one_way_platform_action(gb); }},
	{OBJECT_UPDATE(CartVariableFunc), [](GB *gb) { Cart(gb).variable(); }},
	{OBJECT_UPDATE(CartVariableFunc__Waiting), [](GB *gb) { Cart(gb).variable_waiting(); }},
	{OBJECT_UPDATE(CartVariableFunc__Moving), [](GB *gb) { Cart(gb).variable_moving(); }},
};

} // namespace wl3::level

using Cart = wl3::level::Cart;

