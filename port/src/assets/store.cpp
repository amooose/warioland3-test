// Extracts the assets from a ROM, and loads them. See assets.h.
#include "store.hpp"
#include "catalog.hpp"
#include "files.hpp"
#include "picture.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

namespace wl3::assets {

namespace {

using Bytes = std::vector<uint8_t>;
using View = std::span<const uint8_t>;

constexpr char VERSION_FILE[] = "version.txt"; // written last: the folder is complete
constexpr char VERSION[] = "1\n";
constexpr int TILE_BYTES = 16, TEXT_COLUMNS = 16;
constexpr uint8_t BLANK_CELL = 0x7f; // of a text's tilemap

// ---- Packed data (Decompress) ----

Bytes unpack(View rom, uint32_t at)
{
	Bytes out;
	while (const uint8_t command = rom[at++]) {
		if (command & 0x80) {
			const int n = command & 0x7f ? command & 0x7f : 256;
			out.insert(out.end(), &rom[at], &rom[at] + n);
			at += static_cast<uint32_t>(n);
		} else {
			out.insert(out.end(), command, rom[at++]);
		}
	}
	return out;
}

// ---- Graphics ----

// Where a tile of a picture is in the data. Interleaved, each column of two
// is next to the other (8x16 sprites).
size_t tile_place(size_t row, size_t column, size_t columns, bool interleaved)
{
	return interleaved ? (row / 2 * columns + column) * 2 + row % 2 : row * columns + column;
}

size_t tile_rows(const File &file)
{
	const size_t row = static_cast<size_t>(file.columns) * TILE_BYTES;
	const size_t rows = (file.size + row - 1) / row;
	return file.interleaved ? (rows + 1) / 2 * 2 : rows;
}

Picture draw_tiles(const File &file, View data)
{
	Picture picture{file.columns * 8, static_cast<int>(tile_rows(file) * 8), {}};
	picture.shades.resize(static_cast<size_t>(picture.width) * picture.height);
	for (int y = 0; y < picture.height; y++) {
		for (int x = 0; x < picture.width; x++) {
			const size_t line = tile_place(y / 8, x / 8, file.columns, file.interleaved) * TILE_BYTES + y % 8 * 2;
			if (line + 1 < data.size())
				picture.shades[static_cast<size_t>(y) * picture.width + x] =
					static_cast<uint8_t>((data[line] >> (7 - x % 8) & 1) | (data[line + 1] >> (7 - x % 8) & 1) << 1);
		}
	}
	return picture;
}

Bytes read_tiles(const File &file, const Picture &picture)
{
	Bytes data(tile_rows(file) * file.columns * TILE_BYTES);
	for (int y = 0; y < picture.height; y++) {
		for (int x = 0; x < picture.width; x++) {
			const size_t line = tile_place(y / 8, x / 8, file.columns, file.interleaved) * TILE_BYTES + y % 8 * 2;
			const uint8_t shade = picture.shades[static_cast<size_t>(y) * picture.width + x];
			data[line] |= static_cast<uint8_t>((shade & 1) << (7 - x % 8));
			data[line + 1] |= static_cast<uint8_t>((shade >> 1) << (7 - x % 8));
		}
	}
	data.resize(file.size);
	return data;
}

// ---- Text ----

// A byte with no character of its own is written {xx}.
class Alphabet {
public:
	explicit Alphabet(std::span<const Character> characters) : characters_(characters) {}

	void write(std::string &out, uint8_t code) const
	{
		for (const Character &c : characters_) {
			if (c.code == code) {
				out += c.text;
				return;
			}
		}
		write_code(out, code);
	}
	static void write_code(std::string &out, uint8_t code)
	{
		char text[8];
		std::snprintf(text, sizeof text, "{%02x}", code);
		out += text;
	}

