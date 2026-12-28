// A room's animated tiles and palettes (update_animated_tiles.asm, and
// home/load_room.asm). See room_animation.hpp.
#include "room_animation.hpp"

namespace wl3::level {

void RoomAnimation::start_tiles()
{
	const RomPtr group = RomPtr::unmapped(gb_, BANK_AnimatedTilesGroups, ADDR_AnimatedTilesGroups) + mem_.animated_tiles_group() * 2;
	mem_.animated_tiles_frame_duration() = group[0];
	mem_.animated_tiles_gfx() = group[1];
	mem_.animated_tiles_frame() = 0;
	mem_.animated_tiles_frame_count() = 0;
}

void RoomAnimation::start_palettes()
{
	const RomPtr cycles = RomPtr::unmapped(gb_, BANK_RoomPalCycles, ADDR_RoomPalCycles);
	const RomPtr cycle = cycles.with_addr(cycles.word(mem_.room_pal_cycle() * 2));
	const uint8_t duration = cycle[ROOM_PALCYCLE_LENGTH];
	mem_.room_pal_cycle_ptr() = cycle.addr();
	mem_.room_pal_cycle_duration() = duration;
	mem_.room_pal_cycle_counter() = duration >> 1;
	mem_.room_pal_cycle_index() = 0;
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
	if (!time_left(20) || !next_frame(mem_.animated_tiles_frame_count(), mem_.animated_tiles_frame_duration()))
		return;
	const uint8_t next = static_cast<uint8_t>(mem_.animated_tiles_frame() + 1);
	const uint8_t frame = next == FRAMES ? 0 : next;
	mem_.animated_tiles_frame() = frame;

	// The group's 4 frames ($200 bytes) are at a page: the asm rotates the
	// frame into place
	const uint8_t page = static_cast<uint8_t>((ADDR_AnimatedTilesGfx >> 8) + mem_.animated_tiles_gfx() * 2);
	const uint8_t rotated = static_cast<uint8_t>(frame << 4 | frame >> 4);
	const RomPtr tiles = RomPtr::unmapped(gb_, BANK_AnimatedTilesGfx,
		static_cast<uint16_t>((page << 8 | (ADDR_AnimatedTilesGfx & 0xff)) + ((rotated & 0x3f) << 3)));
	mem_[rVBK] = 1;
	for (int i = 0; i < FRAME_SIZE; i++)
		mem_[v1Tiles2 + FIRST_TILE * TILE_SIZE + i] = tiles[i];
	mem_[rVBK] = 0;
}

void RoomAnimation::update_palettes()
{
	if (!time_left(8) || !next_frame(mem_.room_pal_cycle_counter(), mem_.room_pal_cycle_duration()))
		return;
	const uint16_t cycle = mem_.room_pal_cycle_ptr();
	const uint8_t next = static_cast<uint8_t>(mem_.room_pal_cycle_index() + 1);
	const uint8_t index = next >= ROOM_PALCYCLE_LENGTH ? 0 : next;
	mem_.room_pal_cycle_index() = index;

	const uint8_t set = RomPtr::unmapped(gb_, BANK_RoomPalCycles, static_cast<uint16_t>(cycle + index))[0];
	const RomPtr pals = RomPtr::unmapped(gb_, 0x33, RomPtr::unmapped(gb_, BANK_RoomPalCycles, static_cast<uint16_t>(ADDR_RoomPals + set * 2)).word());
	mem_[rBGPI] = BGPI_AUTOINC;
	for (int i = 0; i < 8 * PAL_SIZE; i++)
		mem_[rBGPD] = pals[i];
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

using wl3::level::RoomAnimation;

// No caller reads a register these leave
PORT_EX(InitRoomAnimatedTiles, 0, ALL_REGISTERS) { RoomAnimation(gb).start_tiles(); }
PORT_EX(InitRoomAnimatedPals, 0, ALL_REGISTERS) { RoomAnimation(gb).start_palettes(); }
PORT_EX(UpdateRoomAnimatedTiles, 0, ALL_REGISTERS) { wl3::level::update_room_animated_tiles(gb); }
PORT_EX(UpdateRoomAnimatedPals, 0, ALL_REGISTERS) { RoomAnimation(gb).update_palettes(); }
