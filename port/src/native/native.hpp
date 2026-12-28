// Base for the C++ modules in src/native: the game's code rewritten as
// ordinary C++ (classes, locals, return values) rather than the
// register-exact C of src/ported, running on the same machine state.
//
// A module keeps the original's memory and I/O behavior exactly: its state
// stays where the game keeps it (WRAM, HRAM), read and written through the
// memory map like the original code does, so the rest of the game, save
// states and the tests see the same bytes. What it drops is the CPU-level
// detail: registers, flags, and the return addresses and temporaries the asm
// pushes. Its entry points are registered like other ported routines, with
// a register contract for their callers (see PORT_EX), and the difftest
// checks them against the original: memory, I/O and the contract registers.
#pragma once

#include "constants.h"
#include "gb.h"
#include "hooks.h"
#include "syms.h"

#include <cstddef>
#include <cstdint>

namespace wl3 {

// A read of ROM bank `bank` at addr (RomPtr's; defined after it)
uint8_t rom_read(GB *gb, uint8_t bank, uint16_t addr);

// A read through the memory map, or with code_bank >= 0 its ROMX reads from
// that bank (a module's own: Memory(gb, bank)) whatever is mapped
inline uint8_t mem_read(GB *gb, int code_bank, uint16_t addr)
{
	if (code_bank >= 0 && addr >= 0x4000 && addr < 0x8000)
		return rom_read(gb, static_cast<uint8_t>(code_bank), addr);
	if (addr >= 0x4000 && addr < 0x8000 && !gb_switches_banks(gb))
		gb_mapped_read_in_play(gb, addr); // a porting mistake
	return gb_read(gb, addr);
}

// The words of the game's state, in its storage, of either byte order
template <bool BIG>
class StoredWord {
public:
	operator uint16_t() const { return static_cast<uint16_t>(hi() << 8 | lo()); }
	StoredWord &operator=(uint16_t v)
	{
		hi() = static_cast<uint8_t>(v >> 8);
		lo() = static_cast<uint8_t>(v);
		return *this;
	}
	StoredWord &operator+=(int v) { return *this = static_cast<uint16_t>(*this + v); }
	StoredWord &operator-=(int v) { return *this = static_cast<uint16_t>(*this - v); }
	StoredWord &operator++() { return *this += 1; }
	StoredWord &operator--() { return *this -= 1; }
	uint8_t &hi() { return bytes_[BIG ? 0 : 1]; }
	uint8_t &lo() { return bytes_[BIG ? 1 : 0]; }
	uint8_t hi() const { return bytes_[BIG ? 0 : 1]; }
	uint8_t lo() const { return bytes_[BIG ? 1 : 0]; }

private:
	uint8_t bytes_[2];
};
using Big16 = StoredWord<true>; // the game's positions, and most of its pointers
using Little16 = StoredWord<false>;
static_assert(sizeof(Big16) == 2 && alignof(Big16) == 1);

inline bool has_bit(uint8_t value, int n) { return (value >> n) & 1; }
inline void set_bit(uint8_t &value, int n) { value = static_cast<uint8_t>(value | 1u << n); }
inline void clear_bit(uint8_t &value, int n) { value = static_cast<uint8_t>(value & ~(1u << n)); }
// Several of the state's bytes to 0
template <class... T>
void zero(T &...bytes)
{
	((bytes = 0), ...);
}

// A byte of the Game Boy's address space: reads and writes go through the
// memory map (WRAM banking, I/O side effects), as the original's did. Or a
// field of the state, for code that takes either.
class Byte {
public:
	Byte(GB *gb, uint16_t addr, int code_bank = -1) : gb_(gb), addr_(addr), bank_(code_bank) {}
	Byte(uint8_t &field) : field_(&field) {} // a field of the game's state
	Byte(const Byte &) = default; // another view of the same byte

	operator uint8_t() const { return field_ ? *field_ : mem_read(gb_, bank_, addr_); }
	Byte &operator=(uint8_t v)
	{
		if (field_)
			*field_ = v;
		else
			gb_write(gb_, addr_, v);
		return *this;
	}
	Byte &operator=(const Byte &other) { return *this = static_cast<uint8_t>(other); }
	Byte &operator+=(unsigned v) { return *this = static_cast<uint8_t>(*this + v); }
	Byte &operator-=(unsigned v) { return *this = static_cast<uint8_t>(*this - v); }
	Byte &operator|=(unsigned v) { return *this = static_cast<uint8_t>(*this | v); }
	Byte &operator&=(unsigned v) { return *this = static_cast<uint8_t>(*this & v); }
	Byte &operator^=(unsigned v) { return *this = static_cast<uint8_t>(*this ^ v); }
	Byte &operator++() { return *this += 1; }
	Byte &operator--() { return *this -= 1; }

