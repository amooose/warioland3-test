// Mad Scienstein (mad_scienstein.asm), and the potions he throws, which
// make Wario invisible.
#include "thrower.hpp"
#include "../object_engine/shared_states.hpp"

namespace wl3::level {

class MadScienstein : public Thrower {
public:
	explicit MadScienstein(GB *gb) : Thrower(gb, BANK_MadSciensteinFunc, KIND, POTIONS) {}

	void start() { set_update(INIT); }
	void init()
	{
		Enemy::init(UPDATE);
		reset();
	}

private:
	void let_go() override
	{
		state() = OBJSTATE_5A; // (it's this one already)
		Thrower::let_go();
	}
	bool holds_one(uint8_t frame) const override { return frame < 6 || (frame >= 20 && frame < 25); }

	static constexpr uint16_t INIT = ADDR_MadSciensteinFunc__Init;
	static constexpr uint16_t UPDATE = ADDR_MadSciensteinFunc__Update;
	static constexpr uint16_t POTION_DROP_UPDATE = ADDR_InvisibilityPotionFunc_Drop__Update;
	static constexpr Kind KIND{.num_states = STATES, .standing = {ADDR_Frameset_68bb5, ADDR_Frameset_68bbe},
		.bumped = {ADDR_Frameset_68bc7, ADDR_Frameset_68bcc}, .hit = {ADDR_Frameset_68be3, ADDR_Frameset_68be8},
		.knocked = {ADDR_Frameset_68c11, ADDR_Frameset_68c14}, .turning = {ADDR_Frameset_68c17, ADDR_Frameset_68c1e},
		.turn_frames = 28, .turns_at = 8, .tough = true};
	static constexpr Throwing POTIONS{.half_width = 6, .aim = {ADDR_Frameset_68bed, ADDR_Frameset_68bf6},
		.run = {ADDR_Frameset_68bd1, ADDR_Frameset_68bda}, .turn = {ADDR_Frameset_68c25, ADDR_Frameset_68c2c},
		.pause = {ADDR_Frameset_68bff, ADDR_Frameset_68c08}, .aim_frames = 63, .throws_at = 24, .turn_frames = 28,
		.pause_frames = 63, .shaken_state = OBJSTATE_1C,
		.throw_left = ADDR_ObjParams_InvisibilityPotionLeft, .throw_right = ADDR_ObjParams_InvisibilityPotionRight,
		.bumped_left = ADDR_ObjParams_InvisibilityPotionDropLeft, .bumped_right = ADDR_ObjParams_InvisibilityPotionDropRight};
};

// The potions, objects of their own: they break where they land
class Potion : public Object {
public:
	explicit Potion(GB *gb) : Object(gb, BANK_MadSciensteinFunc) {}

	void fly(); // InvisibilityPotionFunc
	void fly_to(Side side) { move_fast(side); fly(); } // InvisibilityPotionFunc_Left / _Right
	void destroy() { routines_.in_bank(BANK_VanishObject_NoSFX, ADDR_VanishObject_NoSFX, [&] { SharedStates(gb_).vanish(false); }); } // DestroyInvisibilityPotion
	void land(); // Func_45453
	void drop(); // InvisibilityPotionFunc_Drop
	void dropping(); // InvisibilityPotionFunc_Drop.Update

private:
	static constexpr uint16_t POTION_DROP_UPDATE = ADDR_InvisibilityPotionFunc_Drop__Update;
};

void Potion::fly()
{
	flags() |= OBJFLAG_NO_COLLISION;
	if (state() == 0x18) {
		destroy();
		return;
	}
	apply_y_movement(ADDR_Data_60510);
}

void Potion::land()
{
	mem_.pos_y() = mem_.cur_obj_y();
	mem_.pos_x() = mem_.cur_obj_x();
	if (!hpos_block_unk1())
		return;
	mem_.cur_obj_y() = mem_.pos_y();
	destroy();
}

void Potion::drop()
{
	set_update(POTION_DROP_UPDATE);
	mem_.cur_obj_action() = 0x8f;
	flags() |= OBJFLAG_NO_COLLISION;
	dropping();
}

void Potion::dropping()
{
	if (state() == 0x18) {
		destroy();
		return;
	}
	apply_y_movement(ADDR_Data_60540);
	land();
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(MadSciensteinFunc), [](GB *gb) { MadScienstein(gb).start(); }},
	{OBJECT_UPDATE(MadSciensteinFunc__Init), [](GB *gb) { MadScienstein(gb).init(); }},
	{OBJECT_UPDATE(MadSciensteinFunc__Update), [](GB *gb) { MadScienstein(gb).update(); }},
	{OBJECT_UPDATE(InvisibilityPotionFunc_Left), [](GB *gb) { Potion(gb).fly_to(Potion::LEFT); }},
	{OBJECT_UPDATE(InvisibilityPotionFunc_Right), [](GB *gb) { Potion(gb).fly_to(Potion::RIGHT); }},
	{OBJECT_UPDATE(InvisibilityPotionFunc_Drop), [](GB *gb) { Potion(gb).drop(); }},
	{OBJECT_UPDATE(InvisibilityPotionFunc_Drop__Update), [](GB *gb) { Potion(gb).dropping(); }},
};

} // namespace wl3::level
