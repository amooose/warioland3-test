// The scenes' objects in bank2b (the epilogue's, the temple's and the
// prologue's), each a state machine over a table of animations. See
// overworld.hpp.
#include "scene_sprites.hpp"
#include "overworld.hpp"

namespace wl3::overworld {

namespace {

// The framesets' and sprites' banks
constexpr uint8_t CREDITS_OAM = BANK_OAM_15e44a; // BANK("Credits OAM")
constexpr uint8_t OBJECT_FRAMESETS = 0x1a; // BANK("Object Framesets")
constexpr uint8_t TITLE_GFX = 0x01; // BANK("Title Gfx")
constexpr uint8_t OVERWORLD_OAM_1 = 0x2a; // BANK("Overworld OAM 1")

constexpr uint8_t STAY = 0xff;

enum class Special : uint8_t {
	PLAIN,
	SFX_138_EVERY_30, // Func_ac0b6.PlaySFXEvery30Frames
	SFX_08E_EVERY_48, // Func_ac0b6.Func_ac1e9
	SFX_11A_EVERY_40, // Func_ac0b6.Func_ac207: on the first frame of each 40
	CARRY, // Func_ac0b6.Func_ac1c3: following Wario's carrying
	SFX_0F3_AT_END, // Func_ac409.Func_ac479
	SFX_0F4_AT_END, // Func_ac409.Func_ac493
};

struct ObjAnim {
	uint16_t frameset;
	uint8_t anim_bank; // UpdateOWAnimation's
	uint16_t oam;
	uint8_t oam_bank;
	bool scroll; // LoadOWSpriteWithScroll, or LoadOWSprite
	uint8_t next; // the state at the animation's end (and a frame of it), or STAY
	Special special;
};

constexpr ObjAnim NO_ANIM = {0, 0, 0, 0, false, STAY, Special::PLAIN};
// Func_ac056: the same in each
constexpr ObjAnim FUNC_AC056 = {ADDR_Frameset_76ca, TITLE_GFX, ADDR_OAM_75c3, BANK_OAM_75c3, false, STAY, Special::PLAIN};

constexpr ObjAnim credits(uint16_t frameset, uint8_t next = STAY, Special special = Special::PLAIN)
{
	return {frameset, CREDITS_OAM, ADDR_OAM_15e97d, CREDITS_OAM, true, next, special};
}

// Func_ac0b6: the epilogue's objects (and the prologue's text arrow)
constexpr ObjAnim EPILOGUE_ANIMS[] = {
	NO_ANIM, FUNC_AC056,
	credits(ADDR_Frameset_15ed91), credits(ADDR_Frameset_15ed94), credits(ADDR_Frameset_15ed97),
	credits(ADDR_Frameset_15ed9a), credits(ADDR_Frameset_15ed9d, 0x0a), credits(ADDR_Frameset_15edb3),
	credits(ADDR_Frameset_15eda6, STAY, Special::SFX_138_EVERY_30),
	credits(ADDR_Frameset_15edc0), credits(ADDR_Frameset_15edc3), credits(ADDR_Frameset_15edc6, 0x0a),
	credits(ADDR_Frameset_15ede9, 0x0b), credits(ADDR_Frameset_15edf2, 0x0a), credits(ADDR_Frameset_15ee0f, 0x0a),
	credits(ADDR_Frameset_15ee1e, 0x17), credits(ADDR_Frameset_15ee3b, 0x0a), credits(ADDR_Frameset_15ee44),
	credits(ADDR_Frameset_15ee57), credits(ADDR_Frameset_15ee64, STAY, Special::CARRY),
	credits(ADDR_Frameset_15ee67), credits(ADDR_Frameset_15ee70),
	credits(ADDR_Frameset_15ee79, STAY, Special::SFX_08E_EVERY_48),
	credits(ADDR_Frameset_15ee82, STAY, Special::SFX_11A_EVERY_40),
	{ADDR_Frameset_681d2, OBJECT_FRAMESETS, ADDR_OAM_18007b, BANK_OAM_18007b, true, STAY, Special::PLAIN},
	{ADDR_Frameset_68b12, OBJECT_FRAMESETS, ADDR_OAM_18422f, BANK_OAM_18422f, true, STAY, Special::PLAIN},
	{ADDR_Frameset_68562, OBJECT_FRAMESETS, ADDR_OAM_180ea7, BANK_OAM_180ea7, true, STAY, Special::PLAIN},
	credits(ADDR_Frameset_15ee87), credits(ADDR_Frameset_15ee8a),
};

constexpr ObjAnim temple(uint16_t frameset, bool scroll = true)
{
	return {frameset, CREDITS_OAM, ADDR_OAM_15e813, CREDITS_OAM, scroll, STAY, Special::PLAIN};
}
constexpr ObjAnim temple_big(uint16_t frameset, uint8_t next = STAY)
{
	return {frameset, CREDITS_OAM, ADDR_OAM_18c88a, BANK_OAM_18c88a, true, next, Special::PLAIN};
}

// UpdateTempleSceneObjAnimation: the temple's objects
constexpr ObjAnim TEMPLE_ANIMS[] = {
	NO_ANIM, FUNC_AC056,
	{ADDR_Frameset_15e796, CREDITS_OAM, ADDR_OAM_1644a, CREDITS_OAM, true, 0x00, Special::PLAIN},
	temple(ADDR_Frameset_15e89c), temple(ADDR_Frameset_15e89f), temple(ADDR_Frameset_15e8a2),
	temple(ADDR_Frameset_15e8a5), temple(ADDR_Frameset_15e8a8), temple(ADDR_Frameset_15e88d),
	temple(ADDR_Frameset_15e896, false), temple(ADDR_Frameset_15e893, false), temple(ADDR_Frameset_15e890, false),
	temple(ADDR_Frameset_15e899, false),
	temple_big(ADDR_Frameset_15e8ab), temple_big(ADDR_Frameset_15e8b0),
	temple_big(ADDR_Frameset_15e8b0, 0x0d), temple_big(ADDR_Frameset_15e8ab, 0x0e),
	temple_big(ADDR_Frameset_15e932), temple_big(ADDR_Frameset_15e95c),
};

constexpr ObjAnim prologue(uint16_t frameset, uint8_t next = STAY, Special special = Special::PLAIN)
{
	return {frameset, CREDITS_OAM, ADDR_OAM_15e44a, CREDITS_OAM, true, next, special};
}

// Func_ac409: the prologue's objects
constexpr ObjAnim PROLOGUE_ANIMS[] = {
	NO_ANIM, FUNC_AC056,
	prologue(ADDR_Frameset_15e741), prologue(ADDR_Frameset_15e748), prologue(ADDR_Frameset_15e74b),
	prologue(ADDR_Frameset_15e774), prologue(ADDR_Frameset_15e77d), prologue(ADDR_Frameset_15e780),
	prologue(ADDR_Frameset_15e793), prologue(ADDR_Frameset_15e7a3),
	prologue(ADDR_Frameset_15e7a6, STAY, Special::SFX_0F3_AT_END), prologue(ADDR_Frameset_15e7b7),
	prologue(ADDR_Frameset_15e7c4, STAY, Special::SFX_0F4_AT_END), prologue(ADDR_Frameset_15e7ed),
	prologue(ADDR_Frameset_15e7b7, 0x00), prologue(ADDR_Frameset_15e783), prologue(ADDR_Frameset_15e78a, 0x00),
	prologue(ADDR_Frameset_15e796, 0x00), prologue(ADDR_Frameset_15e7f0), prologue(ADDR_Frameset_15e7f5),
	{ADDR_Frameset_aad0b, OVERWORLD_OAM_1, ADDR_OAM_aab5c, BANK_OAM_aab5c, true, 0x00, Special::PLAIN},
	prologue(ADDR_Frameset_15e7fa, 0x16), prologue(ADDR_Frameset_15e801), prologue(ADDR_Frameset_15e80a),
};

struct Machine {
	const ObjAnim *anims;
	uint8_t count;
};

constexpr Machine EPILOGUE_MACHINE = {EPILOGUE_ANIMS, sizeof(EPILOGUE_ANIMS) / sizeof(EPILOGUE_ANIMS[0])};
constexpr Machine TEMPLE_MACHINE = {TEMPLE_ANIMS, sizeof(TEMPLE_ANIMS) / sizeof(TEMPLE_ANIMS[0])};
constexpr Machine PROLOGUE_MACHINE = {PROLOGUE_ANIMS, sizeof(PROLOGUE_ANIMS) / sizeof(PROLOGUE_ANIMS[0])};

} // namespace

void SceneSprites::run(const void *machine_ptr, SceneObject obj)
{
	const Machine &machine = *static_cast<const Machine *>(machine_ptr);
	uint8_t state = obj.state();
	if (state >= machine.count) {
		unrealistic();
		return;
	}
	if (!state)
		return;
	const ObjAnim &anim = machine.anims[state];
	// Func_ac000 and the like: the animation
	home::update_ow_animation(gb_, anim.anim_bank, static_cast<uint16_t>(obj.addr() + 4), anim.frameset);
	uint8_t &unk7 = obj.unk7();
	switch (anim.special) {
	case Special::SFX_138_EVERY_30:
		++unk7;
		if (unk7 >= 30) {
			unk7 = 0;
			play_sfx(mem_, SFX_138);
		}
		break;
	case Special::SFX_08E_EVERY_48:
		++unk7;
		if (unk7 >= 0x30) {
			unk7 = 0;
			play_sfx(mem_, SFX_08E);
		}
		break;
	case Special::SFX_11A_EVERY_40:
		++unk7;
		if (unk7 == 0x01)
			play_sfx(mem_, SFX_11A);
		else if (unk7 >= 0x28)
			unk7 = 0;
		break;
	case Special::CARRY:
		carry(obj);
		break;
	default:
		break;
	}

	if (anim.next != STAY && mem_.ow_animation_finished() == 0xff) { // SetObjStateIfAnimationIsFinished
		obj.start(anim.next);
		run(machine_ptr, obj);
		return;
	}
	if (anim.scroll)
		home::load_ow_sprite_with_scroll(gb_, anim.oam_bank, anim.oam, obj.addr());
	else
		home::load_ow_sprite(gb_, anim.oam_bank, anim.oam, obj.addr());
	if (mem_.ow_animation_finished() == 0xff) {
		if (anim.special == Special::SFX_0F3_AT_END)
			play_sfx(mem_, SFX_0F3);
		else if (anim.special == Special::SFX_0F4_AT_END)
			play_sfx(mem_, SFX_0F4);
	}
}

// Func_ac0b6.Func_ac1c3: the carried object (unk7 its phase) bobs as
// Wario walks, and follows his hands as he picks it up
void SceneSprites::carry(SceneObject obj)
{
	uint8_t &phase = obj.unk7();
	uint8_t frame = mem_.scene_wario_frame();
	switch (mem_.scene_wario_state()) {
	case SCENEWARIO_CARRY_WALK: { // .asm_ac254
		if (phase > 1)
			return;
		uint8_t at = phase ? 26 : 25;
		if (frame != at)
			return;
		int8_t dy = phase ? 1 : -1;
		phase = phase ^ 1;
		obj.y() += static_cast<uint8_t>(dy);
		return;
	}
	case SCENEWARIO_PICKUP: { // .asm_ac275
		uint8_t p = phase;
		if (p == 0x80)
			return;
		static constexpr struct {
			uint8_t frame, dy, dx;
		} HANDS[] = {{0x00, 0xfc, 0xea}, {0x01, 0xf0, 0xec}, {0x02, 0xde, 0xf9}};
		uint8_t i = p < 2 ? p : 2;
		if (frame != HANDS[i].frame)
			return;
		phase = i == 2 ? 0x80 : static_cast<uint8_t>(p + 1);
		obj.y() = static_cast<uint8_t>(mem_.scene_wario_y_coord() + HANDS[i].dy);
		obj.x() = static_cast<uint8_t>(mem_.scene_wario_x_coord() + HANDS[i].dx);
		return;
	}
	default:
		return;
	}
}

void SceneSprites::epilogue_obj(SceneObject obj) { run(&EPILOGUE_MACHINE, obj); }
void SceneSprites::temple_obj(SceneObject obj) { run(&TEMPLE_MACHINE, obj); }
void SceneSprites::prologue_obj(SceneObject obj) { run(&PROLOGUE_MACHINE, obj); }

// Func_ac074 / Func_ac080: the epilogue's
void SceneSprites::epilogue_front_objs()
{
	for (const SceneObject obj : {cur_object(), object(1)})
		epilogue_obj(obj);
}

void SceneSprites::epilogue_back_objs()
{
	for (const SceneObject obj : {object(5), object(6), object(7), object(8),
		object(9), object(10), object(11), object(12), object(13)})
		epilogue_obj(obj);
}

// Func_ac2b2 / UpdateTempleSceneObjs: the temple's
void SceneSprites::temple_front_objs()
{
	for (const SceneObject obj : {cur_object(), object(1), object(2)})
		temple_obj(obj);
}

void SceneSprites::temple_back_objs()
{
	for (const SceneObject obj : {object(3), object(4), object(7), object(8),
		object(9), object(10), object(11), object(12), object(13),
		object(14), object(15)})
		temple_obj(obj);
}

// UpdatePrologueSceneObjects / Func_ac3fd: the prologue's
void SceneSprites::prologue_front_objs()
{
	for (const SceneObject obj : {cur_object(), object(1), object(2), object(3),
		object(4), object(5)})
		prologue_obj(obj);
}

void SceneSprites::prologue_back_objs()
{
	for (const SceneObject obj : {object(8), object(9)})
		prologue_obj(obj);
}

} // namespace wl3::overworld