	bool bit(int n) const { return (*this >> n) & 1; }
	void set_bit(int n) { *this |= 1u << n; }
	void reset_bit(int n) { *this &= ~(1u << n); }
	uint16_t addr() const { return addr_; }
	// the dw that starts here
	class Word word() const;

private:
	uint8_t *field_ = nullptr;
	GB *gb_ = nullptr;
	uint16_t addr_ = 0;
	int bank_ = -1;
};

// A 16-bit value stored little-endian (dw): low byte first.
class Word {
public:
	Word(GB *gb, uint16_t addr, int code_bank = -1) : gb_(gb), addr_(addr), bank_(code_bank) {}
	Word(Little16 &field) : field_(&field) {}
	Word(const Word &) = default;

	operator uint16_t() const
	{
		if (field_)
			return *field_;
		return static_cast<uint16_t>(mem_read(gb_, bank_, addr_)
			| mem_read(gb_, bank_, static_cast<uint16_t>(addr_ + 1)) << 8);
	}
	Word &operator=(uint16_t v)
	{
		if (field_) {
			*field_ = v;
			return *this;
		}
		gb_write(gb_, addr_, static_cast<uint8_t>(v));
		gb_write(gb_, static_cast<uint16_t>(addr_ + 1), static_cast<uint8_t>(v >> 8));
		return *this;
	}
	Word &operator=(const Word &other) { return *this = static_cast<uint16_t>(other); }
	Word &operator=(const Little16 &other) { return *this = static_cast<uint16_t>(other); }
	Byte lo() const { return field_ ? Byte(field_->lo()) : Byte(gb_, addr_, bank_); }
	Byte hi() const { return field_ ? Byte(field_->hi()) : Byte(gb_, static_cast<uint16_t>(addr_ + 1), bank_); }
	uint16_t addr() const { return addr_; }

private:
	Little16 *field_ = nullptr;
	GB *gb_ = nullptr;
	uint16_t addr_ = 0;
	int bank_ = -1;
};

inline Word Byte::word() const { return Word(gb_, addr_, bank_); }

// A big-endian word in memory: its high byte first (the game's positions in
// the level, pointers it keeps as hi / lo, the sound IDs)
class WordBE {
public:
	WordBE(GB *gb, uint16_t addr) : gb_(gb), addr_(addr) {}
	WordBE(Big16 &field) : field_(&field) {}
	WordBE(const WordBE &) = default;

	operator uint16_t() const { return static_cast<uint16_t>(hi() << 8 | lo()); }
	WordBE &operator=(uint16_t v)
	{
		hi() = static_cast<uint8_t>(v >> 8);
		lo() = static_cast<uint8_t>(v);
		return *this;
	}
	WordBE &operator=(const WordBE &other) { return *this = static_cast<uint16_t>(other); }
	WordBE &operator=(const Big16 &other) { return *this = static_cast<uint16_t>(other); }
	Byte hi() const { return field_ ? Byte(field_->hi()) : Byte(gb_, addr_); }
	Byte lo() const { return field_ ? Byte(field_->lo()) : Byte(gb_, static_cast<uint16_t>(addr_ + 1)); }
	uint16_t addr() const { return addr_; }

private:
	Big16 *field_ = nullptr;
	GB *gb_ = nullptr;
	uint16_t addr_ = 0;
};

// A place in the ROM by its bank and address (BANK(label) / label), read
// straight from the loaded ROM whatever bank is mapped. Indexing and
// stepping stay in the bank, as the asm's reads do within a ROMX bank.
class RomPtr {
public:
	RomPtr(GB *gb, uint8_t bank, uint16_t addr) : gb_(gb), bank_(bank), addr_(addr) {}

