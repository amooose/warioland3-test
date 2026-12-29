// The BG map address of a place in the level (get_bg_ptr.asm)
#include "bg_map.hpp"
#include "../native.hpp"

namespace wl3::level {

namespace {

uint16_t bg_ptr(GB *gb, uint16_t y, uint16_t x)
{
	const unsigned row = y >> 3 & (TILEMAP_HEIGHT - 1), column = x >> 3 & (TILEMAP_WIDTH - 1);
	const auto ptr = static_cast<uint16_t>(v0BGMap0 + row * TILEMAP_WIDTH + column);
	state::Blocks(gb).bg_pointer() = ptr;
	return ptr;
}

} // namespace

uint16_t block_bg_ptr(GB *gb)
{
	const state::Blocks blocks(gb);
	return bg_ptr(gb, blocks.block_y(), blocks.block_x());
}

uint16_t wario_bg_ptr(GB *gb)
{
	const state::Wario wario(gb);
	return bg_ptr(gb, static_cast<uint16_t>(wario.y() - 0x18), wario.x());
}

} // namespace wl3::level
