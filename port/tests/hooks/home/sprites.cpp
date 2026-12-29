// The tests' entry points into home/sprites.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/sprites.cpp"
#include "flags.hpp"
#include "hook.hpp"
#include "sprite_regs.hpp"

namespace wl3::home {

void set_sprite_regs(GB *gb, const SpriteEnd &end)
{
	const wl3::state::Sprites sprites(gb);
	gb->cpu.b = sprites.cur_sprite_y_coord();
	gb->cpu.c = sprites.cur_sprite_x_coord();
	SET_DE(gb, end.data);
	SET_HL(gb, static_cast<uint16_t>((wVirtualOAM & 0xff00) | end.oam));
	gb->cpu.a = end.full ? end.oam : 0x80;
	gb->cpu.f = end.full ? flags::cp(end.oam, OAM_SIZE) : flags::cp(0x80, 0x80);
}

namespace {

// An animation step's registers: hl where it last wrote (the offset, the
// duration on a reset, the duration again on a new frame), bc the entry,
// a and f from its last arithmetic
void anim_regs(GB *gb, const AnimStep &s, uint16_t offset, uint16_t duration, uint16_t duration2, int bank)
{
	if (!s.new_frame) {
		gb->cpu.a = s.value;
		gb->cpu.f = flags::sub(static_cast<uint8_t>(s.value + 1), 1);
		SET_HL(gb, offset);
		return;
	}
	SET_BC(gb, s.entry);
	if (s.reset) {
		SET_HL(gb, duration);
		gb->cpu.a = TRUE;
		gb->cpu.f = FLAG_Z; // xor a
		return;
	}
	SET_HL(gb, duration2);
	gb->cpu.a = bank < 0 ? RomPtr::mapped(gb, s.entry)[0] : RomPtr(gb, static_cast<uint8_t>(bank), s.entry)[0];
	gb->cpu.f = flags::add(s.value, 2);
}

} // namespace

void update_wario_animation_regs(GB *gb, int bank)
{
	const wl3::state::Wario wario(gb);
	gb->cpu.d = wario.frameset_ptr().hi();
	gb->cpu.e = wario.frameset_ptr().lo();
	anim_regs(gb, update_wario_animation(gb, bank), wAnimationFrame, wFrameDuration, wFrameDuration, bank);
}

} // namespace wl3::home

using namespace wl3::home;
namespace flags = wl3::flags;

PORT_EX(LoadSprite, 0, 0)
{
	set_sprite_regs(gb, load_sprite(gb, REG_HL(gb)));
}

// a and f are popped from the push before the bankswitch (the bank it came
// from, the flags of the visibility check)
PORT_EX(DrawWario, 0, 0)
{
	const wl3::state::Wario wario(gb);
	wl3::Memory mem(gb);
	bool invisible = wario.transformation() == TRANSFORMATION_INVISIBLE_WARIO;
	uint8_t bank = wl3::state::Game(gb).rom_bank();
	SpriteEnd end;
	if (draw_wario(gb, &end)) {
		set_sprite_regs(gb, end);
		gb->cpu.a = bank;
		gb->cpu.f = invisible ? flags::cp(0xf0, 0xf0) : flags::and_(0);
		return;
	}
	if (invisible) {
		SET_HL(gb, wInvisibleFrame);
		gb->cpu.a = wario.invisible_frame() & 0xf2;
		gb->cpu.f = flags::cp(gb->cpu.a, 0xf0);
	} else {
		gb->cpu.a = wario.invisible_frame();
		gb->cpu.f = flags::and_(gb->cpu.a);
	}
}

// hl = the object's frameset pointer (its high byte)
PORT_EX(UpdateObjAnim, 0, 0)
{
	uint16_t hl = REG_HL(gb);
	wl3::Memory mem(gb);
	gb->cpu.e = mem[hl];
	gb->cpu.d = mem[static_cast<uint16_t>(hl - 1)];
	// the asm walks the object's bytes with l alone, which only garbage
	// makes wrap in its page
	if (static_cast<uint8_t>(hl) < 5) {
		gb->test.unrealistic = true;
		return;
	}
	uint8_t *obj = wl3::stored_struct(gb, -1, static_cast<uint16_t>(hl - 5), 6); // its frame on
	AnimStep step = step_animation(gb, {REG_DE(gb), obj[0], obj[2], obj[3], wl3::state::ActionHelp(gb).obj_anim_was_reset()});
	uint16_t offset = static_cast<uint16_t>(hl - 3), duration = static_cast<uint16_t>(hl - 2);
	anim_regs(gb, step, offset, duration, duration, -1);
}

PORT_EX(UpdateWarioAnimation, 0, 0)
{
	wl3::home::update_wario_animation_regs(gb, -1);
}

