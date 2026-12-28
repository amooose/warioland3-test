// Wario's collisions with the level's blocks. Each check touches the
// blocks at points around his collision box (block_types.hpp says what
// that does), until one stops him, and gives its result: 0 if none did,
// or the object he stands on (wIsOnSteppableObject).
#pragma once

#include "../native.hpp"

namespace wl3::level {

uint8_t check_centre_collision(GB *gb); // what he stands on
uint8_t check_front_collision(GB *gb); // the side he faces, breaking blocks
uint8_t check_up_collision(GB *gb); // above him, breaking blocks
uint8_t check_airborne_collision(GB *gb); // what he lands on
// Moved down with what he stands on: the floor transition, if he's on the
// next floor now
void follow_ground(GB *gb);
uint8_t check_right_collision(GB *gb); // like the front, on one side
uint8_t check_left_collision(GB *gb);
uint8_t check_ground(GB *gb); // the block under him
uint8_t check_sides(GB *gb); // the blocks at his feet's sides (touched_floor: a thin floor)
// The block his body is in, `height` pixels up: water, ladders, doors...
template <int height> uint8_t check_body(GB *gb);

// The block at hPos, as the point given (a COLLISION_*) of an object, or
// of Wario
uint8_t check_block(GB *gb, uint8_t points);
inline uint8_t check_block_below(GB *gb) { return check_block(gb, COLLISION_DOWN); }
// Then the one beside it. (Past the map's edge there's none, and the last
// result stands.)
uint8_t check_block_beside(GB *gb, bool right, uint8_t last);
// Wario's side against an object's blocks
uint8_t check_wario_bottom(GB *gb, bool right);

} // namespace wl3::level
