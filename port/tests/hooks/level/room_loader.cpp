// The tests' entry points into level/room_loader.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/room_loader.cpp"
#include "hook.hpp"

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