	// Takes a character off the front of text
	std::optional<uint8_t> read(std::string_view &text) const
	{
		unsigned code;
		if (text.size() >= 4 && text[3] == '}' && std::sscanf(std::string(text.substr(0, 4)).c_str(), "{%2x}", &code) == 1) {
			text.remove_prefix(4);
			return static_cast<uint8_t>(code);
		}
		const Character *best = nullptr;
		for (const Character &c : characters_)
			if (text.starts_with(c.text) && (!best || std::strlen(c.text) > std::strlen(best->text)))
				best = &c;
		if (!best)
			return std::nullopt;
		text.remove_prefix(std::strlen(best->text));
		return best->code;
	}

private:
	std::span<const Character> characters_;
};

const Alphabet &text_alphabet()
{
	static const Alphabet alphabet(TEXT_CHARACTERS);
	return alphabet;
}

const Alphabet &credits_alphabet()
{
	static const Alphabet alphabet(CREDITS_CHARACTERS);
	return alphabet;
}

std::string_view next_line(std::string_view &text)
{
	const size_t end = text.find('\n');
	std::string_view line = text.substr(0, end);
	text.remove_prefix(end == std::string_view::npos ? text.size() : end + 1);
	if (line.ends_with('\r'))
		line.remove_suffix(1);
	return line;
}

// The blank cells that end a line aren't written.
std::string write_text(View cells)
{
	std::string out;
	for (size_t at = 0; at < cells.size(); at += TEXT_COLUMNS) {
		const View line = cells.subspan(at, std::min<size_t>(TEXT_COLUMNS, cells.size() - at));
		size_t end = line.size();
		while (end && line[end - 1] == BLANK_CELL)
			end--;
		for (uint8_t cell : line.first(end))
			text_alphabet().write(out, cell);
		out += '\n';
	}
	return out;
}

std::optional<Bytes> read_text(std::string_view text, std::string &error)
{
	Bytes cells;
	while (!text.empty()) {
		std::string_view line = next_line(text);
		const size_t start = cells.size();
		while (!line.empty()) {
			const std::string rest(line);
			const std::optional<uint8_t> cell = text_alphabet().read(line);
			if (!cell) {
				error = "has a character that isn't in the game's font: " + rest;
				return std::nullopt;
			}
			cells.push_back(*cell);
		}
		if (cells.size() - start > TEXT_COLUMNS) {
			error = "has a line of more than 16 characters";
			return std::nullopt;
		}
		cells.resize(start + TEXT_COLUMNS, BLANK_CELL);
	}
	return cells;
}

// ---- Tables ----

// A text file of them: each under [its label]. Lines that start with ; say
// nothing.
void write_table(std::string &out, const Table &table, View data)
{
	out += std::string("[") + table.label + "]\n";
	char text[16];
	switch (table.kind) {
	case Table::BYTES:
		for (size_t i = 0; i < data.size(); i++) {
			std::snprintf(text, sizeof text, "%02x%c", data[i], i % 16 == 15 || i + 1 == data.size() ? '\n' : ' ');
			out += text;
		}
		break;
	case Table::COLOURS:
		for (size_t i = 0; i + 1 < data.size(); i += 2) {
			const unsigned colour = data[i] | data[i + 1] << 8;
			std::snprintf(text, sizeof text, "%u,%u,%u%s", colour & 31, colour >> 5 & 31, colour >> 10 & 31,
				i % 8 == 6 || i + 2 == data.size() ? "\n" : "  ");
			out += text;
		}
		break;
	case Table::CREDITS: {
		bool line_start = true;
		for (uint8_t code : data) {
			std::string c;
			credits_alphabet().write(c, code);
			if (line_start && (c == "[" || c == ";")) {
				c.clear();
				Alphabet::write_code(c, code);
			}
			out += c;
			line_start = c == "\n";
		}
		if (!line_start)
			out += '\n';
		break;
	}
	}
	out += '\n';
}

// A line of a table, added to its data
bool read_table_line(const Table &table, std::string_view line, Bytes &data)
{
	if (table.kind == Table::CREDITS) {
		while (!line.empty()) {
			const std::optional<uint8_t> code = credits_alphabet().read(line);
			if (!code)
				return false;
			data.push_back(*code);
		}
		std::string_view newline = "\n";
		if (data.size() < table.size)
			data.push_back(credits_alphabet().read(newline).value_or(0));
		return true;
	}
	const std::string text(line);
	const char *p = text.c_str();
	while (*(p += std::strspn(p, " \t"))) {
		char *end;
		if (table.kind == Table::BYTES) {
			const unsigned long v = std::strtoul(p, &end, 16);
			if (end == p || v > 0xff)
				return false;
			data.push_back(static_cast<uint8_t>(v));
		} else {
			unsigned colour = 0;
			for (int shift = 0; shift < 15; shift += 5) {
				const unsigned long v = std::strtoul(p, &end, 10);
				if (end == p || v > 31 || (shift < 10 && *end != ','))
					return false;
				colour |= static_cast<unsigned>(v) << shift;
				p = shift < 10 ? end + 1 : end;
			}
			data.push_back(static_cast<uint8_t>(colour));
			data.push_back(static_cast<uint8_t>(colour >> 8));
		}
		p = end;
	}
	return true;
}

// The tables that share a file, from the one at `first`
std::span<const Table> tables_in_file(size_t first)
{
	size_t end = first;
	while (end < TABLES.size() && !std::strcmp(TABLES[end].path, TABLES[first].path))
		end++;
	return TABLES.subspan(first, end - first);
}

// ---- The folder ----

class Folder {
public:
	explicit Folder(const char *path) : path_(path) {}

	bool complete() const
	{
		const std::optional<Bytes> version = read_file(path(VERSION_FILE));
		return version && std::string(version->begin(), version->end()) == VERSION;
	}

	bool extract(View rom) const
	{
		for (const File &file : FILES)
			if (!extract(file, rom))
				return report(file.path, "can't be written");
		for (size_t i = 0; i < TABLES.size();) {
			const std::span<const Table> tables = tables_in_file(i);
			std::string text;
			for (const Table &table : tables)
				write_table(text, table, rom.subspan(table.rom, table.size));
			if (!write_file(path(tables[0].path), text.data(), text.size()))
				return report(tables[0].path, "can't be written");
			i += tables.size();
		}
		return write_file(path(VERSION_FILE), VERSION, sizeof VERSION - 1) || report(VERSION_FILE, "can't be written");
	}

