// The native renderer: draws a whole frame, once, from the game's graphics
// state when the frame is due (V-Blank), instead of a scanline at a time as
// the screen's beam passes (ppu.c, which only the asm's runs use now).
//
// It draws what the game keeps in video memory: the background and window
// tile maps, the sprites and the palettes. Effects that depend on the line
// being drawn say so (scroll_from) rather than waiting for it.
#pragma once

#include "gb.h"
#include "../../coop/coop.hpp"

#include <array>
#include <cstdint>

namespace wl3::video {

// The background's scroll from a line of the frame about to be drawn, down
// to the next such line (in order, at most PPU_MAX_SCROLL_SPLITS a frame).
// Above the first, it's what rSCX and rSCY hold when the frame is drawn, or
// held at the first call if that changed them: call before writing them.
void scroll_from(GB *gb, int line, uint8_t scx, uint8_t scy);

class FrameRenderer {
public:
	explicit FrameRenderer(const GB *gb);

	void draw(uint32_t *out); // GB_SCREEN_W x GB_SCREEN_H, ARGB8888

private:
	using Palettes = std::array<std::array<uint32_t, 4>, 8>;

	// a tile map entry or sprite's attributes
	struct Attributes {
		uint8_t bits;
		int palette() const { return bits & 0x07; }
		int bank() const { return bits >> 3 & 1; }
		bool flip_x() const { return bits & 0x20; }
		bool flip_y() const { return bits & 0x40; }
		bool priority() const { return bits & 0x80; }
	};

	// what a background pixel is to the sprites over it
	struct Backdrop {
		uint8_t colour; // 0: every sprite shows
		bool priority;  // the tile is in front of sprites
	};

	struct Sprite {
		int x, y;
		uint8_t tile;
		Attributes attributes;
		bool second_colours;
	};

	struct Scroll {
		uint8_t x, y;
	};

	static constexpr int SPRITES = 40;
	static constexpr int SPRITES_PER_LINE = 10;

	static Palettes load_palettes(const uint8_t *data, bool second_colours = false);

	Scroll scroll_at(int line) const;
	// a tile's row of 8 colours, leftmost first
	std::array<uint8_t, 8> tile_row(int bank, int offset, int row, bool flip_x) const;
	int background_tile(uint8_t tile) const; // its offset in video memory

	void draw_map(int map, int map_x, int map_y, int from_x);
	void draw_partner(int line); // the other player, behind the sprites
	void draw_sprites(int line);
	void draw_sprite(const Sprite &sprite, int line);

	const GB *gb_;
	uint8_t lcdc_;
	int window_x_, window_y_;
	bool window_on_;
	int sprite_height_;
	Palettes background_palettes_, sprite_palettes_;
	Palettes second_palettes_; // the sprites', in the second player's colours
	const coop::PlayerPicture *partner_;
	Palettes partner_palettes_{};
	std::array<Sprite, SPRITES> sprites_;

	uint32_t *row_ = nullptr; // the line being drawn
	std::array<Backdrop, GB_SCREEN_W> backdrop_{};
};

} // namespace wl3::video
