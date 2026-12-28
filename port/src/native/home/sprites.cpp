// Home's sprite, animation and VRAM backup routines; see sprites.hpp.
#include "sprites.hpp"

#include "memory.hpp"

namespace wl3::home {

SpriteEnd load_sprite(GB *gb, RomPtr table)
{
	Memory mem(gb);
	RomPtr data = table.with_addr(table.word(static_cast<uint8_t>(mem.cur_sprite_frame() * 2)));
	uint8_t y = mem.cur_sprite_y_coord(), x = mem.cur_sprite_x_coord();
	uint8_t oam = mem.virtual_oam_byte_size();
	for (;;) {
		if (oam >= OAM_SIZE)
			return {data.addr(), oam, true};
		if (*data == 0x80)
			return {data.addr(), oam, false};
		uint8_t *sprite = &mem.virtual_oam() + oam;
		sprite[0] = static_cast<uint8_t>(data[0] + y);
		sprite[1] = static_cast<uint8_t>(data[1] + x);
		sprite[2] = data[2];
		sprite[3] = static_cast<uint8_t>(data[3] ^ mem.cur_sprite_attributes());
		data += 4;
		oam = static_cast<uint8_t>(oam + 4);
		mem.virtual_oam_byte_size() = oam;
	}
}

bool draw_wario(GB *gb, SpriteEnd *end)
{
	Memory mem(gb);
	if (mem.transformation() == TRANSFORMATION_INVISIBLE_WARIO) {
		// seen while the counter's upper 4 bits are set and bit 2 is clear
		uint8_t frame = ++mem.invisible_frame();
		if ((frame & 0xf2) != 0xf0)
			return false;
	} else if (mem.invisible_frame()) { // invincible: blinking
		return false;
	}
	mem.temp_bank() = mem.wario_oam_bank();
	uint8_t bank = mem.rom_bank();
	bankswitch(gb, mem.temp_bank(), ADDR_DrawWario);
	uint16_t table = mem.wario_oam_ptr();
	mem.cur_sprite_y_coord() = mem.wario_screen_y_pos();
	mem.cur_sprite_x_coord() = mem.wario_screen_x_pos();
	mem.cur_sprite_frame() = mem.wario_frame();
	mem.cur_sprite_attributes() = mem.wario_attributes();
	SpriteEnd sprite = load_sprite(gb, RomPtr(gb, mem.temp_bank(), table));
	if (end)
		*end = sprite;
	bankswitch(gb, bank, ADDR_DrawWario);
	return true;
}

AnimStep step_animation(GB *gb, const Animation &at, int bank)
{
	at.ended = FALSE;
	uint8_t left = --at.duration;
	if (left != 0xff)
		return {false, false, 0, left};
	uint16_t entry = static_cast<uint16_t>(at.frameset + at.frameset_offset);
	auto rom = [&](uint16_t addr) {
		return bank < 0 ? RomPtr::mapped(gb, addr)[0] : RomPtr(gb, static_cast<uint8_t>(bank), addr)[0];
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

AnimStep update_wario_animation(GB *gb, int bank)
{
	Memory mem(gb);
	return step_animation(gb, {mem.wario_frameset_ptr(), mem.wario_frame(), mem.animation_frame(), mem.frame_duration(),
		mem.wario_animation_ended()}, bank);
}

uint8_t queue_block_update(GB *gb, uint16_t block)
{
	Memory mem(gb);
	uint8_t at = mem.unk_c19e();
	uint8_t *entry = &mem.unk_c18e() + at;
	entry[0] = static_cast<uint8_t>(((mem.block_ptr_bank() - 1) << 5) + (block >> 8));
	entry[1] = static_cast<uint8_t>(block);
	mem.unk_c19e() = static_cast<uint8_t>((at + 2) & 0x0f);
	return at;
}

namespace {

// wCurSprite* from a sprite's 4 bytes, its position on screen made OAM's
void set_cur_sprite(Memory mem, const uint8_t *sprite)
{
	mem.cur_sprite_y_coord() = static_cast<uint8_t>(sprite[0] + OAM_Y_OFS);
	mem.cur_sprite_x_coord() = static_cast<uint8_t>(sprite[1] + OAM_X_OFS);
	mem.cur_sprite_frame() = sprite[2];
	mem.cur_sprite_attributes() = sprite[3];
}

SpriteEnd load_sprite_in(GB *gb, uint8_t bank, uint16_t table, uint16_t routine)
{
	uint8_t saved = Memory(gb).rom_bank();
	bankswitch(gb, bank, routine);
	SpriteEnd end = load_sprite(gb, RomPtr(gb, bank, table));
	bankswitch(gb, saved, routine);
	return end;
}

} // namespace

SpriteEnd load_game_over_sprite(GB *gb, const uint8_t *sprite)
{
	set_cur_sprite(Memory(gb), sprite);
	return load_sprite_in(gb, BANK_OAM_aab5c, ADDR_OAM_aab5c, ADDR_LoadGameOverSprite);
}

SpriteEnd load_credits_music_box_sprite(GB *gb, const uint8_t *sprite)
{
	Memory mem(gb);
	set_cur_sprite(mem, sprite);
	mem.temp_bank() = mem.credits_music_box_oam_bank();
	uint16_t table = mem.credits_music_box_oam_ptr();
	return load_sprite_in(gb, mem.temp_bank(), table, ADDR_LoadCreditsMusicBoxSprite);
}

bool update_golf_object_animation(GB *gb, uint16_t frameset, uint8_t *animation, uint8_t *new_duration, int bank)
{
	uint8_t &duration = animation[0], &offset = animation[1], &frame = animation[2];
	auto rom = [&](uint16_t addr) {
		return bank < 0 ? RomPtr::mapped(gb, addr)[0] : RomPtr(gb, static_cast<uint8_t>(bank), addr)[0];
	};
	if (--duration != 0xff)
		return false;
	uint16_t entry = static_cast<uint16_t>(frameset + offset);
	uint8_t next = rom(entry);
	if (next == 0xff) {
		Memory(gb).golf_anim_last_frame() = frame;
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
	Memory mem(gb);
	mem.cur_sprite_y_coord() = sprite[0];
	mem.cur_sprite_x_coord() = sprite[1];
	mem.cur_sprite_frame() = sprite[2];
	mem.cur_sprite_attributes() = sprite[3];
	return load_sprite(gb, RomPtr(gb, bank, mem.golf_oam_ptr()));
}

void pending_vram_dma(GB *gb)
{
	Memory mem(gb);
	uint8_t bank = mem.pending_dma_source_bank();
	if (gb_switches_banks(gb))
		mem[rROMB0 + 0x100] = bank; // straight to the MBC
	mem[rVBK] = mem.pending_dma_destination_bank();
	vram_dma(gb, RomPtr(gb, bank, mem.pending_dma_source_ptr()), mem.pending_dma_destination_ptr(), mem.pending_dma_length());
}

void load_wario_gfx(GB *gb)
{
	Memory mem(gb);
	mem.pending_dma_source_bank() = mem.dma_source_bank();
	mem.pending_dma_source_ptr() = mem.dma_source_ptr();
	mem.pending_dma_destination_ptr() = v0Tiles0;
	mem.pending_dma_destination_bank() = BANK_v0Tiles0;
	mem.pending_dma_length() = 127;
	mem.is_dma_transfer_pending() = TRUE;
}

namespace {

// the scroll and palettes to WRAM 3 (or back), then VRAM's four $1000
// quarters to WRAM 4 to 7
void backup_vram(GB *gb, bool save)
{
	Memory mem(gb);
	{
		WramBank mapped(gb, BANK_w3d500);
		if (save) {
			mem.unk_3d500() = mem.scy();
			mem.unk_3d501() = mem.scx();
			copy(gb, mem.bg_pals(), &mem.unk_3d280(), 16 * PAL_SIZE);
		} else {
			mem.scy() = mem.unk_3d500();
			mem.scx() = mem.unk_3d501();
			copy(gb, &mem.unk_3d280(), mem.bg_pals(), 16 * PAL_SIZE);
		}
	}
	static constexpr struct {
		uint8_t vram, wram;
		uint16_t tiles;
		Field backup;
	} QUARTERS[4] = {
		{0, BANK_w4d000, v0Tiles0, &GameState::unk_4d000},
		{0, BANK_w5d000, v0Tiles2, &GameState::unk_5d000},
		{BANK_v1Tiles0, BANK_w6d000, v1Tiles0, &GameState::unk_6d000},
		{BANK_v1Tiles0, BANK_w7d000, v1Tiles2, &GameState::unk_7d000},
	};
	for (const auto &quarter : QUARTERS) {
		mem[rVBK] = quarter.vram;
		WramBank mapped(gb, quarter.wram);
		if (save)
			copy(gb, quarter.tiles, &mem[quarter.backup], 0x1000);
		else
			copy(gb, &mem[quarter.backup], quarter.tiles, 0x1000);
	}
	mem[rVBK] = 0;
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
