// The map's common animations (bank76.asm): the clouds, the sea and the
// cliffs, as tiles copied into wTilemap for the V-Blank DMA to send
// (Func_1d8c2c, which V-Blank code calls, stays C). See overworld.hpp.
#include "animations.hpp"
#include "overworld.hpp"
#include "../data/named.hpp"

namespace wl3::overworld {

namespace {

// the common animations' graphics, all in one bank
void copy_gfx(GB *gb, uint16_t src, Place dest, uint32_t count)
{
	home::copy(gb, RomPtr(gb, rom::OVERWORLD_CLOUDS1_GFX.bank, src), dest, count);
}

// the animated tiles, kept after the map's own
constexpr int CLOUD_TILES = 0x24;
constexpr int SEA_TILES = 0x2c;

// rlca
uint8_t rotate_left(uint8_t v)
{
	return static_cast<uint8_t>(v << 1 | v >> 7);
}

} // namespace

// Whether the animation's counter wrapped, to the next frame
bool CommonAnimations::tick(const TileAnimation &animation)
{
	if (!animation.period())
		return false;
	uint8_t &counter = animation.counter();
	++counter;
	if (static_cast<uint8_t>(animation.period() - 1) >= counter)
		return false;
	counter = 0;
	return true;
}

// Two tiles of gfx to the animated tiles at dest, dest_offset bytes on; bit
// of animated_tiles_to_copy says which changed.
void CommonAnimations::copy_tiles(uint16_t src, uint8_t *dest, uint8_t dest_offset, int bit)
{
	copy_gfx(gb_, src, dest + dest_offset, 2 * TILE_SIZE);
	set_bit(animation_.tiles_to_copy(), bit);
}

// The big clouds, by cloud type: 4 frames, $80 bytes each.
void CommonAnimations::update_big_clouds(int n)
{
	const TileAnimation cloud = big_cloud(gb_, n);
	if (!tick(cloud))
		return;
	uint8_t &frame = cloud.frame();
	const auto offset = static_cast<uint8_t>(n * 2 * TILE_SIZE);
	frame = (frame + 1) & 0x03;
	// d = cloud type * 2 + frame / 2, e = (frame % 2) * $80, in 8 bits;
	// sla d leaves the type's top bit in the carry that rra brings in
	uint8_t type = map_.cloud_type();
	uint8_t high = static_cast<uint8_t>(((type & 0x80) | (frame >> 1)) + (type << 1));
	uint16_t gfx = static_cast<uint16_t>(rom::OVERWORLD_CLOUDS1_GFX.addr + (high << 8 | (frame & 0x01) << 7));
	copy_tiles(static_cast<uint16_t>(gfx + offset), map_.tile_gfx(CLOUD_TILES), offset, 0);
}

// The sea: 6 frames, the 4th and 5th held.
void CommonAnimations::update_sea()
{
	const TileAnimation animation = sea(gb_);
	if (!tick(animation))
		return;
	uint8_t &frame = animation.frame();
	frame = frame == 5 ? 0 : static_cast<uint8_t>(frame + 1);
	uint8_t step = frame;
	if (step == 4)
		step = rotate_left(step);
	else if (step != 5)
		step = rotate_left(rotate_left(step));
	uint16_t gfx = static_cast<uint16_t>(rom::OVERWORLD_SEA_GFX + (animation_.sea_shaking() << 8) + ((step & 0x0c) << 4));
	copy_tiles(gfx, map_.tile_gfx(SEA_TILES), 0x00, 1);
}

// The small clouds, with the sea's graphics: 4 frames.
void CommonAnimations::update_small_clouds()
{
	const TileAnimation animation = small_clouds(gb_);
	if (!tick(animation))
		return;
	uint8_t &frame = animation.frame();
	frame = (frame + 1) & 0x03;
	uint16_t gfx = static_cast<uint16_t>(rom::OVERWORLD_SEA_GFX + (animation_.sea_shaking() << 8) + frame * 0x40 + 0x20);
	copy_tiles(gfx, map_.tile_gfx(SEA_TILES), 0x20, 1);
}

void CommonAnimations::update()
{
	animation_.tiles_to_copy() = 0;
	for (int n = 0; n < 4; n++)
		update_big_clouds(n);
	update_sea();
	update_small_clouds();

	// the cliffs: a frame number for the V-Blank DMA (cliffs_gfx, 0 for none)
	animation_.cliffs_gfx().hi() = 0;
	if (!tick(cliffs(gb_)))
		return;
	uint8_t &frame = cliffs(gb_).frame();
	frame = frame == 3 ? 0 : static_cast<uint8_t>(frame + 1);
	animation_.cliffs_gfx().hi() = static_cast<uint8_t>(frame + (rom::OVERWORLD_CLIFFS1_GFX >> 8));
	animation_.cliffs_gfx().lo() = static_cast<uint8_t>(frame >> 2 | frame << 6);
}

// The clouds of the map's type and the sea, to VRAM and wTilemap.
void CommonAnimations::load_gfx()
{
	display_.use_vram(1);
	uint16_t clouds = static_cast<uint16_t>(rom::OVERWORLD_CLOUDS1_GFX.addr + map_.cloud_type() * 0x200);
	copy_gfx(gb_, clouds, v1Tiles2 + 0x70 * TILE_SIZE, 8 * TILE_SIZE);
	copy_gfx(gb_, rom::OVERWORLD_SEA_GFX, v1Tiles2 + 0x78 * TILE_SIZE, 4 * TILE_SIZE);
	copy_gfx(gb_, clouds, map_.tile_gfx(CLOUD_TILES), 8 * TILE_SIZE);
	copy_gfx(gb_, rom::OVERWORLD_SEA_GFX, map_.tile_gfx(SEA_TILES), 4 * TILE_SIZE);
	display_.use_vram(0);
}

} // namespace wl3::overworld
