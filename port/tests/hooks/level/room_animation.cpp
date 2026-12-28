// The tests' entry points into level/room_animation.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/room_animation.cpp"
#include "hook.hpp"

using wl3::level::RoomAnimation;

// No caller reads a register these leave
PORT_EX(InitRoomAnimatedTiles, 0, ALL_REGISTERS) { RoomAnimation(gb).start_tiles(); }
PORT_EX(InitRoomAnimatedPals, 0, ALL_REGISTERS) { RoomAnimation(gb).start_palettes(); }
PORT_EX(UpdateRoomAnimatedTiles, 0, ALL_REGISTERS) { wl3::level::update_room_animated_tiles(gb); }
PORT_EX(UpdateRoomAnimatedPals, 0, ALL_REGISTERS) { RoomAnimation(gb).update_palettes(); }