	uint8_t operator[](unsigned i) const { return at(static_cast<uint16_t>(addr_ + i)); }
	uint8_t operator*() const { return at(addr_); }
	RomPtr operator+(int n) const { return with_addr(static_cast<uint16_t>(addr_ + n)); }
	RomPtr &operator+=(int n) { addr_ = static_cast<uint16_t>(addr_ + n); return *this; }
	RomPtr &operator++() { ++addr_; return *this; }
	// another address in the same bank (a pointer read from this table)
	RomPtr with_addr(uint16_t addr) const
	{
		RomPtr p(gb_, bank_, addr);
		p.mapped_ = mapped_;
		p.any_bank_ = any_bank_;
		return p;
	}
	// a little-endian word (dw), and a big-endian one (dbw's hi, lo)
	uint16_t word(unsigned i = 0) const { return static_cast<uint16_t>((*this)[i] | (*this)[i + 1] << 8); }
	uint16_t word_be(unsigned i = 0) const { return static_cast<uint16_t>((*this)[i] << 8 | (*this)[i + 1]); }
	uint8_t bank() const { return bank_; }
	uint16_t addr() const { return addr_; }
	// addr in the bank mapped now (for code not yet given its bank)
	// (--romx-report counts its reads as reads through the bank mapped)
	static RomPtr mapped(GB *gb, uint16_t addr)
	{
		RomPtr p(gb, static_cast<uint8_t>(gb->rom_bank), addr);
		p.mapped_ = true;
		return p;
	}
	// data in a bank the original maps itself to read it, which native code
	// needn't: under test too, where the bank of another RomPtr must be the
	// one mapped
	static RomPtr unmapped(GB *gb, uint8_t bank, uint16_t addr)
	{
		RomPtr p(gb, bank, addr);
		p.any_bank_ = true;
		return p;
	}

private:
	uint8_t at(uint16_t addr) const
	{
		if (addr >= 0x8000) // a table copied to RAM
			return gb_read(gb_, addr);
		// Checked against the asm, which reads the bank mapped: the same bank
		// unless garbage input remapped it mid-routine (a copy running into
		// the MBC's registers), which play never does
		if (!any_bank_ && gb_switches_banks(gb_)) {
			if (addr >= 0x4000 && gb_->rom_bank % gb_->rom_banks != bank_ % gb_->rom_banks)
				gb_->test.unrealistic = true;
			return gb_read(gb_, addr);
		}
		size_t off = addr < 0x4000 ? addr : static_cast<size_t>(bank_ % gb_->rom_banks) * 0x4000 + (addr - 0x4000);
		if (mapped_ && gb_->romx_reads && addr >= 0x4000) {
			gb_->romx_reads[off]++;
			gb_->romx_reader[off] = static_cast<uint32_t>(gb_->cpu.pc < 0x4000 ? 0 : gb_->rom_bank) << 16 | gb_->cpu.pc;
		}
		return gb_->rom[off];
	}
	GB *gb_;
	uint8_t bank_;
	uint16_t addr_;
	bool mapped_ = false;
	bool any_bank_ = false;
};

inline uint8_t rom_read(GB *gb, uint8_t bank, uint16_t addr) { return RomPtr(gb, bank, addr)[0]; }

// RomPtr at a label: ROM(gb, Pals_86a4d)
#define ROM(gb, label) ::wl3::RomPtr((gb), BANK_##label, ADDR_##label)

// Whether from[i] is still in from's WRAM bank (or outside the WRAM). A copy
// never leaves it in play; the fuzzer's garbage counts do, and can't be
// compared then.
inline bool in_state(GB *gb, const uint8_t *from, uint32_t i)
{
	const ptrdiff_t at = from - gb->wram[0];
	if (at < 0 || at >= static_cast<ptrdiff_t>(sizeof(gb->wram)) || (at & 0xfff) + i < 0x1000)
		return true;
	gb->test.unrealistic = true;
	return false;
}

// Where a copy reads: the ROM, the game's state, or an address (VRAM; and
// RAM for the routines called with one)
class Source {
public:
	Source(RomPtr rom) : rom_(rom), kind_(ROM_DATA) {}
	Source(const uint8_t *bytes) : bytes_(bytes), kind_(BYTES) {}
	Source(uint16_t addr) : addr_(addr), kind_(ADDRESS) {}
	Source(int addr) : Source(static_cast<uint16_t>(addr)) {}

