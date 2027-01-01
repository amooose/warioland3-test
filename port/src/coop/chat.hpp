// The chat: what the players say to each other, and the line being typed.
// It's drawn over the game, by the window, so it's there wherever either
// player is and the game knows nothing of it.
#pragma once

#include <chrono>
#include <cstdint>
#include <deque>
#include <string>

namespace wl3::coop {

class Chat {
public:
	enum Speaker : uint8_t { HOST, GUEST, NOTICE };
	static constexpr size_t LONGEST = 120; // characters

	void add(Speaker who, const std::string &text);

	void open() { typing_ = true; }
	bool typing() const { return typing_; }
	void type(const std::string &text);
	void erase();
	// The line's done: what was typed
	std::string close();

	// Draws it on a clear picture, in ARGB; false if there's nothing to see
	bool draw(uint32_t *pixels, int width, int height) const;

	// Only what the font has, and not too much of it, whoever it's from
	static std::string readable(const std::string &utf8);

private:
	using Clock = std::chrono::steady_clock;
	struct Line {
		Speaker who;
		std::string text;
		Clock::time_point at;
	};
	std::deque<Line> lines_;
	bool typing_ = false;
	std::string typed_;
};

} // namespace wl3::coop
