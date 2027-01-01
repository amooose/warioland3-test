// The messages between the two games
#pragma once

#include <cstdint>

namespace wl3::coop {

constexpr uint32_t MAGIC = 0x43334c57; // "WL3C"
constexpr uint16_t VERSION = 5; // of the messages and what the games do with them: both players need the same

enum Message : uint8_t {
	HELLO = 1,      // magic, version, the ROM's CRC
	WELCOME,        // an Answer
	STATE,          // the game as it is there, for whoever goes there
	FRAME,          // where the player is and what they move, every frame
	TILES,          // tiles of the player's sprites, before the first frame with them
	BLOCKS,         // blocks of the level that changed
	ASK_FOR_LEVEL,  // the level as it is, for whoever comes into it
	LEVEL,
	COINS,          // so many more, or fewer
	MUSICAL_COINS,  // so many more in the level
	PROGRESS,       // the treasures and the rest of what's saved
	OBJECT_ENDED,   // an object's gone, or nobody's any more
	OBJECT_TOUCHED, // what a touch did to an object the other player keeps
	LEVEL_ENDED,    // by a treasure
	ASK_TO_COME,    // for a STATE
	GOODBYE,
	CHAT,           // what the player says
	BATTLE_RESTARTS, // in the room where they lost it: whoever's sent this has come in again
};

enum Answer : uint8_t { COME_IN, FULL, OTHER_VERSION };

} // namespace wl3::coop