	// whether it's an address in the ROM's switchable banks
	bool in_romx() const { return kind_ == ADDRESS && addr_ >= 0x4000 && addr_ < 0x8000; }
	uint16_t address() const { return addr_; }
	Source operator+(int n) const
	{
		Source on = *this;
		if (kind_ == BYTES)
			on.bytes_ += n;
		else if (kind_ == ROM_DATA)
			on.rom_ += n;
		else
			on.addr_ = static_cast<uint16_t>(addr_ + n);
		return on;
	}
	Source &operator+=(int n) { return *this = *this + n; }

	uint8_t read(GB *gb, uint32_t i) const
	{
		if (kind_ == BYTES)
			return in_state(gb, bytes_, i) ? bytes_[i] : 0xff;
		if (kind_ == ROM_DATA)
			return rom_[i];
		return mem_read(gb, -1, static_cast<uint16_t>(addr_ + i));
	}

private:
	const uint8_t *bytes_ = nullptr;
	RomPtr rom_ = RomPtr(nullptr, 0, 0);
	uint16_t addr_ = 0;
	enum { ROM_DATA, BYTES, ADDRESS } kind_;
};

// Where a copy writes: the game's state, or an address (as Source's)
class Place {
public:
	Place(uint8_t *bytes) : bytes_(bytes) {}
	Place(uint16_t addr) : addr_(addr) {}
	Place(int addr) : addr_(static_cast<uint16_t>(addr)) {}

	void write(GB *gb, uint32_t i, uint8_t v) const
	{
		if (bytes_) {
			if (in_state(gb, bytes_, i))
				bytes_[i] = v;
		} else
			gb_write(gb, static_cast<uint16_t>(addr_ + i), v);
	}
	Place operator+(int n) const { return bytes_ ? Place(bytes_ + n) : Place(static_cast<uint16_t>(addr_ + n)); }
	// i bytes on, an address staying in its page
	Place in_page(uint32_t i) const
	{
		return bytes_ ? Place(bytes_ + i) : Place(static_cast<uint16_t>((addr_ & 0xff00) | static_cast<uint8_t>(addr_ + i)));
	}

private:
	uint8_t *bytes_ = nullptr;
	uint16_t addr_ = 0;
};

// The storage of the switchable WRAM bank with the state's things of bank
// `bank`: that one, whichever is mapped. Under test it's the one mapped, as
// for the asm, which may be run with any (see gb_switches_banks).
inline uint8_t *wram_storage(GB *gb, int bank)
{
	if (bank < 0 || gb_switches_banks(gb))
		bank = gb->io[rWBK & 0xff] & 7 ? gb->io[rWBK & 0xff] & 7 : 1;
	return gb->wram[bank];
}

// Maps a WRAM bank as the original does here. The state's things are reached in
// their own banks, so only what's under test has one to switch.
inline void map_wram(GB *gb, uint8_t bank)
{
	if (gb_switches_banks(gb))
		gb_write(gb, rWBK, bank);
}

// One mapped until the end of the scope (push_wram, pop_wram)
class WramBank {
public:
	WramBank(GB *gb, uint8_t bank) : gb_(gb), before_(gb_read(gb, rWBK)) { map_wram(gb, bank); }
	~WramBank() { map_wram(gb_, before_); }
	WramBank(const WramBank &) = delete;
	WramBank &operator=(const WramBank &) = delete;
	uint8_t before() const { return before_; }

private:
	GB *gb_;
	uint8_t before_;
};

// The storage of a struct of the state at addr, in WRAM bank `bank` (bank 0's
// addresses in bank 0; -1: the one mapped). Game code only ever has its own structs' addresses; the
// fuzzer's garbage has others, which can't be compared.
inline uint8_t *stored_struct(GB *gb, int bank, uint16_t addr, int size)
{
	if (addr >= 0xd000 && addr + size <= 0xe000)
		return wram_storage(gb, bank) + (addr - 0xd000);
	if (addr >= 0xc000 && addr + size <= 0xd000)
		return &gb->wram[0][addr - 0xc000];
	if (addr >= 0xff80 && addr + size <= 0xffff)
		return &gb->hram[addr - 0xff80];
	static uint8_t nowhere[0x200];
	gb->test.unrealistic = true;
	return nowhere;
}

// A place in the level, in pixels
struct Position {
	Big16 y, x;
};
inline Position &position_at(GB *gb, uint16_t addr) // for the hooks
{
	return *reinterpret_cast<Position *>(stored_struct(gb, -1, addr, sizeof(Position)));
}
// A tile (or an attribute) for V-Blank to write to the BG map
struct QueuedTile {
	Big16 at;
	uint8_t tile;
};

// The game's state by name: each a plain byte or word in the state's own
// storage. The names come from the disassembly's labels (ram_fields.h,
// generated by tools/gen.c: wFooBar -> foo_bar), and so does the layout,
// so that the tests, the traces and the save states compare and keep it as
// the original's RAM. A field is in its own WRAM bank whichever is mapped.
// A label for more than a byte gives its first.
class GameState {
public:
	explicit GameState(GB *gb) : gb_(gb) {}

#define WRAM(name, label, bank) uint8_t &name() const { return field<uint8_t, bank>(label); }
#define WRAM_BE(name, label, bank) Big16 &name() const { return field<Big16, bank>(label); }
#define WRAM_LE(name, label, bank) Little16 &name() const { return field<Little16, bank>(label); }
#define HRAM(name, label) uint8_t &name() const { return hram_field<uint8_t>(label); }
#define HRAM_BE(name, label) Big16 &name() const { return hram_field<Big16>(label); }
#define HRAM_LE(name, label) Little16 &name() const { return hram_field<Little16>(label); }
#include "ram_fields.h"
#undef WRAM
#undef HRAM
#undef WRAM_BE
#undef HRAM_BE
#undef WRAM_LE
#undef HRAM_LE