using wl3::overworld::SceneSprites;

PORT_EX(Func_ac074, 0, ALL_REGISTERS) { SceneSprites(gb).epilogue_front_objs(); }
PORT_EX(Func_ac080, 0, ALL_REGISTERS) { SceneSprites(gb).epilogue_back_objs(); }
PORT_EX(Func_ac2b2, 0, ALL_REGISTERS) { SceneSprites(gb).temple_front_objs(); }
PORT_EX(UpdateTempleSceneObjs, 0, ALL_REGISTERS) { SceneSprites(gb).temple_back_objs(); }
PORT_EX(UpdatePrologueSceneObjects, 0, ALL_REGISTERS) { SceneSprites(gb).prologue_front_objs(); }
PORT_EX(Func_ac3fd, 0, ALL_REGISTERS) { SceneSprites(gb).prologue_back_objs(); }
// bc: a scene object's state (wCurSceneObj's to wSceneObj15's), else a
// fuzzed one no caller passes
static void run_obj(GB *gb, void (SceneSprites::*run)(wl3::SceneObject))
{
	uint16_t state = REG_BC(gb);
	if (state < wCurSceneObjState || state >= wSceneObjsEnd || (state & 7) != (wCurSceneObjState & 7)) {
		gb->test.unrealistic = true;
		return;
	}
	(SceneSprites(gb).*run)(wl3::Memory(gb).scene_object_at(static_cast<uint16_t>(state - 6)));
}
PORT_EX(Func_ac0b6, 0, ALL_REGISTERS) { run_obj(gb, &SceneSprites::epilogue_obj); }
PORT_EX(UpdateTempleSceneObjAnimation, 0, ALL_REGISTERS) { run_obj(gb, &SceneSprites::temple_obj); }
PORT_EX(Func_ac409, 0, ALL_REGISTERS) { run_obj(gb, &SceneSprites::prologue_obj); }

// Only the machines above run these.
PORT_COVERED(Func_ac000);
PORT_COVERED(Func_ac00b);
PORT_COVERED(Func_ac016);
PORT_COVERED(Func_ac021);
PORT_COVERED(Func_ac02c);
PORT_COVERED(Func_ac037);
PORT_COVERED(Func_ac042);
PORT_COVERED(Func_ac047);
PORT_COVERED(Func_ac04c);
PORT_COVERED(Func_ac051);
PORT_COVERED(Func_ac056);
PORT_COVERED(SetObjStateIfAnimationIsFinished);
