#include "renderer.hpp"

#include "constants.h"
#include "../../coop/coop.hpp"

namespace wl3::video {

namespace {

constexpr int TILE_BYTES = 16;
constexpr int MAP_SIZE = 32; // tiles, each way

uint8_t io(const GB *gb, uint16_t reg)
{
	return gb->io[reg - 0xff00];
}

} // namespace

void scroll_from(GB *gb, int line, uint8_t scx, uint8_t scy)
{
	PPU &ppu = gb->ppu;
	if (!ppu.scroll_splits)
		ppu.scroll_split[ppu.scroll_splits++] = {0, io(gb, rSCX), io(gb, rSCY)};
	if (ppu.scroll_splits <= PPU_MAX_SCROLL_SPLITS)
		ppu.scroll_split[ppu.scroll_splits++] = {static_cast<uint8_t>(line), scx, scy};
}

FrameRenderer::FrameRenderer(const GB *gb)
	: gb_(gb), lcdc_(io(gb, rLCDC)), window_x_(io(gb, rWX) - WX_OFS), window_y_(io(gb, rWY)),
	  window_on_((lcdc_ & LCDC_WIN_ON) && window_x_ < GB_SCREEN_W),
	  sprite_height_((lcdc_ & LCDC_OBJ_16) ? 16 : 8),
	  background_palettes_(load_palettes(gb->bg_pal)), sprite_palettes_(load_palettes(gb->obj_pal)),
	  second_palettes_(load_palettes(gb->obj_pal, true)), partner_(coop::partner_picture(gb))
{
	if (partner_)
		partner_palettes_ = load_palettes(partner_->palettes.data(), coop::partner_is_second());
	for (int i = 0; i < SPRITES; i++) {
		const uint8_t *oam = &gb->oam[i * 4];
		sprites_[i] = {oam[1] - 8, oam[0] - 16, oam[2], {oam[3]}, coop::in_second_colours(gb, i)};
	}
}

// RGB555 to ARGB8888
FrameRenderer::Palettes FrameRenderer::load_palettes(const uint8_t *data, bool second_colours)
{
	auto widen = [](unsigned c) { return static_cast<uint32_t>(c << 3 | c >> 2); };
	Palettes palettes;
	for (auto &palette : palettes) {
		for (auto &colour : palette) {
			unsigned rgb = data[0] | data[1] << 8;
			data += 2;
			if (second_colours)
				rgb = coop::second_colour(static_cast<uint16_t>(rgb));
			colour = 0xff000000u | widen(rgb & 0x1f) << 16 | widen(rgb >> 5 & 0x1f) << 8 | widen(rgb >> 10 & 0x1f);
		}
	}
	return palettes;
}

void FrameRenderer::draw(uint32_t *out)
{
	const int background_map = (lcdc_ & LCDC_BG_9C00) ? 0x1c00 : 0x1800;
	const int window_map = (lcdc_ & LCDC_WIN_9C00) ? 0x1c00 : 0x1800;
	for (int line = 0; line < GB_SCREEN_H; line++) {
		row_ = &out[line * GB_SCREEN_W];
		Scroll scroll = scroll_at(line);
		draw_map(background_map, scroll.x, (line + scroll.y) & 0xff, 0);
		if (window_on_ && line >= window_y_)
			draw_map(window_map, 0, line - window_y_, window_x_);
		if (!(lcdc_ & LCDC_OBJ_ON))
			continue;
		if (partner_)
			draw_partner(line);
		draw_sprites(line);
	}
}

FrameRenderer::Scroll FrameRenderer::scroll_at(int line) const
{
	const PPU &ppu = gb_->ppu;
	Scroll scroll{io(gb_, rSCX), io(gb_, rSCY)};
	for (int i = 0; i < ppu.scroll_splits && line >= ppu.scroll_split[i].line; i++)
		scroll = {ppu.scroll_split[i].scx, ppu.scroll_split[i].scy};
	return scroll;
}

std::array<uint8_t, 8> FrameRenderer::tile_row(int bank, int offset, int row, bool flip_x) const
{
	const uint8_t *planes = &gb_->vram[bank][offset + row * 2];
	std::array<uint8_t, 8> colours;
	for (int x = 0; x < 8; x++) {
		int bit = flip_x ? x : 7 - x;
		colours[x] = static_cast<uint8_t>((planes[0] >> bit & 1) | (planes[1] >> bit & 1) << 1);
	}
	return colours;
}

int FrameRenderer::background_tile(uint8_t tile) const
{
	if (lcdc_ & LCDC_BLOCK01)
		return tile * TILE_BYTES;
	return 0x1000 + static_cast<int8_t>(tile) * TILE_BYTES;
}

// The current line from screen column from_x (which may be off the left
// edge) to the right edge, from row map_y of a tile map starting at map_x
void FrameRenderer::draw_map(int map, int map_x, int map_y, int from_x)
{
	const int map_row = map + map_y / 8 * MAP_SIZE;
	int x = from_x - map_x % 8;
	for (int column = map_x / 8; x < GB_SCREEN_W; column++, x += 8) {
		const int entry = map_row + column % MAP_SIZE;
		const Attributes attributes{gb_->vram[1][entry]};
		const int row = attributes.flip_y() ? 7 - map_y % 8 : map_y % 8;
		const auto colours = tile_row(attributes.bank(), background_tile(gb_->vram[0][entry]), row,
			attributes.flip_x());
		const auto &palette = background_palettes_[attributes.palette()];
		for (int i = 0; i < 8; i++) {
			const int at = x + i;
			if (at < 0 || at < from_x || at >= GB_SCREEN_W)
				continue;
			row_[at] = palette[colours[i]];
			backdrop_[at] = {colours[i], attributes.priority()};
		}
	}
}

void FrameRenderer::draw_partner(int line)
{
	// (the first in front, as with the sprites)
	for (auto part = partner_->tiles.rbegin(); part != partner_->tiles.rend(); ++part) {
		const int row = line - part->y;
		if (row < 0 || row >= 8)
			continue;
		const uint8_t *planes = &(*part->tile)[static_cast<size_t>(row * 2)];
		const Attributes attributes{part->attributes};
		for (int i = 0; i < 8; i++) {
			const int at = part->x + i;
			const int colour = (planes[0] >> (7 - i) & 1) | (planes[1] >> (7 - i) & 1) << 1;
			if (!colour || at < 0 || at >= GB_SCREEN_W)
				continue;
			const Backdrop &behind = backdrop_[at];
			if ((lcdc_ & LCDC_BG_ON) && behind.colour && (attributes.priority() || behind.priority))
				continue;
			row_[at] = partner_palettes_[attributes.palette()][colour];
		}
	}
}

// The first ten sprites on the line, the first in front
void FrameRenderer::draw_sprites(int line)
{
	std::array<const Sprite *, SPRITES_PER_LINE> on_line;
	int count = 0;
	for (const Sprite &sprite : sprites_) {
		if (count < SPRITES_PER_LINE && line >= sprite.y && line < sprite.y + sprite_height_)
			on_line[count++] = &sprite;
	}
	while (count)
		draw_sprite(*on_line[--count], line);
}

void FrameRenderer::draw_sprite(const Sprite &sprite, int line)
{
	int row = line - sprite.y;
	if (sprite.attributes.flip_y())
		row = sprite_height_ - 1 - row;
	const int tile = sprite_height_ == 16 ? sprite.tile & 0xfe : sprite.tile;
	const auto colours = tile_row(sprite.attributes.bank(), tile * TILE_BYTES, row, sprite.attributes.flip_x());
	const auto &palette = (sprite.second_colours ? second_palettes_ : sprite_palettes_)[sprite.attributes.palette()];
	const bool background_can_cover = lcdc_ & LCDC_BG_ON;
	for (int i = 0; i < 8; i++) {
		const int at = sprite.x + i;
		if (!colours[i] || at < 0 || at >= GB_SCREEN_W)
			continue;
		const Backdrop &behind = backdrop_[at];
		if (background_can_cover && behind.colour && (sprite.attributes.priority() || behind.priority))
			continue;
		row_[at] = palette[colours[i]];
	}
}

} // namespace wl3::video

extern "C" void native_draw_frame(const GB *gb, uint32_t *out)
{
	wl3::video::FrameRenderer(gb).draw(out);
}