PORT_EX(Func_e31, 0, 0)
{
	uint16_t block = REG_HL(gb);
	wl3::Memory mem(gb);
	// the entry's first byte (not read back: the entry can overlap wc19e)
	gb->cpu.b = static_cast<uint8_t>(((wl3::state::Blocks(gb).block_ptr_bank() - 1) << 5) + (block >> 8));
	uint8_t at = queue_block_update(gb, block);
	uint16_t entry = static_cast<uint16_t>(wc18e + at);
	gb->cpu.c = static_cast<uint8_t>(block);
	gb->cpu.d = 0;
	gb->cpu.e = at;
	SET_HL(gb, static_cast<uint16_t>(entry + 1));
	gb->cpu.a = wl3::state::VBlank(gb).changed_blocks_end();
	gb->cpu.f = flags::and_(gb->cpu.a);
}

// Func_e31 for an object on screen
PORT_EX(Func_e2b, 0, 0)
{
	uint8_t obj_flags = wl3::state::Object(gb).flags();
	if (!(obj_flags & (1 << OBJFLAG_ON_SCREEN_F))) {
		gb->cpu.a = obj_flags;
		gb->cpu.f = flags::bit(gb->cpu.f, obj_flags, OBJFLAG_ON_SCREEN_F);
		return;
	}
	port_Func_e31(gb);
}

PORT_EX(SaveBackupVRAM, 0, 0)
{
	save_backup_vram(gb);
	SET_HL(gb, v1Tiles2 + 0x1000);
	SET_DE(gb, w7d000 + 0x1000);
	SET_BC(gb, 0);
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z; // xor a
}

PORT_EX(LoadBackupVRAM, 0, 0)
{
	load_backup_vram(gb);
	SET_HL(gb, w7d000 + 0x1000);
	SET_DE(gb, v1Tiles2 + 0x1000);
	SET_BC(gb, 0);
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z; // xor a
}

// a is popped from the push before the bankswitch (the bank it came from),
// f from the last add before it (x + OAM_X_OFS, read before the sprite,
// which can overwrite it, is drawn)
static uint8_t x_add_flags(GB *gb, uint16_t obj)
{
	return flags::add(wl3::Memory(gb)[static_cast<uint16_t>(obj + 1)], OAM_X_OFS);
}

static void loaded_sprite_regs(GB *gb, uint8_t bank, uint8_t f, const SpriteEnd &end)
{
	set_sprite_regs(gb, end);
	gb->cpu.a = bank;
	gb->cpu.f = f;
}

PORT_EX(LoadGameOverSprite, 0, 0)
{
	uint16_t obj = REG_HL(gb);
	uint8_t bank = wl3::state::Game(gb).rom_bank();
	uint8_t f = x_add_flags(gb, obj);
	loaded_sprite_regs(gb, bank, f, load_game_over_sprite(gb, wl3::Memory(gb).sprite(obj).oam()));
}

PORT_EX(LoadCreditsMusicBoxSprite, 0, 0)
{
	uint16_t obj = REG_HL(gb);
	uint8_t bank = wl3::state::Game(gb).rom_bank();
	uint8_t f = x_add_flags(gb, obj);
	loaded_sprite_regs(gb, bank, f, load_credits_music_box_sprite(gb, wl3::Memory(gb).sprite(obj).oam()));
}

PORT_EX(LoadWarioGfx, 0, 0)
{
	load_wario_gfx(gb);
	gb->cpu.a = TRUE;
}

// hl = the duration, de = the frameset; c = TRUE when it started over
PORT_EX(UpdateGolfObjectAnimation, 0, 0)
{
	wl3::Memory mem(gb);
	uint16_t duration = REG_HL(gb), frameset = REG_DE(gb);
	uint8_t left = static_cast<uint8_t>(mem[duration] - 1);
	uint8_t offset = mem[static_cast<uint16_t>(duration + 1)];
	uint16_t entry = static_cast<uint16_t>(frameset + offset);
	uint8_t next_duration = 0;
	bool over = update_golf_object_animation(gb, frameset, wl3::stored_struct(gb, -1, duration, 3), &next_duration);
	gb->cpu.c = 0;
	if (left != 0xff) {
		gb->cpu.a = left;
		gb->cpu.f = flags::sub(static_cast<uint8_t>(left + 1), 1);
		SET_HL(gb, static_cast<uint16_t>(duration + 1));
		return;
	}
	SET_HL(gb, duration);
	if (over) {
		gb->cpu.b = static_cast<uint8_t>(entry >> 8);
		gb->cpu.c = 1;
		SET_DE(gb, static_cast<uint16_t>(frameset + 1));
		gb->cpu.a = next_duration;
		gb->cpu.f = flags::cp(0xff, 0xff);
		return;
	}
	gb->cpu.b = static_cast<uint8_t>((entry + 1) >> 8);
	gb->cpu.a = next_duration;
	gb->cpu.f = flags::add(offset, 2);
}

// hl = the golf object's sprite
PORT_EX(LoadGolfSprite, 0, 0)
{
	set_sprite_regs(gb, load_golf_sprite(gb, wl3::Memory(gb).sprite(REG_HL(gb)).oam(), static_cast<uint8_t>(gb->rom_bank))); // the bank mapped
}
