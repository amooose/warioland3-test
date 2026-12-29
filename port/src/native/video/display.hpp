// The screen as the game sets it up: which layers show, how far they're
// scrolled, the palettes, and which half of the video memory is written to.
// The renderer (renderer.hpp) draws from what this leaves.
//
// Included by native.hpp.
#pragma once

namespace wl3 {

// The palettes' two sets
enum class Palettes { BACKGROUND, SPRITES };

class Display {
public:
	explicit Display(GB *gb) : gb_(gb) {}

	// Shows these layers (LCDC_...); without LCDC_ON the screen is off
	void show(uint8_t layers) const { gb_write(gb_, rLCDC, layers); }
	uint8_t layers() const { return gb_read(gb_, rLCDC); }
	bool is_on() const { return layers() & LCDC_ON; }

	// The background's scroll, now and for the frames that follow
	void scroll_to(uint8_t x, uint8_t y) const
	{
		const state::Screen state(gb_);
		state.scx() = x;
		state.scy() = y;
		set_scroll(x, y);
	}
	// for this frame alone
	void set_scroll(uint8_t x, uint8_t y) const
	{
		set_scroll_x(x);
		set_scroll_y(y);
	}
	void set_scroll_x(uint8_t x) const { gb_write(gb_, rSCX, x); }
	void set_scroll_y(uint8_t y) const { gb_write(gb_, rSCY, y); }
	uint8_t scroll_x() const { return gb_read(gb_, rSCX); }
	uint8_t scroll_y() const { return gb_read(gb_, rSCY); }

	// The window's corner; x counts from WX_OFS left of the screen
	void place_window(uint8_t x, uint8_t y) const
	{
		gb_write(gb_, rWX, x);
		set_window_y(y);
	}
	void set_window_x(uint8_t x) const { gb_write(gb_, rWX, x); }
	void set_window_y(uint8_t y) const { gb_write(gb_, rWY, y); }

	// Video memory's half that's written to: 0 has the tile maps and the
	// first tiles, 1 the maps' attributes and more tiles
	void use_vram(uint8_t half) const { gb_write(gb_, rVBK, half); }
	uint8_t vram_in_use() const { return gb_read(gb_, rVBK); }

	void set_grey_shades(uint8_t shades) const { gb_write(gb_, rBGP, shades); } // on a Game Boy without colours

	uint8_t line() const { return gb_read(gb_, rLY); } // being drawn

private:
	GB *gb_;
};

// Writes (or reads) palettes, a byte after the other
class PaletteWriter {
public:
	PaletteWriter(GB *gb, Palettes set, unsigned first_byte)
		: gb_(gb), index_(set == Palettes::BACKGROUND ? rBGPI : rOBPI)
	{
		gb_write(gb_, index_, static_cast<uint8_t>(BGPI_AUTOINC | first_byte));
	}
	void write(uint8_t v) const { gb_write(gb_, static_cast<uint16_t>(index_ + 1), v); }

	static uint8_t read(GB *gb, Palettes set, uint8_t byte)
	{
		const uint16_t index = set == Palettes::BACKGROUND ? rBGPI : rOBPI;
		gb_write(gb, index, byte);
		return gb_read(gb, static_cast<uint16_t>(index + 1));
	}

private:
	GB *gb_;
	uint16_t index_;
};

} // namespace wl3
