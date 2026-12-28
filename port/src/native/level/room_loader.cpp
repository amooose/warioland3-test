// Loading a room (home/load_room.asm, load_room_gfx.asm). See
// room_loader.hpp.
#include "room_loader.hpp"
#include "load_objects.hpp"
#include "room_animation.hpp"

namespace wl3::level {

// ---- The header ----

// At $ffxx without one
RomPtr RoomLoader::room_header()
{
	const uint8_t level = mem_.level();
	const uint16_t rooms = RomPtr::unmapped(gb_, BANK_LevelHeaders, static_cast<uint16_t>(ADDR_LevelHeaders + level * 2)).word();
	if (rooms >> 8 == 0xff)
		return RomPtr(gb_, 0, 0xffff);
	const uint8_t bank = level < THE_GRASSLANDS_NIGHT_1 ? 0x30 : 0x31;
	const uint16_t room = RomPtr::unmapped(gb_, bank, static_cast<uint16_t>(rooms + static_cast<uint8_t>(mem_.level_room_id() * 2))).word();
	return RomPtr::unmapped(gb_, bank, room);
}

void RoomLoader::set_limits(RomPtr header)
{
	const uint8_t rows = header[1], columns = header[2];
	mem_.room_upper_y_limit() = rows >> 4;
	mem_.room_lower_y_limit() = rows & 0x0f;
	mem_.room_left_x_limit() = columns >> 4;
	mem_.room_right_x_limit() = columns & 0x0f;
}

void RoomLoader::load()
{
	mem_.prev_wario_screen_y_pos() = 0x70;
	mem_.cam_right_spacing() = 0x58;
	mem_.cam_left_spacing() = 0x58;

	const RomPtr header = room_header();
	if (header.addr() >> 8 == 0xff) {
		reset_game();
		return;
	}
	mem_.wario_spawn_pos() = header[0];
	set_limits(header);
	mem_.camera_config_flags() = header[3];
	mem_.object_group() = header[4];
	in_objects_wram([&] {
		routines_.in_bank(BANK_LoadObjectGroupData, ADDR_LoadObjectGroupData, [&] { load_object_group(gb_); });
	});
	mem_.animated_tiles_group() = header[5];
	mem_.room_pal_cycle() = header[6];
	RoomAnimation animation(gb_);
	animation.start_tiles();
	animation.start_palettes();
	mem_.room() = header[7];
	routines_.in_bank(BANK_LoadRoomGfx, ADDR_LoadRoomGfx, [&] { load_graphics(); });

	// The limits again, in rows and columns of the object map
	const uint8_t end_row = static_cast<uint8_t>(MAP_TOP + (mem_.room_lower_y_limit() << 4));
	const uint8_t end_column = static_cast<uint8_t>(0xb0 + (mem_.room_right_x_limit() << 3));
	mem_.unk_c0c4() = end_row ? end_row : 0xff;
	mem_.unk_c0c5() = static_cast<uint8_t>(MAP_TOP + (mem_.room_upper_y_limit() << 4));
	mem_.unk_c0c7() = end_column ? end_column : 0xff;
	mem_.unk_c0c6() = static_cast<uint8_t>(0xb0 + (mem_.room_left_x_limit() << 3));
}

// ---- The graphics ----

void RoomLoader::load_graphics()
{
	const uint16_t data = mem_.word(static_cast<uint16_t>(ADDR_RoomBlockAndGfxData + mem_.room() * 2));
	if (data >> 8 == 0xff) {
		reset_game();
		return;
	}
	const uint8_t functions = mem_[data];
	mem_.room_block_function_table() = functions;
	mem_.room_tile_map() = mem_[data + 1];
	mem_.room_main_tiles() = mem_[data + 2];
	mem_.room_special_tiles() = mem_[data + 3];
	mem_.room_palettes() = mem_[data + 4];

	mem_.room_block_function_table_bank() = static_cast<uint8_t>(BANK_LEVEL_DATA + functions / 6);
	load_block_tiles();
	load_block_functions();
	mem_.unk_c0d0() = mem_.room_block_function_table_bank();
	load_block_attributes();
	mem_.room_main_tiles_bank() = static_cast<uint8_t>(BANK_MAIN_TILES + (mem_.room_main_tiles() >> 3));
	load_main_tiles();
	mem_.room_special_tiles_bank() = static_cast<uint8_t>(BANK_SPECIAL_TILES + (mem_.room_special_tiles() >> 3));
	load_special_tiles();
	mem_.palette_bank() = BANK_LEVEL_PALETTES;
	load_palettes();
}

void RoomLoader::load_block_functions()
{
	const uint8_t table = mem_.room_block_function_table();
	const uint16_t functions = RomPtr::unmapped(gb_, BANK_BlockFunctionTablePointers,
		static_cast<uint16_t>(ADDR_BlockFunctionTablePointers + static_cast<uint8_t>(table * 2))).word();
	if (functions >> 8 == 0xff) {
		reset_game();
		return;
	}
	const bool second_group = table >= NUM_BLOCK_FUNCTION_TABLES_GROUP_1 - 1;
	home::copy(gb_, RomPtr::unmapped(gb_, second_group ? BANK_BLOCK_FUNCTIONS_2 : BANK_BlockFunctionTablePointers, functions),
		&mem_.block_function_table(), 0x100);
}

void RoomLoader::load_block_tiles()
{
	copy_from(mem_.room_block_function_table_bank(), pointer(ADDR_RoomBlockTilesPointers, mem_.room_block_function_table()),
		&mem_.room_block_tiles(), 4 * NUM_ROOM_BLOCK_TYPES);
}

void RoomLoader::load_block_attributes()
{
	const uint8_t bank = mem_.unk_c0d0();
	const RomPtr attributes(gb_, bank, pointer(ADDR_RoomBlockAttributePointers, mem_.room_tile_map()));
	mem_.temp_bank() = bank;
	routines_.in_bank(bank, ADDR_Decompress, [&] { routines_.decompress(attributes, &mem_.room_block_attributes()); });
}

void RoomLoader::load_main_tiles()
{
	copy_from(mem_.room_main_tiles_bank(), pointer(ADDR_LevelMainTilesPointers, mem_.room_main_tiles()), v0Tiles2, 0x800);
}

void RoomLoader::load_special_tiles()
{
	mem_[rVBK] = 1;
	copy_from(mem_.room_special_tiles_bank(), pointer(ADDR_SpecialTilesPointers, mem_.room_special_tiles()), v0Tiles2, 0x800);
	mem_[rVBK] = 0;
}

void RoomLoader::load_palettes()
{
	const uint8_t bank = mem_.palette_bank();
	const RomPtr pals(gb_, bank, pointer(ADDR_RoomPals, mem_.room_palettes()));
	mem_.temp_bank() = bank;
	routines_.in_bank(bank, ADDR_LoadPalsToTempPals1, [&] { routines_.load_bg_pals(pals); });
}

} // namespace wl3::level

using wl3::level::RoomLoader;

// No caller reads a register these leave
PORT_EX(LoadRoom, 0, ALL_REGISTERS) { RoomLoader(gb).load(); }
PORT_EX(LoadRoomGfx, 0, ALL_REGISTERS) { RoomLoader(gb).load_graphics(); }
PORT_EX(LoadBlockFunctionTable, 0, ALL_REGISTERS) { RoomLoader(gb).load_block_functions(); }
PORT_EX(Func_298d, 0, ALL_REGISTERS) { RoomLoader(gb).load_block_tiles(); }
PORT_EX(LoadRoomTileMap, 0, ALL_REGISTERS) { RoomLoader(gb).load_block_attributes(); }
PORT_EX(LoadRoomMainTiles, 0, ALL_REGISTERS) { RoomLoader(gb).load_main_tiles(); }
PORT_EX(LoadRoomSpecialTiles, 0, ALL_REGISTERS) { RoomLoader(gb).load_special_tiles(); }
PORT_EX(LoadRoomPalettes, 0, ALL_REGISTERS) { RoomLoader(gb).load_palettes(); }
