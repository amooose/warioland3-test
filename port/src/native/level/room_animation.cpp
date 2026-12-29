// A room's animated tiles and palettes (update_animated_tiles.asm, and
// home/load_room.asm). See room_animation.hpp.
#include "room_animation.hpp"
#include "../data/named.hpp"

namespace wl3::level {

void RoomAnimation::start_tiles()
{
	const RomPtr group = RomPtr(gb_, rom::ANIMATED_TILES_GROUPS.bank, rom::ANIMATED_TILES_GROUPS.addr) + animation_.tiles_group() * 2;
	animation_.tiles_frame_duration() = group[0];
	animation_.tiles_gfx() = group[1];
	animation_.tiles_frame() = 0;
	animation_.tiles_frame_count() = 0;
}

void RoomAnimation::start_palettes()
{
	const RomPtr cycles = RomPtr(gb_, rom::ROOM_PAL_CYCLES.bank, rom::ROOM_PAL_CYCLES.addr);
	const RomPtr cycle = cycles.with_addr(cycles.word(animation_.pal_cycle() * 2));
	const uint8_t duration = cycle[ROOM_PALCYCLE_LENGTH];
	animation_.pal_cycle_ptr() = cycle.addr();
	animation_.pal_cycle_duration() = duration;
	animation_.pal_cycle_counter() = duration >> 1;
	animation_.pal_cycle_index() = 0;
}

// A duration of 0 never ends
bool RoomAnimation::next_frame(Byte counter, uint8_t duration)
{
	if (!duration)
		return false;
	++counter;
	if (counter < duration)
		return false;
	counter = 0;
	return true;
}

void RoomAnimation::update_tiles()
{
	if (!time_left(20) || !next_frame(animation_.tiles_frame_count(), animation_.tiles_frame_duration()))
		return;
	const uint8_t next = static_cast<uint8_t>(animation_.tiles_frame() + 1);
	const uint8_t frame = next == FRAMES ? 0 : next;
	animation_.tiles_frame() = frame;

	// The group's 4 frames ($200 bytes) are at a page: the asm rotates the
	// frame into place
	const uint8_t page = static_cast<uint8_t>((rom::ANIMATED_TILES_GFX.addr >> 8) + animation_.tiles_gfx() * 2);
	const uint8_t rotated = static_cast<uint8_t>(frame << 4 | frame >> 4);
	const RomPtr tiles = RomPtr(gb_, rom::ANIMATED_TILES_GFX.bank,
		static_cast<uint16_t>((page << 8 | (rom::ANIMATED_TILES_GFX.addr & 0xff)) + ((rotated & 0x3f) << 3)));
	display_.use_vram(1);
	for (int i = 0; i < FRAME_SIZE; i++)
		mem_[v1Tiles2 + FIRST_TILE * TILE_SIZE + i] = tiles[i];
	display_.use_vram(0);
}

void RoomAnimation::update_palettes()
{
	if (!time_left(8) || !next_frame(animation_.pal_cycle_counter(), animation_.pal_cycle_duration()))
		return;
	const uint16_t cycle = animation_.pal_cycle_ptr();
	const uint8_t next = static_cast<uint8_t>(animation_.pal_cycle_index() + 1);
	const uint8_t index = next >= ROOM_PALCYCLE_LENGTH ? 0 : next;
	animation_.pal_cycle_index() = index;

	const uint8_t set = RomPtr(gb_, rom::ROOM_PAL_CYCLES.bank, static_cast<uint16_t>(cycle + index))[0];
	const RomPtr pals = RomPtr(gb_, 0x33, RomPtr(gb_, rom::ROOM_PAL_CYCLES.bank, static_cast<uint16_t>(rom::ROOM_PALS + set * 2)).word());
	const PaletteWriter shown(gb_, Palettes::BACKGROUND, 0);
	for (int i = 0; i < 8 * PAL_SIZE; i++)
		shown.write(pals[i]);
}

void update_room_animated_tiles(GB *gb)
{
	trace_entry(gb, BANK_UpdateRoomAnimatedTiles, ADDR_UpdateRoomAnimatedTiles); // it reads LY
	RoomAnimation(gb).update_tiles();
}

} // namespace wl3::level

namespace wl3::home {
void update_room_animated_pals(GB *gb) { level::RoomAnimation(gb).update_palettes(); }
} // namespace wl3::home
