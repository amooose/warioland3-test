// Loading a room (home/load_room.asm, load_room_gfx.asm). See
// room_loader.hpp.
#include "room_loader.hpp"
#include "load_objects.hpp"
#include "room_animation.hpp"
#include "../data/named.hpp"

namespace wl3::level {

// ---- The header ----

// At $ffxx without one
RomPtr RoomLoader::room_header()
{
	const uint8_t level = progress_.level();
	const uint16_t rooms = RomPtr(gb_, rom::LEVEL_HEADERS.bank, static_cast<uint16_t>(rom::LEVEL_HEADERS.addr + level * 2)).word();
	if (rooms >> 8 == 0xff)
		return RomPtr(gb_, 0, 0xffff);
	const uint8_t bank = level < THE_GRASSLANDS_NIGHT_1 ? 0x30 : 0x31;
	const uint16_t room = RomPtr(gb_, bank, static_cast<uint16_t>(rooms + static_cast<uint8_t>(room_.level_room_id() * 2))).word();
	return RomPtr(gb_, bank, room);
}

void RoomLoader::set_limits(RomPtr header)
{
	const uint8_t rows = header[1], columns = header[2];
	room_.upper_y_limit() = rows >> 4;
	room_.lower_y_limit() = rows & 0x0f;
	room_.left_x_limit() = columns >> 4;
	room_.right_x_limit() = columns & 0x0f;
}

void RoomLoader::load()
{
	wario_.prev_wario_screen_y_pos() = 0x70;
	camera_.cam_right_spacing() = 0x58;
	camera_.cam_left_spacing() = 0x58;

	const RomPtr header = room_header();
	if (header.addr() >> 8 == 0xff) {
		reset_game();
		return;
	}
	room_.wario_spawn_pos() = header[0];
	set_limits(header);
	camera_.config_flags() = header[3];
	object_.group() = header[4];
	load_object_group(gb_);
	animation_.tiles_group() = header[5];
	animation_.pal_cycle() = header[6];
	RoomAnimation animation(gb_);
	animation.start_tiles();
	animation.start_palettes();
	room_.room() = header[7];
	load_graphics();

	// The limits again, in rows and columns of the object map
	const uint8_t end_row = static_cast<uint8_t>(MAP_TOP + (room_.lower_y_limit() << 4));
	const uint8_t end_column = static_cast<uint8_t>(0xb0 + (room_.right_x_limit() << 3));
	room_.bottom_edge() = end_row ? end_row : 0xff;
	room_.top_edge() = static_cast<uint8_t>(MAP_TOP + (room_.upper_y_limit() << 4));
	room_.right_edge() = end_column ? end_column : 0xff;
	room_.left_edge() = static_cast<uint8_t>(0xb0 + (room_.left_x_limit() << 3));
}

// ---- The graphics ----

void RoomLoader::load_graphics()
{
	const uint16_t data = mem_.word(static_cast<uint16_t>(rom::ROOM_BLOCK_AND_GFX_DATA + room_.room() * 2));
	if (data >> 8 == 0xff) {
		reset_game();
		return;
	}
	const uint8_t functions = mem_[data];
	room_.block_function_table() = functions;
	room_.tile_map() = mem_[data + 1];
	room_.main_tiles() = mem_[data + 2];
	room_.special_tiles() = mem_[data + 3];
	room_.room_palettes() = mem_[data + 4];

	room_.block_function_table_bank() = static_cast<uint8_t>(BANK_LEVEL_DATA + functions / 6);
	load_block_tiles();
	load_block_functions();
	room_.loaded_block_function_bank() = room_.block_function_table_bank();
	load_block_attributes();
	room_.main_tiles_bank() = static_cast<uint8_t>(BANK_MAIN_TILES + (room_.main_tiles() >> 3));
	load_main_tiles();
	room_.special_tiles_bank() = static_cast<uint8_t>(BANK_SPECIAL_TILES + (room_.special_tiles() >> 3));
	load_special_tiles();
	room_.palette_bank() = BANK_LEVEL_PALETTES;
	load_palettes();
}

void RoomLoader::load_block_functions()
{
	const uint8_t table = room_.block_function_table();
	const uint16_t functions = RomPtr(gb_, rom::BLOCK_FUNCTION_TABLE_POINTERS.bank,
		static_cast<uint16_t>(rom::BLOCK_FUNCTION_TABLE_POINTERS.addr + static_cast<uint8_t>(table * 2))).word();
	if (functions >> 8 == 0xff) {
		reset_game();
		return;
	}
	const bool second_group = table >= NUM_BLOCK_FUNCTION_TABLES_GROUP_1 - 1;
	home::copy(gb_, RomPtr(gb_, second_group ? BANK_BLOCK_FUNCTIONS_2 : rom::BLOCK_FUNCTION_TABLE_POINTERS.bank, functions),
		&blocks_state_.block_function_table(), 0x100);
}

void RoomLoader::load_block_tiles()
{
	copy_from(room_.block_function_table_bank(), pointer(rom::ROOM_BLOCK_TILES_POINTERS, room_.block_function_table()),
		&room_.block_tiles(), 4 * NUM_ROOM_BLOCK_TYPES);
}

void RoomLoader::load_block_attributes()
{
	const uint8_t bank = room_.loaded_block_function_bank();
	const RomPtr attributes(gb_, bank, pointer(rom::ROOM_BLOCK_ATTRIBUTE_POINTERS, room_.tile_map()));
	game_.temp_bank() = bank;
	routines_.decompress(attributes, &room_.block_attributes());
}

void RoomLoader::load_main_tiles()
{
	copy_from(room_.main_tiles_bank(), pointer(rom::LEVEL_MAIN_TILES_POINTERS, room_.main_tiles()), v0Tiles2, 0x800);
}

void RoomLoader::load_special_tiles()
{
	display_.use_vram(1);
	copy_from(room_.special_tiles_bank(), pointer(rom::SPECIAL_TILES_POINTERS, room_.special_tiles()), v0Tiles2, 0x800);
	display_.use_vram(0);
}

void RoomLoader::load_palettes()
{
	const uint8_t bank = room_.palette_bank();
	const RomPtr pals(gb_, bank, pointer(rom::ROOM_PALS, room_.room_palettes()));
	game_.temp_bank() = bank;
	routines_.load_bg_pals(pals);
}

} // namespace wl3::level
