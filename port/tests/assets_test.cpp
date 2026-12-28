// The assets extracted from the ROM and loaded again must be the data the
// ROM has.
//
//   assets_test <rom> <folder to extract to>
#include "assets.h"
#include "assets/catalog.hpp"
#include "assets/files.hpp"
#include "assets/store.hpp"

#include <algorithm>
#include <cstdio>
#include <filesystem>

using namespace wl3::assets;

namespace {

int failures;

void check(bool ok, const char *what, const char *file)
{
	if (!ok && ++failures <= 20)
		std::fprintf(stderr, "%s: %s\n", file, what);
}

// what the original's Decompress makes of a file, packed again here
bool is_unpacked(const std::vector<uint8_t> &rom, const File &file, const std::vector<uint8_t> &data)
{
	size_t at = file.rom, done = 0;
	while (const uint8_t command = rom[at++]) {
		const size_t n = command & 0x7f ? command & 0x7f : 256;
		for (size_t i = 0; i < n; i++, done++)
			if (done >= data.size() || data[done] != rom[command & 0x80 ? at + i : at])
				return false;
		at += command & 0x80 ? n : 1;
	}
	return done == data.size() && at == file.rom + size_t{file.stored};
}

} // namespace

int main(int argc, char **argv)
{
	if (argc != 3)
		return 2;
	const std::vector<uint8_t> rom = read_file(argv[1]).value();
	std::filesystem::remove_all(std::filesystem::path(argv[2]) / "version.txt");
	if (assets_exist(argv[2]) || !assets_extract(rom.data(), rom.size(), argv[2]) || !assets_exist(argv[2]))
		return 1;

	static GB gb;
	std::vector<uint8_t> loaded(rom.size());
	gb.rom = loaded.data();
	gb.rom_size = loaded.size();
	if (!assets_load(&gb, argv[2]))
		return 1;

	std::vector<bool> known(rom.size());
	auto same = [&](uint32_t at, size_t size) { return std::equal(&rom[at], &rom[at] + size, &loaded[at]); };
	auto mark = [&](uint32_t at, size_t size, const char *file) {
		check(std::find(known.begin() + at, known.begin() + at + size, true) == known.begin() + at + size, "overlaps another", file);
		std::fill_n(known.begin() + at, size, true);
	};
	for (const File &file : FILES) {
		mark(file.rom, file.stored, file.path);
		if (!file.packed) {
			check(same(file.rom, file.size), "isn't what the ROM has", file.path);
			continue;
		}
		const std::vector<uint8_t> *data = unpacked(&gb, static_cast<uint8_t>(file.rom / 0x4000), static_cast<uint16_t>(0x4000 + file.rom % 0x4000));
		check(data && is_unpacked(rom, file, *data), "isn't what the ROM has packed", file.path);
	}
	for (const Table &table : TABLES) {
		mark(table.rom, table.size, table.label);
		check(same(table.rom, table.size), "isn't what the ROM has", table.label);
	}
	std::printf("%zu files and %zu tables, %td bytes of the ROM: %d wrong\n", FILES.size(), TABLES.size(),
		std::count(known.begin(), known.end(), true), failures);
	return failures != 0;
}