	// The 16-bit fields whose first byte has the plain name
	Big16 &wario_x() const { return field<Big16, 0>(wWarioXPos); }
	Big16 &wario_y() const { return field<Big16, 0>(wWarioYPos); }
	Big16 &block_y() const { return field<Big16, 0>(wBlockYPos); }
	Big16 &block_x() const { return field<Big16, 0>(wBlockXPos); }
	Big16 &block_pointer() const { return field<Big16, 0>(wBlockPtr); }
	Big16 &bg_pointer() const { return field<Big16, 0>(wBGPtr); }
	Big16 &sfx() const { return hram_field<Big16>(hSFXID); }
	Big16 &music() const { return hram_field<Big16>(hMusicID); }
	Position &point() const { return hram_field<Position>(hPos); } // the one being looked at
	Big16 &pos_y() const { return point().y; }
	Big16 &pos_x() const { return point().x; }
	Position &block_point() const { return field<Position, 0>(wBlockPos); } // block_y and block_x
	Position &backup_block_point() const { return field<Position, 0>(wBackupBlockPos); }
	Little16 &picked_up_obj_x() const { return hram_field<Little16>(hPickedUpObjPos + 2); }
	Big16 &level_time_word() const { return field<Big16, 0>(wLevelTime); } // minutes and seconds
	Big16 &shown_best_time() const { return field<Big16, BANK_w3d511>(w3d511); }
	// the saved checksums to try after wChecksum
	Big16 &second_checksum() const { return field<Big16, 0>(wcee9); }
	Big16 &third_checksum() const { return field<Big16, 0>(wceeb); }
	Big16 &multi_block() const { return field<Big16, 0>(wcedc); } // the last block of a big one broken
	// the credits': the next line's text, palettes and place
	Big16 &credits_next_text() const { return field<Big16, 0>(wCreditsTextPtr); }
	Big16 &credits_next_pals() const { return field<Big16, 0>(wCreditsPalsMapPtr); }
	Big16 &credits_next_row() const { return field<Big16, 0>(wCreditsBGMapPtr); }
	// how far the SFX and the music are to their next beat
	Little16 &sfx_beat() const { return field<Little16, 3>(w3d008); }
	Little16 &music_beat() const { return field<Little16, 3>(w3d00d); }
	Little16 &golf_hole_x() const { return field<Little16, 1>(w1db82); } // in the hole's data
	Big16 &golf_attributes_dest() const { return field<Big16, 1>(wdc11); } // where V-Blank loads them
	// the path preview's: this level's paths
	Little16 &preview_level_paths() const { return field<Little16, BANK_w2d889>(w2d889); }
	uint8_t &preview_arrow_wait() const { return field<uint8_t, BANK_w2d880>(w2d880 + 8); }
	// Volcano Eruption's: where each rock is on its path (over wPalFade1)
	Little16 &rock_path(int n) const { return field<Little16, BANK_wPalFade1>(static_cast<uint16_t>(wPalFade1 + n * 2)); }
	Little16 &timer_word() const { return field<Little16, 0>(wTimer); } // where it counts in 16 bits
	Little16 &scroll_word() const { return field<Little16, 0>(wSCY); } // the credits'
	Little16 &cur_obj_y() const { return field<Little16, 1>(wCurObjYPos); }
	Little16 &cur_obj_x() const { return field<Little16, 1>(wCurObjXPos); }

