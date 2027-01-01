#include "player.hpp"
#include "messages.hpp"

#include <algorithm>

namespace wl3::coop {

namespace {

constexpr size_t MOST_TILES = 0x10000, MOST_PARTS = 80;
constexpr uint8_t PALETTE_AND_PRIORITY = 0x87, OTHER_BANK = 0x08, FLIP_X = 0x20, FLIP_Y = 0x40;

uint8_t flip(uint8_t row)
{
	uint8_t flipped = 0;
	for (int bit = 0; bit < 8; bit++)
		flipped |= static_cast<uint8_t>((row >> bit & 1) << (7 - bit));
	return flipped;
}

} // namespace

// ---- This player ----

void OwnPicture::start()
{
	numbers_.clear();
	new_tiles_.clear();
	parts_.clear();
	palettes_ = {};
}

void OwnPicture::drawn(int first, int end, int x, int y, std::optional<Anchor> wario)
{
	drawn_ = true;
	next_first_ = first;
	next_end_ = std::min<int>(end, OAM_SIZE);
	next_x_ = x;
	next_y_ = y;
	next_wario_ = wario;
}

uint16_t OwnPicture::number_of(const Tile &tile)
{
	const auto [it, is_new] = numbers_.try_emplace(tile, static_cast<uint16_t>(numbers_.size()));
	if (is_new)
		new_tiles_.push_back(tile);
	return it->second;
}

void OwnPicture::look(const GB *gb)
{
	shown_ = drawn_;
	if (!drawn_)
		return;
	drawn_ = false;
	first_ = next_first_;
	end_ = next_end_;
	x_ = next_x_;
	y_ = next_y_;
	const std::optional<Anchor> wario = next_wario_;
	parts_.clear();
	const bool tall = gb->io[rLCDC - 0xff00] & LCDC_OBJ_16;
	for (int at = first_; at + 3 < end_; at += 4) {
		const uint8_t *oam = &gb->oam[at];
		const uint8_t attributes = oam[3];
		// Around Wario, even off this screen: the other player may be looking
		// at another part of the room
		int x = oam[1] - OAM_X_OFS, y = oam[0] - OAM_Y_OFS;
		if (wario) {
			x = wario->x + static_cast<int8_t>(oam[1] - wario->screen_x) - x_;
			y = wario->y + static_cast<int8_t>(oam[0] - wario->screen_y) - y_;
		} else if (!oam[0] || oam[0] >= SCREEN_HEIGHT_PX + OAM_Y_OFS || !oam[1] || oam[1] >= SCREEN_WIDTH_PX + OAM_X_OFS) {
			continue;
		}
		for (int half = 0; half < (tall ? 2 : 1); half++) {
			const int down = tall && attributes & FLIP_Y ? 1 - half : half;
			const int number = tall ? (oam[2] & 0xfe) + down : oam[2];
			const uint8_t *from = &gb->vram[attributes & OTHER_BANK ? 1 : 0][number * TILE_SIZE];
			Tile tile;
			for (int row = 0; row < 8; row++) {
				for (int plane = 0; plane < 2; plane++) {
					const uint8_t bits = from[(attributes & FLIP_Y ? 7 - row : row) * 2 + plane];
					tile[static_cast<size_t>(row * 2 + plane)] = attributes & FLIP_X ? flip(bits) : bits;
				}
			}
			if (numbers_.size() >= MOST_TILES && !numbers_.contains(tile))
				continue; // (the game doesn't have nearly as many)
			parts_.push_back({x_ + x, y_ + y + half * 8,
				static_cast<uint8_t>(attributes & PALETTE_AND_PRIORITY), number_of(tile)});
		}
	}
	std::copy(std::begin(gb->obj_pal), std::end(gb->obj_pal), palettes_.begin());
}

void OwnPicture::write(Connection &to, Writer &frame)
{
	if (!new_tiles_.empty()) {
		Writer tiles(TILES);
		for (const Tile &tile : new_tiles_)
			tiles.raw(tile.data(), tile.size());
		to.send(tiles);
		new_tiles_.clear();
	}
	frame.raw(palettes_.data(), palettes_.size()).u8(static_cast<unsigned>(parts_.size()));
	for (const Part &part : parts_)
		frame.u16(static_cast<unsigned>(part.x)).u16(static_cast<unsigned>(part.y)).u8(part.attributes).u16(part.tile);
}

// ---- The other ----

void PartnerPicture::start()
{
	tiles_.clear();
	parts_.clear();
	picture_ = {};
}

void PartnerPicture::take_tiles(Reader &message)
{
	while (tiles_.size() < MOST_TILES) {
		Tile tile;
		message.raw(tile.data(), tile.size());
		if (!message.ok())
			return;
		tiles_.push_back(tile);
	}
}

void PartnerPicture::read(Reader &frame)
{
	frame.raw(picture_.palettes.data(), picture_.palettes.size());
	const size_t count = std::min<size_t>(frame.u8(), MOST_PARTS);
	parts_.clear();
	for (size_t i = 0; i < count; i++) {
		Part part;
		part.x = static_cast<int16_t>(frame.u16());
		part.y = static_cast<int16_t>(frame.u16());
		part.attributes = frame.u8();
		part.tile = frame.u16();
		if (frame.ok() && part.tile < tiles_.size())
			parts_.push_back(part);
	}
}

void PartnerPicture::place(int x, int y)
{
	picture_.tiles.clear();
	for (const Part &part : parts_)
		picture_.tiles.push_back({part.x - x, part.y - y, part.attributes, &tiles_[part.tile]});
}

} // namespace wl3::coop
