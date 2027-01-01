// Where the game asks the co-op about the other player. Without one these do
// nothing, and the game is as it is alone.
#pragma once

#include "../native/native.hpp"

#include <array>
#include <optional>
#include <vector>

namespace wl3::coop {

// ---- For the level ----

// The level's just been loaded (or reloaded)
void level_loaded(GB *gb);
// The level to go into where this one would be: the one the other player's
// already in, if that's the same one by another time of day or with other
// treasures
uint8_t agree_on_level(GB *gb, uint8_t level);
// The objects have all been cleared, for a room's start
void objects_cleared(GB *gb);
// Whether the room Wario's going into keeps its objects as they are: the
// other player's there. Not where they've lost to a boss: that starts again,
// for both.
bool keep_objects(GB *gb);
// Whether the object in this slot is the other player's to move
bool is_partners(GB *gb, int slot);
// Whether the other player has the object of this block of the map (as
// ObjectSlot's map_spot), so that it shouldn't appear here again
bool partner_has(uint8_t spot_hi, uint8_t spot_lo);
// The other player's Wario, for an object that watches for him: where he is in
// the level and his transformation, if he's in the same room
struct PartnerWario {
	int x, y;
	uint8_t transformation;
};
std::optional<PartnerWario> partner_wario(GB *gb);
// A boss is done with this player's Wario: whether the other player's still
// fighting, so that the boss goes on, soon in their game
bool hand_over_battle(GB *gb);

// ---- For drawing ----

// The player's own sprites are in the virtual OAM from this byte to its end:
// in the level, and on the map
void drew_wario(GB *gb, uint8_t first);
void drew_map_wario(GB *gb, uint8_t first);

struct PlayerTile {
	int x, y; // on the screen
	uint8_t attributes; // as a sprite's: its palette and priority (never flipped)
	const std::array<uint8_t, 16> *tile;
};
struct PlayerPicture {
	std::vector<PlayerTile> tiles;
	std::array<uint8_t, 64> palettes{}; // as gb->obj_pal
};
// The other player, if they're in view
const PlayerPicture *partner_picture(const GB *gb);
// Whether this sprite's this player's, as the second player: drawn in the
// second player's colours
bool in_second_colours(const GB *gb, int sprite);
bool partner_is_second();
// A sprite colour (RGB555) as the second player has it
uint16_t second_colour(uint16_t colour);

} // namespace wl3::coop
