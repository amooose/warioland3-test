// The treasure chests and their treasures (chests.asm). See object.hpp.
#include "../object.hpp"

namespace wl3::level {

namespace {

constexpr uint16_t CLOSED = ADDR_ChestFunc__Update;
constexpr uint16_t DONE = ADDR_ChestFunc__Ret;
constexpr uint16_t OPENING = ADDR_ChestFunc__Open;

class Chest : public Object {
public:
	explicit Chest(GB *gb) : Object(gb, BANK_DeinitChest) {}

	void chest(uint8_t treasure); // GreyChestFunc and the like
	void init(); // ChestFunc
	void closed(); // .Update
	void opening(); // .Open
	void treasure(uint16_t frameset); // TreasureFunc
};

} // namespace

// none once its treasure's taken
void Chest::chest(uint8_t treasure)
{
	if (mem_.key_and_treasure_flags() & treasure)
		flags() = 0; // DeinitChest
	else
		init();
}

void Chest::init()
{
	flags() = (flags() & ~OBJFLAG_INVISIBLE) | OBJFLAG_NO_COLLISION;
	set_update(CLOSED);
	substate() = (substate() & ~OBJSUBFLAG_UNINITIALISED) | OBJSUBFLAG_UNK_4;
	set_frameset(ADDR_Frameset_68000);
	set_sides(-14, 13);
}

// until Wario opens it with the key
void Chest::closed()
{
	if (state() != OBJSTATE_18 || mem_.auto_move_state())
		return;
	set_frameset(ADDR_Frameset_68003);
	state_duration() = 86;
	set_update(OPENING);
}

// then the treasure comes out, to a fanfare
void Chest::opening()
{
	if (state_duration() == 73)
		play_sfx(SFX_035);
	if (!count_down())
		return;
	set_frameset(ADDR_Frameset_68060);
	set_update(DONE);
	uint16_t params;
	switch (interaction() & INTERACTION_MASK) {
	case OBJ_INTERACTION_GREY_TREASURE: params = ADDR_ObjParams_GreyTreasure; break;
	case OBJ_INTERACTION_RED_TREASURE: params = ADDR_ObjParams_RedTreasure; break;
	case OBJ_INTERACTION_GREEN_TREASURE: params = ADDR_ObjParams_GreenTreasure; break;
	default: params = ADDR_ObjParams_BlueTreasure; break;
	}
	play_music2(mem_, MUSIC_TREASURE_FANFARE);
	create_object_at_offset(params);
}

// held still; its frameset once its time's up (if it has one)
void Chest::treasure(uint16_t frameset)
{
	no_actions();
	if (!state_duration())
		return;
	if (count_down())
		set_frameset(frameset);
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(GreyChestFunc), [](GB *gb) { Chest(gb).chest(GREY_TREASURE); }},
	{OBJECT_UPDATE(RedChestFunc), [](GB *gb) { Chest(gb).chest(RED_TREASURE); }},
	{OBJECT_UPDATE(GreenChestFunc), [](GB *gb) { Chest(gb).chest(GREEN_TREASURE); }},
	{OBJECT_UPDATE(BlueChestFunc), [](GB *gb) { Chest(gb).chest(BLUE_TREASURE); }},
	{OBJECT_UPDATE(ChestFunc__Update), [](GB *gb) { Chest(gb).closed(); }},
	{OBJECT_UPDATE(ChestFunc__Ret), [](GB *) {}},
	{OBJECT_UPDATE(ChestFunc__Open), [](GB *gb) { Chest(gb).opening(); }},
	{OBJECT_UPDATE(GreyTreasureFunc), [](GB *gb) { Chest(gb).treasure(ADDR_Frameset_681be); }},
	{OBJECT_UPDATE(RedTreasureFunc), [](GB *gb) { Chest(gb).treasure(ADDR_Frameset_681c3); }},
	{OBJECT_UPDATE(GreenTreasureFunc), [](GB *gb) { Chest(gb).treasure(ADDR_Frameset_681c8); }},
	{OBJECT_UPDATE(BlueTreasureFunc), [](GB *gb) { Chest(gb).treasure(ADDR_Frameset_681cd); }},
};

} // namespace wl3::level

using Chest = wl3::level::Chest;

PORT_EX(DeinitChest, 0, ALL_REGISTERS) { wl3::Memory mem(gb); mem.cur_obj_flags() = 0; }
PORT_EX(ChestFunc, 0, ALL_REGISTERS) { Chest(gb).init(); }
PORT_EX(TreasureFunc, 0, ALL_REGISTERS) { Chest(gb).treasure(REG_DE(gb)); }