	// The n-th of an array's
	uint8_t &level_time(int n) const { return field<uint8_t, 0>(static_cast<uint16_t>(wLevelTime + n)); } // minutes, seconds, frames
	uint8_t &item_data(int n) const { return field<uint8_t, BANK_wChestObjDataPtr>(static_cast<uint16_t>(wChestObjDataPtr + n)); } // the chest's, the key's and the coin's
	// the data of the room's kinds of objects
	Little16 &object_data(int n) const { return field<Little16, BANK_wObjDataPointers>(static_cast<uint16_t>(wObjDataPointers + 2 * n)); }
	// what a block in the room does (a routine of the block types)
	Little16 &block_function(uint8_t block) const { return field<Little16, 0>(static_cast<uint16_t>(wBlockFunctionTable + block * 2)); }
	QueuedTile &queued_tile(int n) const { return field<QueuedTile, 0>(static_cast<uint16_t>(wBGMapTileVRAM0Queue + n * 3)); }
	// where the next block's tiles, or attributes, go in their queue
	Big16 &tile_queue_place(bool attributes) const { return field<Big16, 0>(attributes ? wc0b3 : wcce7); }
	uint8_t &golf_best_scores(int course) const { return *bytes<0>(wGolfBestScores + course); }
	uint8_t &golf_terrain_blocks(int block) const { return *bytes<1>(wGolfTerrainBlocks + block); }
	// where the Hidden Figure's hands go back to
	Little16 &hand_home_y(bool right) const { return field<Little16, 1>(right ? w1d156 : w1d152); }
	Little16 &hand_home_x(bool right) const { return field<Little16, 1>(static_cast<uint16_t>((right ? w1d156 : w1d152) + 2)); }

	// The buffers, from their n-th palette, line, cell...
	// the palettes to show: BG and objects'
	uint8_t *bg_pals(int pal = 0) const { return bytes<0>(wTempPals1 + pal * PAL_SIZE); }
	uint8_t *ob_pals(int pal = 0) const { return bytes<0>(wTempPals2 + pal * PAL_SIZE); }
	// the ones on the screen as they fade
	uint8_t *shown_bg_pals(int pal = 0) const { return bytes<0>(wTempBGPals + pal * PAL_SIZE); }
	uint8_t *shown_ob_pals(int pal = 0) const { return bytes<0>(wTempOBPals + pal * PAL_SIZE); }
	// the overworld's map: its tiles and their attributes, and the tiles'
	// graphics kept after them
	uint8_t *map_tiles(int row = 0, int col = 0) const { return bytes<BANK_wTilemap>(wTilemap + row * TILEMAP_WIDTH + col); }
	uint8_t *map_attributes(int row = 0, int col = 0) const { return bytes<BANK_wAttrmap>(wAttrmap + row * TILEMAP_WIDTH + col); }
	uint8_t *map_tile_gfx(int tile) const { return bytes<BANK_wTilemap>(wTilemap + tile * TILE_SIZE); }
	uint8_t *map_attribute_gfx(int tile) const { return bytes<BANK_wAttrmap>(wAttrmap + tile * TILE_SIZE); }
	// the scenes' text: all of it, the 4 lines of the text box, blank ones
	uint8_t *scene_text(int line = 0) const { return bytes<BANK_wTextBuffer>(wTextBuffer + line * TEXT_LINE_LENGTH); }
	uint8_t *text_box(int line = 0) const { return bytes<BANK_wText>(wText + line * TEXT_LINE_LENGTH); }
	uint8_t *blank_text() const { return bytes<BANK_wClearedTextBuffer>(wClearedTextBuffer); }
	// a map tile's attribute (they are 3 pages below the tiles)
	uint8_t &attribute_of(uint8_t *map_tile) const { return *(map_tile - (wTilemap - wAttrmap)); }
	// what the save keeps: treasures by bit, best times, coins by level's bit
	uint8_t &treasures_collected(int n) const { return *bytes<BANK_wTreasuresCollected>(wTreasuresCollected + n); }
	uint8_t &musical_coin_flags(int n) const { return *bytes<BANK_wMusicalCoinFlags>(wMusicalCoinFlags + n); }
	Big16 &best_time(int level) const { return field<Big16, BANK_wLevelTimeAttackScores>(static_cast<uint16_t>(wLevelTimeAttackScores + level * 2)); }

