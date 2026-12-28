// Home's overworld helpers; see ow.hpp.
#include "ow.hpp"

#include "memory.hpp"
#include "pals.hpp"

namespace wl3::home {

namespace {

// ld a, [wROMBank] / push af / ld a, b / bankswitch ... pop af / bankswitch
template <class F>
auto in_bank(GB *gb, uint8_t bank, uint16_t routine, F fn)
{
	uint8_t saved = Memory(gb).rom_bank();
	bankswitch(gb, bank, routine);
	auto result = fn();
	bankswitch(gb, saved, routine);
	return result;
}

// wCurSprite*'s position: a sprite's y and x plus OAM's offsets, less the
// scroll for a position on the BG map
void set_cur_sprite(Memory mem, const uint8_t *sprite, uint8_t scy, uint8_t scx)
{
	mem.cur_sprite_y_coord() = static_cast<uint8_t>(sprite[0] - scy + 0x10);
	mem.cur_sprite_x_coord() = static_cast<uint8_t>(sprite[1] - scx + 0x08);
	mem.cur_sprite_frame() = sprite[2];
	mem.cur_sprite_attributes() = sprite[3];
}

} // namespace

int update_ow_animation(GB *gb, uint8_t bank, const SceneObject &obj, uint16_t frameset)
{
	Memory mem(gb);
	mem.ow_animation_finished() = 0;
	return in_bank(gb, bank, ADDR_UpdateOWAnimation, [&] {
		if (obj.duration()--)
			return -1;
		uint8_t offset = obj.frameset_offset();
		uint16_t entry = static_cast<uint16_t>(frameset + offset);
		auto rom = [&](uint16_t addr) { return RomPtr(gb, bank, addr)[0]; }; // the frameset, in bank
		uint8_t frame = rom(entry);
		if (frame == 0xff) { // the end: start over
			mem.ow_animation_finished() = frame;
			entry = frameset;
			frame = rom(frameset);
			offset = 0;
		}
		obj.frameset_offset() = static_cast<uint8_t>(offset + 2);
		obj.duration() = static_cast<uint8_t>(rom(static_cast<uint16_t>(entry + 1)) - 1);
		obj.frame() = frame;
		return static_cast<int>(frame);
	});
}

void copy_far_bytes(GB *gb, uint8_t bank, uint16_t src, Place dest, uint8_t count)
{
	in_bank(gb, bank, ADDR_CopyFarBytes, [&] { return copy(gb, RomPtr(gb, bank, src), dest, count ? count : 0x100); });
}

void copy_far_bytes_long(GB *gb, uint8_t bank, uint16_t src, Place dest, uint8_t pages)
{
	in_bank(gb, bank, ADDR_CopyFarBytes_Long, [&] { return copy(gb, RomPtr(gb, bank, src), dest, pages ? pages * 0x100u : 0x10000u); });
}

void load_far_tiles(GB *gb, uint8_t bank, uint16_t src)
{
	in_bank(gb, bank, ADDR_LoadFarTiles, [&] { return copy(gb, RomPtr(gb, bank, src), v0Tiles2, 0x80 * TILE_SIZE); });
}

void load_far_pals_to_temp_pals1(GB *gb, uint8_t bank, uint16_t pals)
{
	in_bank(gb, bank, ADDR_LoadFarPalsToTempPals1, [&] { return copy_short(gb, RomPtr(gb, bank, pals), GameState(gb).bg_pals(), 8 * PAL_SIZE); });
}

void load_far_pals_to_temp_pals2(GB *gb, uint8_t bank, uint16_t pals)
{
	in_bank(gb, bank, ADDR_LoadFarPalsToTempPals2, [&] { return copy_short(gb, RomPtr(gb, bank, pals), GameState(gb).ob_pals(), 8 * PAL_SIZE); });
}

void set_scene_obj_state(GB *gb, uint16_t state_addr, uint8_t state)
{
	Memory mem(gb);
	mem[state_addr] = state;
	mem[static_cast<uint16_t>(state_addr - 1)] = 0;
	mem[static_cast<uint16_t>(state_addr - 2)] = 0;
}

SpriteEnd load_ow_sprite(GB *gb, uint8_t bank, uint16_t table, const uint8_t *sprite)
{
	set_cur_sprite(Memory(gb), sprite, 0, 0);
	return in_bank(gb, bank, ADDR_LoadOWSprite, [&] { return load_sprite(gb, RomPtr(gb, bank, table)); });
}

SpriteEnd load_ow_sprite_with_scroll(GB *gb, uint8_t bank, uint16_t table, const uint8_t *sprite)
{
	Memory mem(gb);
	set_cur_sprite(mem, sprite, mem.scy(), mem.scx());
	return load_ow_sprite_got_params(gb, bank, table);
}

SpriteEnd load_ow_sprite_got_params(GB *gb, uint8_t bank, uint16_t table)
{
	return in_bank(gb, bank, ADDR_LoadOWSpriteWithScroll_GotParams, [&] { return load_sprite(gb, RomPtr(gb, bank, table)); });
}

// a byte per 8 treasures, bit by the treasure's low 3 bits
bool is_treasure_collected(GB *gb, uint8_t treasure)
{
	return GameState(gb).treasures_collected(treasure / 8) >> (treasure & 7) & 1;
}

void play_overworld_music(GB *gb)
{
	Memory mem(gb);
	uint16_t music = mem.is_night() ? MUSIC_OVERWORLD_NIGHT : MUSIC_OVERWORLD_DAY;
	mem.music_id_backup().hi() = mem.music().hi() = static_cast<uint8_t>(music >> 8);
	mem.music_id_backup().lo() = mem.music().lo() = static_cast<uint8_t>(music);
}

} // namespace wl3::home
