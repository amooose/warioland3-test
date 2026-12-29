// The home routines as a module calls them: its ROM sources, given by
// address alone, are in its own bank.
#pragma once

#include "audio/audio.hpp"
#include "home/fades.hpp"
#include "home/memory.hpp"
#include "home/pals.hpp"
#include "home/sprites.hpp"
#include "home/system.hpp"
#include "native.hpp"
#include "data/routines.hpp"

namespace wl3 {

class Routines {
public:
	explicit Routines(GB *gb) : gb_(gb) {}
	// a module's routines: its ROM sources (an address alone) read from
	// code_bank, the bank its code is in, whatever is mapped
	Routines(GB *gb, int code_bank) : gb_(gb), bank_(code_bank) {}

	// src in the module's bank (or, without one, the bank mapped)
	RomPtr rom(uint16_t src) const
	{
		return bank_ < 0 ? RomPtr::mapped(gb_, src) : RomPtr(gb_, static_cast<uint8_t>(bank_), src);
	}

	// the same, for what a copy reads: an address in the switchable banks is
	// in the module's bank, or the one given
	Source source(Source src, uint8_t bank = 0) const
	{
		if (!src.in_romx())
			return src;
		return bank ? RomPtr(gb_, bank, src.address()) : rom(src.address());
	}

	void disable_lcd() { home::disable_lcd(gb_); }
	void clear_virtual_oam() { home::clear_virtual_oam(gb_); }
	void clear_unused_virtual_oam() { home::clear_unused_virtual_oam(gb_); }
	void save_backup_vram() { home::save_backup_vram(gb_); }
	void load_backup_vram() { home::load_backup_vram(gb_); }

	// decompresses src from the given ROM bank (wTempBank) to dest
	void far_decompress(uint8_t bank, uint16_t src, Place dest)
	{
		state::Game(gb_).temp_bank() = bank;
		home::far_decompress(gb_, src, dest);
	}

	void decompress(RomPtr src, Place dest) { home::decompress(gb_, src, dest); }
	// from the module's bank
	void decompress(uint16_t src, Place dest) { decompress(rom(src), dest); }

	// copies count bytes from src, in the ROM bank wTempBank, to dest
	void far_copy(uint16_t src, Place dest, uint16_t count)
	{
		home::far_copy(gb_, src, dest, count ? count : 0x10000);
	}

	// a count of 0 is 256
	void copy(Source src, Place dest, uint8_t count)
	{
		home::copy(gb_, source(src), dest, count ? count : 0x100);
	}

	// CopyHLToDE_BC and CopyHLToDE_Short, an address in the switchable banks
	// being in the bank given, or in the module's
	void copy_bc(Source src, Place dest, uint16_t count, uint8_t bank = 0)
	{
		home::copy(gb_, source(src, bank), dest, count ? count : 0x10000);
	}

	void copy_short(Source src, Place dest, uint8_t count, uint8_t bank = 0)
	{
		home::copy_short(gb_, source(src, bank), dest, count);
	}

	void load_bg_pals(Source pals) { home::load_bg_pals(gb_, source(pals)); }
	void load_ob_pals(Source pals) { home::load_ob_pals(gb_, source(pals)); }

	void play_new_music(uint16_t music) { audio::play_new_music(gb_, music); }

	void execute_audio_mod(uint8_t mod, uint8_t value, uint8_t sfx_channels, uint8_t music_channels)
	{
		audio::execute_audio_mod(gb_, mod, value, sfx_channels, music_channels);
	}

	bool check_has_all_musical_coin_flags()
	{
		return home::has_all_musical_coin_flags(gb_);
	}

	// Golf objects (src/home/load_golf_sprite.asm). True when the
	// animation finished.
	bool update_golf_object_animation(uint16_t frameset, uint8_t *animation)
	{
		return home::update_golf_object_animation(gb_, frameset, animation, nullptr, code::GOLF_OBJECT_ANIMATION); // golf's framesets, in its bank
	}

	void load_golf_sprite(const uint8_t *sprite)
	{
		home::load_golf_sprite(gb_, sprite, sprites::LOAD_GOLF_SPRITE); // the golf objects' tables' bank
	}

	void update_golf_wario_animation() { home::update_golf_wario_animation(gb_); }

private:
	GB *gb_;
	int bank_ = -1; // -1: ROM sources through the bank mapped
};

// The play_sfx, stop_sfx and play_music2 / stop_music2 macros
inline void play_sfx(GB *gb, uint16_t sfx)
{
	state::Sound(gb).sfx() = sfx;
}

inline void play_music(GB *gb, uint16_t music)
{
	state::Sound(gb).music() = music;
}

inline void stop_music(GB *gb)
{
	const state::Sound sound(gb);
	sound.music().hi() = 0xff;
	sound.music().lo() = 0x00;
}

inline void play_music2(GB *gb, uint16_t music)
{
	const state::Sound sound(gb);
	sound.music_id_backup().hi() = static_cast<uint8_t>(music >> 8);
	sound.music().hi() = static_cast<uint8_t>(music >> 8);
	sound.music_id_backup().lo() = static_cast<uint8_t>(music);
	sound.music().lo() = static_cast<uint8_t>(music);
}

inline void stop_sfx(GB *gb)
{
	const state::Sound sound(gb);
	sound.sfx().hi() = 0xff;
	sound.sfx().lo() = 0x00;
}

inline void stop_music2(GB *gb)
{
	const state::Sound sound(gb);
	sound.music_id_backup().hi() = 0xff;
	sound.music().hi() = 0xff;
	sound.music_id_backup().lo() = 0x00;
	sound.music().lo() = 0x00;
}

// sub n / daa on a BCD byte: the result, and whether it borrowed (the carry
// the following sbc uses)
inline uint8_t bcd_sub(uint8_t value, uint8_t n, bool &borrow)
{
	borrow = value < n;
	uint8_t result = static_cast<uint8_t>(value - n);
	if ((value & 0x0f) < (n & 0x0f))
		result = static_cast<uint8_t>(result - 0x06);
	if (borrow)
		result = static_cast<uint8_t>(result - 0x60);
	return result;
}

} // namespace wl3
