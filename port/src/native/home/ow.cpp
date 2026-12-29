// Home's overworld helpers; see ow.hpp.
#include "ow.hpp"

#include "memory.hpp"
#include "pals.hpp"

namespace wl3::home {

namespace {

// wCurSprite*'s position: a sprite's y and x plus OAM's offsets, less the
// scroll for a position on the BG map
void set_cur_sprite(GB *gb, const uint8_t *sprite, uint8_t scy, uint8_t scx)
{
	const state::Sprites sprites(gb);
	sprites.cur_sprite_y_coord() = static_cast<uint8_t>(sprite[0] - scy + 0x10);
	sprites.cur_sprite_x_coord() = static_cast<uint8_t>(sprite[1] - scx + 0x08);
	sprites.cur_sprite_frame() = sprite[2];
	sprites.cur_sprite_attributes() = sprite[3];
}

} // namespace

int update_ow_animation(GB *gb, uint8_t bank, const SceneObject &obj, uint16_t frameset)
{
	const state::Map map(gb);
	map.animation_finished() = 0;
	if (obj.duration()--)
		return -1;
	uint8_t offset = obj.frameset_offset();
	uint16_t entry = static_cast<uint16_t>(frameset + offset);
	auto rom = [&](uint16_t addr) { return RomPtr(gb, bank, addr)[0]; }; // the frameset, in bank
	uint8_t frame = rom(entry);
	if (frame == 0xff) { // the end: start over
		map.animation_finished() = frame;
		entry = frameset;
		frame = rom(frameset);
		offset = 0;
	}
	obj.frameset_offset() = static_cast<uint8_t>(offset + 2);
	obj.duration() = static_cast<uint8_t>(rom(static_cast<uint16_t>(entry + 1)) - 1);
	obj.frame() = frame;
	return frame;
}

void copy_far_bytes(GB *gb, uint8_t bank, uint16_t src, Place dest, uint8_t count)
{
	copy(gb, RomPtr(gb, bank, src), dest, count ? count : 0x100);
}

void copy_far_bytes_long(GB *gb, uint8_t bank, uint16_t src, Place dest, uint8_t pages)
{
	copy(gb, RomPtr(gb, bank, src), dest, pages ? pages * 0x100u : 0x10000u);
}

void load_far_tiles(GB *gb, uint8_t bank, uint16_t src)
{
	copy(gb, RomPtr(gb, bank, src), v0Tiles2, 0x80 * TILE_SIZE);
}

void load_far_pals_to_temp_pals1(GB *gb, uint8_t bank, uint16_t pals)
{
	copy_short(gb, RomPtr(gb, bank, pals), state::Screen(gb).bg_pals(), 8 * PAL_SIZE);
}

void load_far_pals_to_temp_pals2(GB *gb, uint8_t bank, uint16_t pals)
{
	copy_short(gb, RomPtr(gb, bank, pals), state::Screen(gb).ob_pals(), 8 * PAL_SIZE);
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
	set_cur_sprite(gb, sprite, 0, 0);
	return load_sprite(gb, RomPtr(gb, bank, table));
}

SpriteEnd load_ow_sprite_with_scroll(GB *gb, uint8_t bank, uint16_t table, const uint8_t *sprite)
{
	const state::Screen screen(gb);
	set_cur_sprite(gb, sprite, screen.scy(), screen.scx());
	return load_ow_sprite_got_params(gb, bank, table);
}

SpriteEnd load_ow_sprite_got_params(GB *gb, uint8_t bank, uint16_t table)
{
	return load_sprite(gb, RomPtr(gb, bank, table));
}

// a byte per 8 treasures, bit by the treasure's low 3 bits
bool is_treasure_collected(GB *gb, uint8_t treasure)
{
	return state::Progress(gb).treasures_collected(treasure / 8) >> (treasure & 7) & 1;
}

void play_overworld_music(GB *gb)
{
	const state::Progress progress(gb);
	const state::Sound sound(gb);
	uint16_t music = progress.is_night() ? MUSIC_OVERWORLD_NIGHT : MUSIC_OVERWORLD_DAY;
	sound.music_id_backup().hi() = sound.music().hi() = static_cast<uint8_t>(music >> 8);
	sound.music_id_backup().lo() = sound.music().lo() = static_cast<uint8_t>(music);
}

} // namespace wl3::home