	// i bytes after start, in its page of $100 bytes (as the asm's inc l)
	uint8_t &in_page(uint8_t *start, int i) const
	{
		const auto at = static_cast<size_t>(start - gb_->wram[0]);
		return gb_->wram[0][(at & ~size_t{0xff}) | static_cast<uint8_t>(at + static_cast<size_t>(i))];
	}

	// where a byte of the state is in the original's address space, for what
	// keeps it as an address (the palette and HDMA configs)
	uint16_t address(const uint8_t *byte) const
	{
		for (int bank = 0; bank < 8; bank++) {
			ptrdiff_t at = byte - gb_->wram[bank];
			if (at >= 0 && at < 0x1000)
				return static_cast<uint16_t>((bank ? 0xd000 : 0xc000) + at);
		}
		return static_cast<uint16_t>(0xff80 + (byte - gb_->hram));
	}

	GB *gb() const { return gb_; }

protected:
	template <int BANK>
	uint8_t *bytes(int label) const { return &field<uint8_t, BANK>(static_cast<uint16_t>(label)); }
	template <class T, int BANK>
	T &field(uint16_t label) const
	{
		if constexpr (BANK == 0)
			return reinterpret_cast<T &>(gb_->wram[0][label - 0xc000]);
		else
			return reinterpret_cast<T &>(wram_storage(gb_, BANK)[label - 0xd000]);
	}
	template <class T>
	T &hram_field(uint16_t label) const { return reinterpret_cast<T &>(gb_->hram[label - 0xff80]); }

	GB *gb_;
};

// The Game Boy's address space, as the CPU sees it.
// One of the state's bytes, for a table to name
using Field = uint8_t &(GameState::*)() const;

// A step of a sequence and how long it's been on it
struct StepTimer {
	uint8_t &step, &frames;
	void next() const
	{
		frames = 0;
		++step;
	}
};
struct StepTimerFields {
	Field step, frames;
};

class Memory : public GameState {
public:
	explicit Memory(GB *gb) : GameState(gb) {}
	// a module's memory: its ROMX reads from code_bank, the bank its code is
	// in (the one the asm has mapped as it runs), whatever is mapped
	Memory(GB *gb, uint8_t code_bank) : GameState(gb), bank_(code_bank) {}

	Byte operator[](uint16_t addr) const { return Byte(gb_, addr, bank_); }
	Byte operator[](int addr) const { return (*this)[static_cast<uint16_t>(addr)]; } // a constant's sum
	Byte byte(uint16_t addr) const { return Byte(gb_, addr, bank_); }
	Word word(uint16_t addr) const { return Word(gb_, addr, bank_); }
	// the module's code bank (-1: none, ROM through the memory map), for a
	// helper reading the module's data: Memory::in(gb, code_bank)
	int code_bank() const { return bank_; }
	static Memory in(GB *gb, int code_bank)
	{
		return code_bank < 0 ? Memory(gb) : Memory(gb, static_cast<uint8_t>(code_bank));
	}

	uint8_t &operator[](Field field) const { return (this->*field)(); }
	StepTimer operator[](StepTimerFields f) const { return {(this->*f.step)(), (this->*f.frames)()}; }

