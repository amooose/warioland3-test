// The picture of a player: Wario's sprites as one game drew them, put
// together for the other to draw. Their tiles are sent once each: a game
// shows the same few thousand again and again.
#pragma once

#include "coop.hpp"
#include "network.hpp"

#include <array>
#include <map>
#include <optional>
#include <vector>

namespace wl3::coop {

using Tile = std::array<uint8_t, 16>;

// This player, as drawn
class OwnPicture {
public:
	void start(); // with another player, who has none of the tiles
	void clear() { parts_.clear(); } // he's somewhere else
	// Where he is in the level, and as his sprites have it (round the
	// screen's edges, they wrap)
	struct Anchor {
		int x, y;
		uint8_t screen_x, screen_y;
	};
	// Wario's sprites are in the virtual OAM from byte first to end; the
	// screen's top left is at x, y
	void drawn(int first, int end, int x, int y, std::optional<Anchor> wario);
	// After the frame: takes them, once they and their tiles are in place
	void look(const GB *gb);
	// Whether he was drawn in the last frame, and the screen he was on
	bool shown() const { return shown_; }
	int screen_x() const { return x_; }
	int screen_y() const { return y_; }
	bool has_sprite(int sprite) const { return shown_ && sprite * 4 >= first_ && sprite * 4 < end_; }

	// Any tiles the other player doesn't have, then him
	void write(Connection &to, Writer &frame);

private:
	struct Part {
		int x, y;
		uint8_t attributes;
		uint16_t tile;
	};
	uint16_t number_of(const Tile &tile);

	std::map<Tile, uint16_t> numbers_;
	std::vector<Tile> new_tiles_;
	std::vector<Part> parts_;
	std::array<uint8_t, 64> palettes_{};
	bool drawn_ = false, shown_ = false;
	int first_ = 0, end_ = 0, x_ = 0, y_ = 0;
	int next_first_ = 0, next_end_ = 0, next_x_ = 0, next_y_ = 0;
	std::optional<Anchor> next_wario_;
};

// The other one
class PartnerPicture {
public:
	void start();
	void take_tiles(Reader &message);
	void read(Reader &frame);
	// Where they are on a screen that's at x, y
	void place(int x, int y);
	const PlayerPicture &picture() const { return picture_; }

private:
	struct Part {
		int x, y;
		uint8_t attributes;
		uint16_t tile;
	};
	std::vector<Tile> tiles_;
	std::vector<Part> parts_;
	PlayerPicture picture_;
};

} // namespace wl3::coop
