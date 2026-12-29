// Home's sprite, animation and VRAM backup routines; see sprites.hpp.
#include "sprites.hpp"

#include "memory.hpp"
#include "../data/home/sprites.hpp"
#include "../../coop/coop.hpp"

namespace wl3::home {

SpriteEnd load_sprite(GB *gb, RomPtr table)
{
	const state::Sprites sprites(gb);
	RomPtr data = table.with_addr(table.word(static_cast<uint8_t>(sprites.cur_sprite_frame() * 2)));
	uint8_t y = sprites.cur_sprite_y_coord(), x = sprites.cur_sprite_x_coord();
	uint8_t oam = sprites.virtual_oam_byte_size();
	for (;;) {
		if (oam >= OAM_SIZE)
			return {data.addr(), oam, true};
		if (*data == 0x80)
			return {data.addr(), oam, false};
		uint8_t *sprite = &sprites.virtual_oam() + oam;
		sprite[0] = static_cast<uint8_t>(data[0] + y);
		sprite[1] = static_cast<uint8_t>(data[1] + x);
		sprite[2] = data[2];
		sprite[3] = static_cast<uint8_t>(data[3] ^ sprites.cur_sprite_attributes());
		data += 4;
		oam = static_cast<uint8_t>(oam + 4);
		sprites.virtual_oam_byte_size() = oam;
	}
}

static bool draw_wario_sprite(GB *gb, SpriteEnd *end)
{
	const state::Wario wario(gb);
	const state::Game game(gb);
	const state::Sprites sprites(gb);
	if (wario.transformation() == TRANSFORMATION_INVISIBLE_WARIO) {
		// seen while the counter's upper 4 bits are set and bit 2 is clear
		uint8_t frame = ++wario.invisible_frame();
		if ((frame & 0xf2) != 0xf0)
			return false;
	} else if (wario.invisible_frame()) { // invincible: blinking
		return false;
	}
	game.temp_bank() = wario.oam_bank();
	uint16_t table = wario.oam_ptr();
	sprites.cur_sprite_y_coord() = wario.screen_y_pos();
	sprites.cur_sprite_x_coord() = wario.screen_x_pos();
	sprites.cur_sprite_frame() = wario.frame();
	sprites.cur_sprite_attributes() = wario.attributes();
	SpriteEnd sprite = load_sprite(gb, RomPtr(gb, game.temp_bank(), table));
	if (end)
		*end = sprite;
	return true;
}

bool draw_wario(GB *gb, SpriteEnd *end)
{
	const uint8_t first = state::Sprites(gb).virtual_oam_byte_size();
	const bool drawn = draw_wario_sprite(gb, end);
	coop::drew_wario(gb, first);
	return drawn;
}

AnimStep step_animation(GB *gb, const Animation &at, uint8_t bank)
{
	at.ended = FALSE;
	uint8_t left = --at.duration;
	if (left != 0xff)
		return {false, false, 0, left};
	uint16_t entry = static_cast<uint16_t>(at.frameset + at.frameset_offset);
	auto rom = [&](uint16_t addr) {
		return RomPtr(gb, bank, addr)[0];
	};
	uint8_t next = rom(entry);
	if (next == 0xff) {
		at.frameset_offset = 0;
		at.duration = 0;
		at.ended = TRUE;
		return {true, true, entry, 0};
	}
	at.frame = next;
	uint8_t offset = at.frameset_offset;
	at.frameset_offset = static_cast<uint8_t>(offset + 2);
	at.duration = rom(++entry);
	return {true, false, entry, offset};
}

AnimStep update_wario_animation(GB *gb, uint8_t bank)
{
	const state::Wario wario(gb);
	return step_animation(gb, {wario.frameset_ptr(), wario.frame(), wario.animation_frame(), wario.frame_duration(),
		wario.animation_ended()}, bank);
}

uint8_t queue_block_update(GB *gb, uint16_t block)
{
	const state::VBlank vblank(gb);
	const state::Blocks blocks(gb);
	uint8_t at = vblank.changed_blocks_end();
	uint8_t *entry = &vblank.changed_blocks() + at;
	entry[0] = static_cast<uint8_t>(((blocks.block_ptr_bank() - 1) << 5) + (block >> 8));
	entry[1] = static_cast<uint8_t>(block);
	vblank.changed_blocks_end() = static_cast<uint8_t>((at + 2) & 0x0f);
	return at;
}

namespace {

// wCurSprite* from a sprite's 4 bytes, its position on screen made OAM's
void set_cur_sprite(GB *gb, const uint8_t *sprite)
{
	const state::Sprites sprites(gb);
	sprites.cur_sprite_y_coord() = static_cast<uint8_t>(sprite[0] + OAM_Y_OFS);
	sprites.cur_sprite_x_coord() = static_cast<uint8_t>(sprite[1] + OAM_X_OFS);
	sprites.cur_sprite_frame() = sprite[2];
	sprites.cur_sprite_attributes() = sprite[3];
}

} // namespace

SpriteEnd load_game_over_sprite(GB *gb, const uint8_t *sprite)
{
	set_cur_sprite(gb, sprite);
	return load_sprite(gb, sprites::LOAD_GAME_OVER_SPRITE.at(gb));
}

SpriteEnd load_credits_music_box_sprite(GB *gb, const uint8_t *sprite)
{
	const state::Game game(gb);
	const state::Credits credits(gb);
	set_cur_sprite(gb, sprite);
	game.temp_bank() = credits.music_box_oam_bank();
	uint16_t table = credits.music_box_oam_ptr();
	return load_sprite(gb, RomPtr(gb, game.temp_bank(), table));
}

bool update_golf_object_animation(GB *gb, uint16_t frameset, uint8_t *animation, uint8_t *new_duration, uint8_t bank)
{
	uint8_t &duration = animation[0], &offset = animation[1], &frame = animation[2];
	auto rom = [&](uint16_t addr) {
		return RomPtr(gb, bank, addr)[0];
	};
	if (--duration != 0xff)
		return false;
	uint16_t entry = static_cast<uint16_t>(frameset + offset);
	uint8_t next = rom(entry);
	if (next == 0xff) {
		state::Golf(gb).anim_last_frame() = frame;
		frame = rom(frameset);
		offset = 2;
		uint8_t next_duration = rom(static_cast<uint16_t>(frameset + 1));
		duration = next_duration;
		if (new_duration)
			*new_duration = next_duration;
		return true;
	}
	frame = next;
	offset += 2;
	uint8_t next_duration = rom(static_cast<uint16_t>(entry + 1));
	duration = next_duration;
	if (new_duration)
		*new_duration = next_duration;
	return false;
}

SpriteEnd load_golf_sprite(GB *gb, const uint8_t *sprite, uint8_t bank)
{
	const state::Sprites sprites(gb);
	const state::Golf golf(gb);
	sprites.cur_sprite_y_coord() = sprite[0];
	sprites.cur_sprite_x_coord() = sprite[1];
	sprites.cur_sprite_frame() = sprite[2];
	sprites.cur_sprite_attributes() = sprite[3];
	return load_sprite(gb, RomPtr(gb, bank, golf.oam_ptr()));
}

void pending_vram_dma(GB *gb)
{
	const state::VBlank vblank(gb);
	uint8_t bank = vblank.pending_dma_source_bank();
	Display(gb).use_vram(vblank.pending_dma_destination_bank());
	vram_dma(gb, RomPtr(gb, bank, vblank.pending_dma_source_ptr()), vblank.pending_dma_destination_ptr(), vblank.pending_dma_length());
}

void load_wario_gfx(GB *gb)
{
	const state::VBlank vblank(gb);
	vblank.pending_dma_source_bank() = vblank.dma_source_bank();
	vblank.pending_dma_source_ptr() = vblank.dma_source_ptr();
	vblank.pending_dma_destination_ptr() = v0Tiles0;
	vblank.pending_dma_destination_bank() = BANK_v0Tiles0;
	vblank.pending_dma_length() = 127;
	vblank.is_dma_transfer_pending() = TRUE;
}

namespace {

// the scroll and palettes to WRAM 3 (or back), then VRAM's four $1000
// quarters to WRAM 4 to 7
void backup_vram(GB *gb, bool save)
{
	const state::Screen screen(gb);
	if (save) {
		screen.backup_scy() = screen.scy();
		screen.backup_scx() = screen.scx();
		copy(gb, screen.bg_pals(), &screen.backup_bg_pals(), 16 * PAL_SIZE);
	} else {
		screen.scy() = screen.backup_scy();
		screen.scx() = screen.backup_scx();
		copy(gb, &screen.backup_bg_pals(), screen.bg_pals(), 16 * PAL_SIZE);
	}
	static constexpr struct {
		uint8_t vram, wram;
		uint16_t tiles;
		uint8_t &(state::VBlank::*backup)() const;
	} QUARTERS[4] = {
		{0, BANK_w4d000, v0Tiles0, &state::VBlank::backup_vram0_tiles0},
		{0, BANK_w5d000, v0Tiles2, &state::VBlank::backup_vram0_tiles2},
		{BANK_v1Tiles0, BANK_w6d000, v1Tiles0, &state::VBlank::backup_vram1_tiles0},
		{BANK_v1Tiles0, BANK_w7d000, v1Tiles2, &state::VBlank::backup_vram1_tiles2},
	};
	const state::VBlank vblank(gb);
	for (const auto &quarter : QUARTERS) {
		Display(gb).use_vram(quarter.vram);
		if (save)
			copy(gb, quarter.tiles, &(vblank.*quarter.backup)(), 0x1000);
		else
			copy(gb, &(vblank.*quarter.backup)(), quarter.tiles, 0x1000);
	}
	Display(gb).use_vram(0);
}

} // namespace

void save_backup_vram(GB *gb)
{
	backup_vram(gb, true);
}

void load_backup_vram(GB *gb)
{
	backup_vram(gb, false);
}

} // namespace wl3::home
