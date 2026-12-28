// Coins, keys and treasure.
#include "../wario/treasure.hpp"
#include "interactions.hpp"

namespace wl3::level {

// -- Coins ------------------------------------------------------------------

namespace {

// As the CPU's daa adjusts it
uint8_t add_bcd(uint8_t a, uint8_t b, bool &carry)
{
	const int sum = a + b + carry;
	const bool low_carry = (a & 0x0f) + (b & 0x0f) + carry > 9;
	carry = sum > 0x99;
	return static_cast<uint8_t>(sum + (low_carry ? 0x06 : 0) + (carry ? 0x60 : 0));
}

} // namespace

void Interactions::add_coins(uint8_t coins)
{
	bool carry = false;
	mem_.num_coins().lo() = add_bcd(mem_.num_coins().lo(), coins, carry);
	mem_.num_coins().hi() = add_bcd(mem_.num_coins().hi(), 0, carry);
	if (mem_.num_coins().hi() & 0xf0)
		mem_.num_coins() = MAX_NUM_COINS;
}

void Interactions::take_coin()
{
	add_coins(0x01);
	play_sfx(SFX_REGULAR_COIN);
	set_action(OBJACTION_07);
}

void Interactions::take_big_coin()
{
	add_coins(0x10);
	set_action(OBJACTION_07);
	keep_looking();
}

void Interactions::take_colour_coin()
{
	play_sfx(SFX_COLOUR_COIN);
	take_big_coin();
}

void Interactions::take_musical_coin()
{
	if (mem_.num_musical_coins() >= NUM_LEVEL_MUSICAL_COINS) {
		keep_looking();
		return;
	}
	mem_.num_musical_coins() = mem_.num_musical_coins() + 1;
	play_sfx(SFX_MUSICAL_COIN);
	take_big_coin();
}

// -- Keys and chests --------------------------------------------------------

void Interactions::take_key(uint8_t key)
{
	mem_.key_and_treasure_flags() = mem_.key_and_treasure_flags() | (1 << key);
	play_sfx(SFX_KEY);
	set_action(OBJACTION_07);
	mem_.state() = ST_COLLECT_KEY;
	mem_.timer() = 0;
}

// With its key, he opens it; he can stand on it
void Interactions::touch_chest(uint8_t key, uint8_t treasure, uint8_t screen)
{
	if (from_above()) {
		stand_on();
		return;
	}
	const uint8_t flags = mem_.key_and_treasure_flags();
	if (mem_.transformation() || !(flags & (1 << key))) {
		push_out();
		return;
	}
	mem_.key_and_treasure_flags() = flags | (1 << treasure);
	mem_.level_end_screen() = screen;
	open_chest();
}

void Interactions::open_chest()
{
	mem_.music().hi() = 0xff; // none
	mem_.music().lo() = 0;
	set_action(OBJACTION_07);
	vanish_other_objects();
	if (mem_.level_end_screen() == LVLEND_NO_TREASURE)
		return;
	mem_.level_end_screen() = mem_.level_end_screen() | 0x80;
	mem_.reset_disabled() = TRUE;
	// in front of it, facing it
	if (from(INTERACTION_LEFT))
		wario::TakingTreasure(gb_).enter_start(false, depth_on_left());
	else
		wario::TakingTreasure(gb_).enter_start(true, depth_on_right());
}

void Interactions::vanish_other_objects()
{
	for (int n = 0; n < NUM_OBJECTS; n++) {
		const ObjectSlot other = mem_.object_slot(n);
		if (other.active() && static_cast<uint8_t>(wObjects + n * OBJ_STRUCT_LENGTH) != mem_.obj_ptr().lo())
			other.action() = OBJACTION_VANISH_TREASURE;
	}
}

} // namespace wl3::level
