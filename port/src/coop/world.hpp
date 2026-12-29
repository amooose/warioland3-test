// What both players share of the world: the level's blocks, the keys, the
// coins, and what the save keeps of the treasures.
//
// The game doesn't say what it changes. Between two frames this looks for
// what's different from what it knew, tells the other player, and puts in
// what the other player told.
#pragma once

#include "../native/native.hpp"
#include "network.hpp"

#include <array>
#include <map>

namespace wl3::coop {

// The level's block and object maps: $30 rows of $100 bytes, over two SRAM
// banks
class LevelMap {
public:
	static constexpr int SIZE = 0x3000;
	static constexpr int OBJECTS = 0xb0; // the object map's first column
	explicit LevelMap(GB *gb) : gb_(gb) {}
	uint8_t &operator[](int at) const { return gb_->sram[at < 0x2000 ? 1 : 2][at & 0x1fff]; }
	// What of a byte is shared: not whether a player has spawned its object
	static uint8_t shared(int at) { return (at & 0xff) < OBJECTS ? 0x7f : 0xff; }

private:
	GB *gb_;
};

class World {
public:
	static constexpr int TREASURE_BYTES = 13, COIN_FLAG_BYTES = 4;

	// ---- The level ----

	void enter_level(GB *gb); // its map's just been loaded
	void collect_blocks(GB *gb, uint8_t level, Connection &to); // sends what changed
	void take_blocks(Reader &message, uint8_t level); // done by apply_blocks
	void write_map(GB *gb, Writer &message) const; // all of it
	void read_map(GB *gb, Reader &message);
	void apply_blocks(GB *gb);

	// ---- What's kept ----

	// The game goes on in this save (from the title, or the other player's)
	void enter_game(GB *gb);
	void collect_progress(GB *gb, Connection &to, bool all);
	void take_coins(GB *gb, int change, bool in_game);
	void take_progress(Reader &message);
	// Whether the other player found a treasure this one didn't have; which
	int apply_progress(GB *gb);

private:
	struct Progress {
		std::array<uint8_t, TREASURE_BYTES> treasures{};
		std::array<uint8_t, COIN_FLAG_BYTES> coin_flags{};
		uint8_t power_up = 0, modes = 0;
		bool operator==(const Progress &) const = default;
		void add(const Progress &other);
	};
	static Progress progress_of(GB *gb);
	static int coins_of(GB *gb);
	static void set_coins(GB *gb, int coins);
	void draw_block(GB *gb, int at) const;

	std::array<uint8_t, LevelMap::SIZE> known_{};
	std::map<int, uint8_t> to_apply_; // blocks the other player changed
	std::map<int, int> to_draw_; // blocks, and for how many frames yet

	Progress shared_;
	int coins_ = -1; // -1: not known yet
};

} // namespace wl3::coop
