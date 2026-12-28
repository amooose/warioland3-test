// What the game's data is: every piece of the ROM that isn't code, and the
// asset file it's kept in. Generated from the disassembly by
// tools/catalog.cpp (generated/asset_catalog.cpp).
#pragma once

#include <cstdint>
#include <span>

namespace wl3::assets {

// A file with one piece of data in it
struct File {
	enum Kind : uint8_t {
		GRAPHICS, // tiles, as a PNG
		TEXT, // a tilemap of the font's characters, 16 to a line
		BINARY, // maps and the like, as they are
	};
	const char *path; // in the assets' folder
	Kind kind;
	bool packed; // in the ROM (Decompress)
	bool interleaved; // graphics: columns of two tiles (8x16 sprites)
	uint8_t columns; // graphics: tiles across the picture
	uint32_t rom; // where the ROM has it
	uint16_t stored, size; // there, and unpacked
};

// A labelled table in a text file with others: the ones of a source file of
// the disassembly
struct Table {
	enum Kind : uint8_t {
		BYTES,
		COLOURS, // little-endian RGB555
		CREDITS, // the credits' text
	};
	const char *path;
	const char *label;
	Kind kind;
	uint32_t rom;
	uint16_t size;
};

// A character of the game's text, in UTF-8
struct Character {
	const char *text;
	uint8_t code;
};

extern const std::span<const File> FILES;
extern const std::span<const Table> TABLES; // each file's together, in the ROM's order
extern const std::span<const Character> TEXT_CHARACTERS, CREDITS_CHARACTERS;

} // namespace wl3::assets
