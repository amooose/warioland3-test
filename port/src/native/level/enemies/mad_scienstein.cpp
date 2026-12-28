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

	static constexpr uint16_t INIT = ADDR_MadSciensteinFunc + 0x0a; // .Init
	static constexpr uint16_t UPDATE = ADDR_MadSciensteinFunc + 0x1e; // .Update
	static constexpr uint16_t POTION_DROP_UPDATE = ADDR_InvisibilityPotionFunc_Drop + 0x11; // .Update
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

	void fly(uint16_t page); // InvisibilityPotionFunc
	void fly_after(uint16_t move) { call_home(move); fly(wCurObjFlags & 0xff00); } // InvisibilityPotionFunc_Left / _Right
	void destroy() { routines_.in_bank(BANK_VanishObject_NoSFX, ADDR_VanishObject_NoSFX, [&] { SharedStates(gb_).vanish(false); }); } // DestroyInvisibilityPotion
	void land(); // Func_45453
	void drop(); // InvisibilityPotionFunc_Drop
	void dropping(); // InvisibilityPotionFunc_Drop.Update

private:
	static constexpr uint16_t POTION_DROP_UPDATE = ADDR_InvisibilityPotionFunc_Drop + 0x11; // .Update
};

void Potion::fly(uint16_t page)
{
	mem_.object(page).flags() |= OBJFLAG_NO_COLLISION;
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

} // namespace wl3::level

using wl3::level::MadScienstein;
using wl3::level::Potion;

PORT_EX(MadSciensteinFunc, 0, ALL_REGISTERS) { MadScienstein(gb).start(); }
PORT_LOCAL_EX(MadSciensteinFunc, Init, 0, ALL_REGISTERS) { MadScienstein(gb).init(); }
PORT_LOCAL_EX(MadSciensteinFunc, Update, 0, ALL_REGISTERS) { MadScienstein(gb).update(); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_44e18, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_VANISH_TOUCH); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_44e50, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_5A); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_44eaa, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_2B); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_44eda, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_5B); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_44f89, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_2C); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_44fbf, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_5C); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_44fd9, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45018, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45034, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45054, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45140, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_4515d, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_BUMP_LEFT); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45186, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_451bc, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_BUMP_RIGHT); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_451e5, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45202, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45210, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_4522d, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_4523b, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45243, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_4526b, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_4527a, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45294, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_452a2, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_452af, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_452cb, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_452f7, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45301, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_4532e, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45338, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45342, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45366, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_453a6, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_453b9, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_453cc, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_453e8, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_453f8, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45414, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45425, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_12); }

PORT_EX(InvisibilityPotionFunc_Left, 0, ALL_REGISTERS) { Potion(gb).fly_after(ADDR_MoveObjectLeft_Fast); }
PORT_EX(InvisibilityPotionFunc_Right, 0, ALL_REGISTERS) { Potion(gb).fly_after(ADDR_MoveObjectRight_Fast); }
PORT_EX(InvisibilityPotionFunc, 0, ALL_REGISTERS) { Potion(gb).fly(gb->cpu.h << 8); }
PORT_EX(DestroyInvisibilityPotion, 0, ALL_REGISTERS) { Potion(gb).destroy(); }
PORT_EX(Func_45453, 0, ALL_REGISTERS) { Potion(gb).land(); }
PORT_EX(InvisibilityPotionFunc_Drop, 0, ALL_REGISTERS) { Potion(gb).drop(); }
PORT_LOCAL_EX(InvisibilityPotionFunc_Drop, Update, 0, ALL_REGISTERS) { Potion(gb).dropping(); }