	// The structs (structs.hpp): the object at base, in slot n (0 to 7), the
	// current one
	class ObjectSlot object(uint16_t base) const;
	// a big-endian word at addr
	WordBE word_be(uint16_t addr) const { return WordBE(gb_, addr); }
	// what a pointer the game keeps points at: in WRAM bank `bank` if it's in
	// the switchable part
	Byte pointed(uint16_t addr, int bank) const
	{
		return addr >= 0xd000 && addr < 0xe000 ? Byte(wram_storage(gb_, bank)[addr - 0xd000]) : (*this)[addr];
	}
	class SpriteOam sprite(uint16_t base) const;
	class SceneObject scene_object(int n) const; // 1 to 15, 0 the current one (wCurSceneObj)
	class SceneObject scene_object_at(uint16_t base) const;
	class SceneObject ui_object(int n) const; // the overworld's bars' (wOWUIObj1 on), 1 to 8
	class ShadowSprite shadow(int n) const; // the cutscenes' two, over the current object
	class SceneObject scene_wario() const; // Wario in the scenes (wSceneWario)
	class SceneObject map_wario() const; // Wario on the map (w2d100)
	class SceneObject compass() const; // wCompassObj
	class SceneObject bar_coin() const; // the bottom bar's 8 coin (over the compass)
	class SceneObject preview_arrow() const; // the path preview's arrow being moved
	class SceneObject preview_arrow(int n) const; // and each one's slot
	uint8_t *preview_arrow_slot(int n) const { return &unk_2d800() + n * 0x20; } // $20 bytes
	class HdmaConfig hdma_config(uint16_t base) const; // wHDMA or w2d0b5
	class PalConfig pal_config(uint16_t base) const; // wPalConfig1 or 2
	class PalConfig bg_pal_config() const; // the BG palettes to load or fade
	class PalConfig ob_pal_config() const; // the objects'
	class HdmaConfig scene_hdma() const; // tiles for V-Blank to load (wHDMA)
	class HdmaConfig name_hdma() const; // and the level names' and bars' (w2d0b5)
	class ObjectSlot object_slot(int n) const;
	class ObjectSlot current_object() const;
	class Particle particle(int n) const; // of MAX_NUM_PARTICLES
	// The first slot's object wanted() is true of, the first active one with
	// the id; false (as a bool) if none
	template <class F>
	class ObjectSlot find_object(F wanted) const;
	class ObjectSlot active_object(uint8_t id) const;
private:
	int bank_ = -1;
};

} // namespace wl3

// An entry point of a C++ module, registered as a hook on the label `name`
// like PORT_EX in ported.h (tools/gen.c finds these too). `clobbers` lists
// the registers (R_* in hooks.h) that its callers don't use after it, whose
// exit values needn't match the original's; the others must.
#define PORT_EX(name, flags, clobbers) \
	static void port_##name(GB *gb); \
	extern "C" const PortInfo portinfo_##name; \
	const PortInfo portinfo_##name = {#name, port_##name, (flags), (clobbers)}; \
	static void port_##name(GB *gb)
#define PORT(name) PORT_EX(name, 0, 0)

// A local label (Parent.local), as PORT_LOCAL_EX in ported.h.
#define PORT_LOCAL_EX(parent, local, flags, clobbers) \
	static void port_##parent##__##local(GB *gb); \
	extern "C" const PortInfo portinfo_##parent##__##local; \
	const PortInfo portinfo_##parent##__##local = {#parent "." #local, port_##parent##__##local, (flags), (clobbers)}; \
	static void port_##parent##__##local(GB *gb)

// A HOOK_MANUAL_RET entry point's jump onwards (as in ported.h).
#define JUMP_TO(addr) (gb->cpu.pc = static_cast<uint16_t>(addr))

// Every register: for an entry point whose callers use none after it.
#define ALL_REGISTERS (R_A | R_F | R_B | R_C | R_D | R_E | R_H | R_L)

// hTransferVirtualOAM (a = wVirtualOAM's page), as a direct call
inline void transfer_virtual_oam(GB *gb)
{
	if (!ram_transfer_virtual_oam(gb))
		gb_call(gb, hTransferVirtualOAM);
}

// A direct call into the routine at bank:addr, which the
// CPU never reaches: lets the per-frame trace's PC callback see the entry as
// if it had (trace.c's sites, which hand the native code the asm's LY read
// there). Through the routine's hook, the CPU already did.
inline void trace_entry(GB *gb, uint8_t bank, uint16_t addr)
{
	if (!gb->pc_cb || gb->cpu.pc == addr)
		return;
	uint16_t pc = gb->cpu.pc;
	gb->cpu.pc = addr;
	gb->pc_cb(gb, bank);
	gb->cpu.pc = pc;
}

// A routine the module implements inside, with no hook of its own (its
// callers are all in the module): marks it ported for the progress report.
// Use as PORT_COVERED(Label);
#define PORT_COVERED(name) extern int port_covered_##name

#include "structs.hpp"