	bool load(std::span<uint8_t> rom, Assets &assets) const
	{
		for (const File &file : FILES) {
			std::string error;
			std::optional<Bytes> data = load(file, error);
			if (data && data->size() != file.size) {
				data.reset();
				error = "isn't the size it should be";
			}
			if (!data)
				return report(file.path, error);
			if (file.packed)
				assets.unpacked[file.rom] = std::move(*data);
			else
				std::ranges::copy(*data, &rom[file.rom]);
		}
		for (size_t i = 0; i < TABLES.size();) {
			const std::span<const Table> tables = tables_in_file(i);
			if (!load(tables, rom))
				return false;
			i += tables.size();
		}
		return true;
	}

private:
	std::string path(const char *file) const { return path_ + "/" + file; }
	bool report(const std::string &file, const std::string &problem) const
	{
		std::fprintf(stderr, "assets: %s/%s %s\n", path_.c_str(), file.c_str(), problem.c_str());
		return false;
	}

	bool extract(const File &file, View rom) const
	{
		Bytes unpacked;
		View data = rom.subspan(file.rom, file.stored);
		if (file.packed) {
			unpacked = unpack(rom, file.rom);
			data = unpacked;
		}
		switch (file.kind) {
		case File::GRAPHICS: return write_png(path(file.path), draw_tiles(file, data));
		case File::TEXT: {
			const std::string text = write_text(data);
			return write_file(path(file.path), text.data(), text.size());
		}
		case File::BINARY: break;
		}
		return write_file(path(file.path), data.data(), data.size());
	}

	std::optional<Bytes> load(const File &file, std::string &error) const
	{
		if (file.kind == File::GRAPHICS) {
			const std::optional<Picture> picture = read_png(path(file.path), error);
			if (!picture)
				return std::nullopt;
			const int width = file.columns * 8, height = static_cast<int>(tile_rows(file) * 8);
			if (picture->width != width || picture->height != height) {
				error = "should be " + std::to_string(width) + "x" + std::to_string(height) + " pixels";
				return std::nullopt;
			}
			return read_tiles(file, *picture);
		}
		std::optional<Bytes> data = read_file(path(file.path));
		if (!data)
			error = "can't be read";
		else if (file.kind == File::TEXT)
			return read_text({reinterpret_cast<const char *>(data->data()), data->size()}, error);
		return data;
	}

	bool load(std::span<const Table> tables, std::span<uint8_t> rom) const
	{
		const char *file = tables[0].path;
		const std::optional<Bytes> contents = read_file(path(file));
		if (!contents)
			return report(file, "can't be read");
		std::string_view text(reinterpret_cast<const char *>(contents->data()), contents->size());
		for (const Table &table : tables) {
			const std::string heading = std::string("[") + table.label + "]";
			std::string_view line;
			while (!text.empty() && !(line = next_line(text)).starts_with('['))
				;
			if (line != heading)
				return report(file, "should have " + heading + " next, after the table before it");
			Bytes data;
			while (!text.empty() && !text.starts_with('[')) {
				line = next_line(text);
				if (line.starts_with(';') || (table.kind == Table::CREDITS && data.size() == table.size))
					continue;
				if (!read_table_line(table, line, data))
					return report(file, "has a line in " + heading + " that can't be read: " + std::string(line));
			}
			if (data.size() != table.size)
				return report(file, "has " + std::to_string(data.size()) + " bytes in " + heading + ", not " + std::to_string(table.size));
			std::ranges::copy(data, &rom[table.rom]);
		}
		return true;
	}

	std::string path_;
};

} // namespace

} // namespace wl3::assets

using namespace wl3::assets;

bool assets_exist(const char *folder) { return Folder(folder).complete(); }

bool assets_extract(const uint8_t *rom, size_t rom_size, const char *folder) { return Folder(folder).extract({rom, rom_size}); }

bool assets_load(GB *gb, const char *folder)
{
	auto assets = std::make_unique<Assets>();
	if (!Folder(folder).load({gb->rom, gb->rom_size}, *assets))
		return false;
	delete gb->assets;
	gb->assets = assets.release();
	return true;
}

#if WL3_INTERPRETER
void assets_compare_with(GB *gb, const uint8_t *rom) { gb->assets->rom = rom; }

void assets_put_back_rom(GB *gb)
{
	if (!gb->assets || !gb->assets->rom)
		return;
	gb->rom = const_cast<uint8_t *>(gb->assets->rom); // (only ever read)
	gb->assets = nullptr;
}

void assets_check_read(const GB *gb, size_t rom_offset)
{
	static int reported;
	if (!gb->assets || !gb->assets->rom || gb->assets->rom[rom_offset] == gb->rom[rom_offset] || reported >= 50)
		return;
	reported++;
	std::fprintf(stderr, "assets: %02zx:%04zx isn't as in the ROM (frame %llu)\n", rom_offset / 0x4000,
		rom_offset < 0x4000 ? rom_offset : 0x4000 + rom_offset % 0x4000, static_cast<unsigned long long>(gb->frame_count));
}
#endif
