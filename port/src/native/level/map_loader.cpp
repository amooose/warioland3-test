// Loading a level's block and object maps (home/load_level.asm,
// home/decompress_level_data.asm). See map_loader.hpp.
#include "map_loader.hpp"

namespace wl3::level {

// put gets each byte of the map (with the bits of mask), and its place
template <class F>
void MapLoader::decompress(uint8_t mask, uint8_t first_column, uint8_t columns, F put)
{
	RomPtr src = RomPtr::unmapped(gb_, mem_.temp_bank(), mem_.compressed_level_block_map_ptr());
	uint16_t row = MAP_TOP << 8;
	int column = 0;
	auto next = [&] {
		const uint8_t value = *src;
		++src;
		return value;
	};
	auto put_next = [&](uint8_t value) {
		put(mem_[static_cast<uint16_t>(row + first_column + column)], value);
		if (++column < columns)
			return;
		column = 0;
		row = static_cast<uint16_t>(row + 0x100);
		if (row >> 8 == MAP_END) {
			row = MAP_TOP << 8;
			map_sram(static_cast<uint8_t>(mem_.sram_bank() + 1));
		}
	};
	in_sram(BANK_sLevelBlockObjectMap, [&] {
		while (uint8_t count = next()) {
			if (count & 0x80) {
				for (int n = count & 0x7f ? count & 0x7f : 256; n; n--)
					put_next(next() & mask);
			} else {
				mem_.repeat_byte() = next() & mask;
				while (count--)
					put_next(mem_.repeat_byte());
			}
		}
	});
}

void MapLoader::load_block_map()
{
	if (!resuming())
		decompress(0xff, 0, LEVEL_WIDTH, [](Byte at, uint8_t value) { at = value; });
}

void MapLoader::load_object_map()
{
	decompress(0xff, OBJECT_MAP_COLUMN, LEVEL_WIDTH / 2, [](Byte at, uint8_t value) { at = value; });
}

RomPtr MapLoader::find_maps()
{
	const RomPtr levels = RomPtr::unmapped(gb_, BANK_LevelBlockAndObjectMaps, ADDR_LevelBlockAndObjectMaps);
	const RomPtr maps = levels.with_addr(levels.word(mem_.level() * 2));
	if (maps.addr() >> 8 != 0xff)
		return maps;
	gb_tail_jump(gb_, ADDR_InvalidLevelData);
	return levels.with_addr(0);
}

// Its maps: the block map's address, their bank, the object map's address
void MapLoader::load()
{
	const RomPtr maps = find_maps();
	if (!maps.addr())
		return;
	const uint8_t bank = maps[2];
	point_to(bank, maps.word());
	load_block_map();
	point_to(bank, maps.word(3));
	if (!resuming())
		load_object_map();
}

void MapLoader::restore_objects()
{
	const RomPtr maps = find_maps();
	if (!maps.addr())
		return;
	point_to(maps[2], maps.word());
	if (!resuming())
		decompress(BLOCK_HAS_OBJECT, 0, LEVEL_WIDTH, [](Byte at, uint8_t value) { at |= value; });
}

} // namespace wl3::level

using wl3::level::MapLoader;

PORT_EX(InvalidLevelData, HOOK_MANUAL_RET, ALL_REGISTERS) { gb->cpu.pc = ADDR_Init; }
// No caller reads a register these leave
PORT_EX(LoadLevelBlockMapAndObjects, 0, ALL_REGISTERS) { MapLoader(gb).load(); }
PORT_EX(DecompressLevelBlockMap, 0, ALL_REGISTERS) { MapLoader(gb).load_block_map(); }
PORT_EX(DecompressLevelObjectMap, 0, ALL_REGISTERS) { MapLoader(gb).load_object_map(); }
PORT_EX(ReloadLevelObjects, 0, ALL_REGISTERS) { MapLoader(gb).restore_objects(); }
