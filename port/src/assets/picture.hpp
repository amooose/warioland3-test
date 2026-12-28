// Pictures in the game's four shades, as PNG files.
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace wl3::assets {

struct Picture {
	int width = 0, height = 0;
	std::vector<uint8_t> shades; // a colour index for each pixel: 0 (white) to 3 (black)
};

// Greyscale, two bits to a pixel
bool write_png(const std::string &path, const Picture &picture);
// Any PNG that isn't interlaced (an editor may save another format than the
// one written): each colour becomes the nearest shade. Without a value, why
// not is in `error`.
std::optional<Picture> read_png(const std::string &path, std::string &error);

} // namespace wl3::assets
