// Checks that the game has every update function the original gives an object:
// an object with one missing from ObjectUpdates just stops.
//
// They're found in the ROM: the code that stores a function's address in
// wCurObjUpdateFunction, and the data objects are created from. The game's are
// the OBJECT_UPDATEs in its source.
//
// object_updates_test <rom> <sym> <src/native> <object_params.asm> <object_data.asm>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <utility>

using Address = std::pair<int, int>; // bank, address

static std::string read(const std::filesystem::path &path)
{
	std::ifstream file(path, std::ios::binary);
	if (!file) {
		fprintf(stderr, "can't read %s\n", path.string().c_str());
		exit(2);
	}
	return {std::istreambuf_iterator<char>(file), {}};
}

template <typename Found>
static void each_match(const std::string &text, const char *pattern, Found found)
{
	const std::regex regex(pattern);
	for (std::sregex_iterator it(text.begin(), text.end(), regex), end; it != end; ++it)
		found(*it);
}

int main(int argc, char **argv)
{
	if (argc != 6) {
		fprintf(stderr, "usage: object_updates_test <rom> <sym> <src/native> <object_params.asm> <object_data.asm>\n");
		return 2;
	}
	const std::string rom = read(argv[1]);
	std::map<std::string, Address> address_of;
	std::map<Address, std::string> name_of;
	std::istringstream symbols(read(argv[2]));
	for (std::string line; std::getline(symbols, line);) {
		int bank, address;
		char name[256];
		if (sscanf(line.c_str(), "%x:%x %255s", &bank, &address, name) == 3) {
			address_of[name] = {bank, address};
			name_of.emplace(Address{bank, address}, name);
		}
	}

	std::set<Address> game;
	for (const auto &file : std::filesystem::recursive_directory_iterator(argv[3])) {
		if (file.path().extension() != ".cpp")
			continue;
		each_match(read(file.path()), R"(OBJECT_UPDATE\((\w+)\))", [&](const std::smatch &m) {
			std::string name = m[1];
			if (const size_t local = name.find("__"); local != std::string::npos)
				name.replace(local, 2, ".");
			game.insert(address_of[name]);
		});
	}

	int missing = 0, checked = 0;
	const auto check = [&](Address function, const std::string &from) {
		checked++;
		if (game.count(function))
			return;
		missing++;
		printf("missing: %02x:%04x %s, from %s\n", static_cast<unsigned>(function.first),
			static_cast<unsigned>(function.second), name_of[function].c_str(), from.c_str());
	};
	const auto check_name = [&](const std::string &name, const char *from) { check(address_of[name], from); };

	// ld hl, wCurObjUpdateFunction + 1 (or ld l, its low byte), then
	// ld a, HIGH(function) / ld [hld], a / ld a, LOW(function) / ld [hl], a
	const int high = address_of["wCurObjUpdateFunction"].second + 1;
	const int first_bank = address_of["WebberFunc"].first, last_bank = 0x17;
	const auto at = [&](size_t i) { return static_cast<uint8_t>(rom[i]); };
	const auto stores = [&](size_t i) { return at(i) == 0x32 || at(i) == 0x22 || at(i) == 0x77; };
	for (int bank = first_bank; bank <= last_bank; bank++) {
		const size_t start = static_cast<size_t>(bank) * 0x4000;
		for (size_t i = start; i < start + 0x4000 - 9; i++) {
			size_t j;
			if (at(i) == 0x2e && at(i + 1) == (high & 0xff))
				j = i + 2;
			else if (at(i) == 0x21 && at(i + 1) == (high & 0xff) && at(i + 2) == high >> 8)
				j = i + 3;
			else
				continue;
			if (at(j) != 0x3e || !stores(j + 2) || at(j + 3) != 0x3e || !stores(j + 5))
				continue; // computed: the shared functions of home, mostly
			const int function = at(j + 1) << 8 | at(j + 4);
			char from[32];
			snprintf(from, sizeof(from), "%02x:%04x", static_cast<unsigned>(bank), static_cast<unsigned>(i - start + 0x4000));
			check({function < 0x4000 ? 0 : bank, function}, from);
		}
	}
	const int stored = checked;
	each_match(read(argv[4]), R"(\n\tdw ((?!OAM|Frameset)[\w.]+))", [&](const std::smatch &m) { check_name(m[1], "object_params.asm"); });
	each_match(read(argv[5]), R"(:\s+object_data [^\n]*,\s*([\w.]+),[^,\n]*)", [&](const std::smatch &m) { check_name(m[1], "object_data.asm"); });

	printf("%d stored by code and %d in data checked against the game's %d: %d missing\n",
		stored, checked - stored, static_cast<int>(game.size()), missing);
	// (far fewer would mean it no longer finds them)
	return missing || stored < 380 || checked - stored < 200;
}
