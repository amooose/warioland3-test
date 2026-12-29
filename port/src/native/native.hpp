// What the game's code (src/native) is written on: its state, where the
// original keeps it (state/; Memory for a place by address), and the
// ROM's data (RomPtr).
//
// The game keeps the original's memory and I/O behaviour exactly, so save
// states and the tests see the same bytes: the tests run the original's
// routines and the game's on the same state, and compare them
// (tests/hooks).
#pragma once

#include "assets.h"
#include "constants.h"
#include "gb.h"
#include "syms.h"

#include <cstddef>
#include <cstdint>
#include <source_location>

namespace wl3 {

// Something the game never does: a state past the last one, say. In play it's
// reported; the tests' random inputs do get there, and prove nothing then.
void impossible(GB *gb, std::source_location where = std::source_location::current());

// A read of ROM bank `bank` at addr (RomPtr's; defined after it)
uint8_t rom_read(GB *gb, uint8_t bank, uint16_t addr);

// A read through the memory map, or with code_bank >= 0 its ROMX reads from
// that bank (a module's own: Memory(gb, bank)) whatever is mapped
inline uint8_t mem_read(GB *gb, int code_bank, uint16_t addr)
{
	if (code_bank >= 0 && addr >= 0x4000 && addr < 0x8000)
		return rom_read(gb, static_cast<uint8_t>(code_bank), addr);
	if (addr >= 0x4000 && addr < 0x8000 && !gb->test.active)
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
		return RomPtr(gb_, bank_, addr);
	}
	// a little-endian word (dw), and a big-endian one (dbw's hi, lo)
	uint16_t word(unsigned i = 0) const { return static_cast<uint16_t>((*this)[i] | (*this)[i + 1] << 8); }
	uint16_t word_be(unsigned i = 0) const { return static_cast<uint16_t>((*this)[i] << 8 | (*this)[i + 1]); }
	uint8_t bank() const { return bank_; }
	uint16_t addr() const { return addr_; }
	// addr in the bank mapped, which only the tests' hooks have: what a home
	// routine's caller left there
	static RomPtr mapped(GB *gb, uint16_t addr)
	{
		if (addr >= 0x4000 && addr < 0x8000 && !gb->test.active)
			gb_mapped_read_in_play(gb, addr); // a porting mistake
		return RomPtr(gb, static_cast<uint8_t>(gb->rom_bank), addr);
	}

private:
	uint8_t at(uint16_t addr) const
	{
		if (addr >= 0x8000) // a table copied to RAM
			return gb_read(gb_, addr);
		if (gb_->test.budget && --gb_->test.budget == 0)
			gb_->test.out_of_budget(gb_);
		size_t off = addr < 0x4000 ? addr : static_cast<size_t>(bank_ % gb_->rom_banks) * 0x4000 + (addr - 0x4000);
		assets_check_read(gb_, off);
		return gb_->rom[off];
	}
	GB *gb_;
	uint8_t bank_;
	uint16_t addr_;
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
	if (at + static_cast<ptrdiff_t>(i) == wROMBank - 0xc000)
		impossible(gb); // the asm's bookkeeping, not kept
	if (at < 0 || at >= static_cast<ptrdiff_t>(sizeof(gb->wram)) || (at & 0xfff) + i < 0x1000)
		return true;
	impossible(gb);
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

// The storage of a bank of the switchable RAM, where the game's things of it
// are; bank -1 is the one mapped, for what only has an address (the tests).
inline uint8_t *wram_storage(GB *gb, int bank)
{
	if (bank < 0)
		bank = gb->io[rWBK & 0xff] & 7 ? gb->io[rWBK & 0xff] & 7 : 1;
	else
		gb_used_wram(gb, bank);
	return gb->wram[bank];
}

// What the fields of a struct that isn't there are
inline uint8_t *nowhere()
{
	static uint8_t bytes[0x200];
	return bytes;
}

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
	impossible(gb);
	return nowhere();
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

// A step of a sequence and how long it's been on it
struct StepTimer {
	uint8_t &step, &frames;
	void next() const
	{
		frames = 0;
		++step;
	}
};

} // namespace wl3

namespace wl3 {
// views of the state's structs (structs.hpp)
class ObjectSlot;
class Particle;
class SceneObject;
class ShadowSprite;
class PalConfig;
class HdmaConfig;
} // namespace wl3

#include "state/state.hpp"

namespace wl3 {

// The Game Boy's address space, as the CPU sees it.
class Memory : public state::Storage {
public:
	explicit Memory(GB *gb) : Storage(gb) {}
	// a module's memory: its ROMX reads from code_bank, the bank its code is
	// in (the one the asm has mapped as it runs), whatever is mapped
	Memory(GB *gb, uint8_t code_bank) : Storage(gb), bank_(code_bank) {}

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


	// a big-endian word at addr
	WordBE word_be(uint16_t addr) const { return WordBE(gb_, addr); }
	// what a pointer the game keeps points at: in WRAM bank `bank` if it's in
	// the switchable part
	Byte pointed(uint16_t addr, int bank) const
	{
		if (addr >= 0x4000 && addr < 0x8000)
			impossible(gb_); // the game keeps none into the ROM's switchable part
		return addr >= 0xd000 && addr < 0xe000 ? Byte(wram_storage(gb_, bank)[addr - 0xd000]) : (*this)[addr];
	}
	class SpriteOam sprite(uint16_t base) const;
private:
	int bank_ = -1;
};

} // namespace wl3

// A direct call into the routine at bank:addr, which the
// CPU never reaches: lets the per-frame trace's PC callback see the entry as
// if it had (trace.c's sites, which hand the native code the asm's LY read
// there). In a test of the routine, the CPU already did.
inline void trace_entry(GB *gb, uint8_t bank, uint16_t addr)
{
	if (!gb->pc_cb || gb->cpu.pc == addr)
		return;
	uint16_t pc = gb->cpu.pc;
	gb->cpu.pc = addr;
	gb->pc_cb(gb, bank);
	gb->cpu.pc = pc;
}

namespace wl3 {

// Chance: the time in CPU ticks, which the players' presses make random
inline uint8_t random_byte(GB *gb) { return gb_read(gb, rDIV); }

} // namespace wl3

#include "structs.hpp"
#include "video/display.hpp"
