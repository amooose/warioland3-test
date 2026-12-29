// The tests' entry points into home/ow.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/ow.cpp"
#include "flags.hpp"
#include "hook.hpp"
#include "sprite_regs.hpp"

using namespace wl3::home;
namespace flags = wl3::flags;

// b = bank, hl = the duration, de = the frameset. Leaves hl at the object's
// start (the duration's 8-byte block) and bc at its state (+6); a and f
// are popped (the bank it came from; z, from the xor a before the push).
PORT_EX(UpdateOWAnimation, 0, 0)
{
	uint16_t duration = REG_HL(gb);
	if ((duration & 0xff) == 1) // no object's: the frame would be in the page before
		gb->test.unrealistic = true;
	uint8_t bank = wl3::state::Game(gb).rom_bank();
	int frame = update_ow_animation(gb, gb->cpu.b, wl3::SceneObject(gb, static_cast<uint16_t>(duration - 4)), REG_DE(gb));
	uint16_t hl = static_cast<uint16_t>(frame < 0 ? duration + 1 : duration - 2);
	if (frame >= 0)
		gb->cpu.d = static_cast<uint8_t>(frame);
	gb->cpu.h = static_cast<uint8_t>(hl >> 8);
	gb->cpu.l = hl & 0xf8;
	gb->cpu.b = gb->cpu.h;
	gb->cpu.c = static_cast<uint8_t>(gb->cpu.l + 6);
	gb->cpu.a = bank;
	gb->cpu.f = FLAG_Z;
}

// The far copies: hl and de past what was copied, b (or bc) 0; a and f are
// popped (the bank it came from, the entry's flags).
static void far_copied(GB *gb, uint8_t bank, uint16_t src, uint16_t dest, uint32_t n)
{
	SET_HL(gb, static_cast<uint16_t>(src + n));
	SET_DE(gb, static_cast<uint16_t>(dest + n));
	gb->cpu.b = 0;
	gb->cpu.a = bank;
}

// b = bank, hl = source, de = destination, c = count
PORT_EX(CopyFarBytes, 0, 0)
{
	uint8_t bank = wl3::state::Game(gb).rom_bank();
	uint16_t src = REG_HL(gb), dest = REG_DE(gb);
	copy_far_bytes(gb, gb->cpu.b, src, dest, gb->cpu.c);
	far_copied(gb, bank, src, dest, gb->cpu.c ? gb->cpu.c : 0x100);
}

// c = pages
PORT_EX(CopyFarBytes_Long, 0, 0)
{
	uint8_t bank = wl3::state::Game(gb).rom_bank();
	uint16_t src = REG_HL(gb), dest = REG_DE(gb);
	uint8_t pages = gb->cpu.c;
	copy_far_bytes_long(gb, gb->cpu.b, src, dest, pages);
	far_copied(gb, bank, src, dest, pages ? pages * 0x100u : 0x10000u);
	gb->cpu.c = 0;
}

PORT_EX(LoadFarTiles, 0, 0)
{
	uint8_t bank = wl3::state::Game(gb).rom_bank();
	uint16_t src = REG_HL(gb);
	load_far_tiles(gb, gb->cpu.b, src);
	far_copied(gb, bank, src, v0Tiles2, 0x80 * TILE_SIZE);
	gb->cpu.c = 0;
}

// after CopyHLToDE_Short to a temp palette buffer
static void far_pals_regs(GB *gb, uint8_t bank, uint16_t pals, uint16_t dest)
{
	SET_HL(gb, static_cast<uint16_t>(pals + 8 * PAL_SIZE));
	gb->cpu.d = dest >> 8;
	gb->cpu.e = static_cast<uint8_t>(dest + 8 * PAL_SIZE);
	gb->cpu.b = 0;
	gb->cpu.a = bank;
}

PORT_EX(LoadFarPalsToTempPals1, 0, 0)
{
	uint8_t bank = wl3::state::Game(gb).rom_bank();
	uint16_t pals = REG_HL(gb);
	load_far_pals_to_temp_pals1(gb, gb->cpu.b, pals);
	far_pals_regs(gb, bank, pals, wTempPals1);
}

PORT_EX(LoadFarPalsToTempPals2, 0, 0)
{
	uint8_t bank = wl3::state::Game(gb).rom_bank();
	uint16_t pals = REG_HL(gb);
	load_far_pals_to_temp_pals2(gb, gb->cpu.b, pals);
	far_pals_regs(gb, bank, pals, wTempPals2);
}

// hl = the state, a = the new one
PORT_EX(SetSceneObjState, 0, 0)
{
	uint16_t state_addr = REG_HL(gb);
	set_scene_obj_state(gb, state_addr, gb->cpu.a);
	SET_HL(gb, static_cast<uint16_t>(state_addr - 2));
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z; // xor a
}

// The sprite loaders leave LoadSprite's registers, then pop a (the bank
// they came from) and f (pushed after their last add, or the entry's).
static void ow_sprite_regs(GB *gb, uint8_t bank, uint8_t f, const SpriteEnd &end)
{
	set_sprite_regs(gb, end);
	gb->cpu.a = bank;
	gb->cpu.f = f;
}

// hl = the sprite's 4 bytes, b = the OAM data's bank, de = the OAM data
PORT_EX(LoadOWSprite, 0, 0)
{
	wl3::Memory mem(gb);
	uint16_t obj = REG_HL(gb);
	uint8_t bank = wl3::state::Game(gb).rom_bank();
	uint8_t f = flags::add(mem.sprite(obj).x(), 0x08);
	ow_sprite_regs(gb, bank, f, load_ow_sprite(gb, gb->cpu.b, REG_DE(gb), mem.sprite(obj).oam()));
}

PORT_EX(LoadOWSpriteWithScroll, 0, 0)
{
	wl3::Memory mem(gb);
	uint16_t obj = REG_HL(gb);
	uint8_t bank = wl3::state::Game(gb).rom_bank();
	uint8_t f = flags::add(static_cast<uint8_t>(mem.sprite(obj).x() - wl3::state::Screen(gb).scx()), 0x08);
	ow_sprite_regs(gb, bank, f, load_ow_sprite_with_scroll(gb, gb->cpu.b, REG_DE(gb), mem.sprite(obj).oam()));
}

// b = bank, hl = the OAM data
PORT_EX(LoadOWSpriteWithScroll_GotParams, 0, 0)
{
	uint8_t bank = wl3::state::Game(gb).rom_bank();
	ow_sprite_regs(gb, bank, gb->cpu.f, load_ow_sprite_got_params(gb, gb->cpu.b, REG_HL(gb)));
}

PORT_EX(PlayOverworldMusic, 0, 0)
{
	uint8_t night = wl3::state::Progress(gb).is_night();
	play_overworld_music(gb);
	gb->cpu.a = static_cast<uint8_t>(night ? MUSIC_OVERWORLD_NIGHT : MUSIC_OVERWORLD_DAY);
	gb->cpu.f = flags::and_(night);
}
