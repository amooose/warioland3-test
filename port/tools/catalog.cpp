// Lists the ROM's data for the asset files (src/assets/catalog.hpp), from
// the disassembly: what its sources INCBIN, and every label followed by data
// rather than code.
//
//   catalog <disassembly> <warioland3.sym> <warioland3.map> <warioland3.gbc> <out.cpp>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;
using std::string;

namespace {

[[noreturn]] void stop(const string &why)
{
	std::fprintf(stderr, "catalog: %s\n", why.c_str());
	std::exit(1);
}

std::vector<uint8_t> read_file(const fs::path &path)
{
	std::ifstream in(path, std::ios::binary);
	if (!in)
		stop("can't read " + path.string());
	return {std::istreambuf_iterator<char>(in), {}};
}

struct Lines : std::ifstream {
	explicit Lines(const fs::path &path) : std::ifstream(path)
	{
		if (!*this)
			stop("can't read " + path.string());
	}
	bool next(string &line)
	{
		if (!std::getline(*this, line))
			return false;
		while (!line.empty() && line.back() == '\r')
			line.pop_back();
		return true;
	}
};

bool starts(const string &s, const char *with) { return s.rfind(with, 0) == 0; }
bool ends(const string &s, const string &with)
{
	return s.size() >= with.size() && s.compare(s.size() - with.size(), with.size(), with) == 0;
}
string without(const string &s, const string &suffix) { return s.substr(0, s.size() - suffix.size()); }

// ---- What the sources say is at each label ----

struct Content {
	enum Kind { CODE, BYTES, COLOURS, CREDITS, INCLUDED } kind = CODE;
	string source; // the .asm
};

struct Included {
	string path; // of the INCBIN
	string label; // and where it is: after `offset` bytes of others there
	uint32_t offset;
};

class Sources {
public:
	explicit Sources(const fs::path &root) : root_(root) {}

	void read(const string &path);

	std::map<string, Content> labels;
	std::vector<Included> included;

private:
	void statement(const string &text, const string &path);
	static bool is_data(const string &word);

	fs::path root_;
	string global_; // the last global label
	std::vector<string> pending_; // labels with nothing after them yet
	string at_; // the last label with an INCBIN, and what follows it so far
	uint32_t offset_ = 0;
};

// (the assembler's own, and the macros of src/macros that make data)
bool Sources::is_data(const string &word)
{
	static const std::set<string> WORDS = {"db", "dw", "ds", "dn", "dab", "dba", "dwb", "bigdw", "dwcoord", "rgb", "frame_oam",
		"object_data", "room_header", "room", "level", "scene_wario_gfx", "music", "level_music", "sfx", "filler_sounds",
		"semitone_offset", "note", "note_sustain", "wave", "tempo", "volume", "pitch_offset", "pitch_offset_mult"};
	return WORDS.count(word) || starts(word, "vibrato_") || starts(word, "audio_") || starts(word, "ow_");
}

void Sources::statement(const string &text, const string &path)
{
	std::istringstream words(text);
	string word;
	words >> word;
	if (word == "INCBIN") {
		const size_t a = text.find('"'), b = text.find('"', a + 1);
		const string file = text.substr(a + 1, b - a - 1);
		if (!pending_.empty()) {
			at_ = pending_.back();
			offset_ = 0;
		}
		included.push_back({file, at_, offset_});
		offset_ += static_cast<uint32_t>(fs::file_size(root_ / file));
		for (const string &label : pending_)
			labels[label] = {Content::INCLUDED, path};
		pending_.clear();
		return;
	}
	// what says nothing by itself
	static const std::set<string> SKIPPED = {"table_width", "assert_table_length", "REPT", "FOR", "IF", "vc_patch", "SETCHARMAP"};
	if (SKIPPED.count(word) || pending_.empty())
		return;
	Content::Kind kind = Content::CODE;
	if (word == "rgb")
		kind = Content::COLOURS;
	else if (is_data(word))
		kind = pending_.back() == "CreditsText" ? Content::CREDITS : Content::BYTES;
	for (const string &label : pending_)
		labels[label] = {kind, path};
	pending_.clear();
}

void Sources::read(const string &path)
{
	Lines in(root_ / path);
	string line;
	while (in.next(line)) {
		bool quoted = false;
		for (size_t i = 0; i < line.size(); i++) {
			if (line[i] == '"')
				quoted = !quoted;
			else if (line[i] == ';' && !quoted) {
				line.resize(i);
				break;
			}
		}
		size_t p = 0;
		// labels start the line; macros' names have a space after them
		while (p < line.size() && (std::isalpha(static_cast<uint8_t>(line[p])) || line[p] == '_' || line[p] == '.')) {
			size_t end = p + 1;
			while (end < line.size() && (std::isalnum(static_cast<uint8_t>(line[end])) || std::strchr("_@#.", line[end])))
				end++;
			const bool local = line[p] == '.';
			if (!local && (end == line.size() || line[end] != ':'))
				break;
			const string name = line.substr(p, end - p);
			if (!local)
				global_ = name;
			pending_.push_back(local ? global_ + name : name);
			p = end;
			while (p < line.size() && line[p] == ':')
				p++;
			while (p < line.size() && std::isspace(static_cast<uint8_t>(line[p])))
				p++;
			break;
		}
		p = line.find_first_not_of(" \t", p);
		if (p == string::npos)
			continue;
		const string text = line.substr(p);
		if (starts(text, "INCLUDE")) {
			const size_t a = text.find('"'), b = text.find('"', a + 1);
			read(text.substr(a + 1, b - a - 1));
		} else if (starts(text, "SECTION")) {
			pending_.clear();
		} else {
			statement(text, path);
		}
	}
}

// ---- What the ROM has there ----

struct Label {
	string name;
	uint32_t rom;
};

uint32_t rom_offset(unsigned bank, unsigned address) { return address < 0x4000 ? address : bank * 0x4000 + (address - 0x4000); }

std::vector<Label> read_symbols(const fs::path &path)
{
	Lines in(path);
	std::vector<Label> labels;
	string line;
	while (in.next(line)) {
		unsigned bank, address;
		char name[400];
		if (line.empty() || line[0] == ';' || std::sscanf(line.c_str(), "%x:%x %399s", &bank, &address, name) != 3)
			continue;
		if (address < 0x8000)
			labels.push_back({name, rom_offset(bank, address)});
	}
	std::stable_sort(labels.begin(), labels.end(), [](const Label &a, const Label &b) { return a.rom < b.rom; });
	return labels;
}

// Where each of the ROM's sections ends
std::set<uint32_t> read_section_ends(const fs::path &path)
{
	Lines in(path);
	std::set<uint32_t> ends;
	string line;
	bool rom = false;
	unsigned bank = 0, start, end;
	while (in.next(line)) {
		if (std::sscanf(line.c_str(), "ROM%*[0X] bank #%u:", &bank) == 1)
			rom = true;
		else if (!line.empty() && !std::isspace(static_cast<uint8_t>(line[0])))
			rom = false;
		else if (rom && std::sscanf(line.c_str(), " SECTION: $%x-$%x", &start, &end) == 2)
			ends.insert(rom_offset(bank, end) + 1);
	}
	return ends;
}

// How much Decompress makes of what's there, and reads
std::pair<uint32_t, uint32_t> unpacked_size(const std::vector<uint8_t> &rom, uint32_t at)
{
	uint32_t size = 0;
	const uint32_t start = at;
	while (const uint8_t command = rom.at(at++)) {
		uint32_t n = command & 0x7f;
		if (command & 0x80) {
			n = n ? n : 256;
			at += n;
		} else {
			at++;
		}
		size += n;
	}
	return {size, at - start};
}

unsigned picture_columns(const fs::path &png)
{
	if (!fs::exists(png))
		return 16;
	const std::vector<uint8_t> data = read_file(png);
	return static_cast<unsigned>(data.at(16) << 24 | data.at(17) << 16 | data.at(18) << 8 | data.at(19)) / 8;
}

// The Makefile's rules for graphics it interleaves: "src/gfx/enemies/%.2bpp:
// tools/gfx += --interleave ..."
class InterleavedGraphics {
public:
	explicit InterleavedGraphics(const fs::path &makefile)
	{
		Lines in(makefile);
		string line;
		while (in.next(line))
			if (starts(line, "src/") && line.find("--interleave") != string::npos)
				patterns_.push_back(line.substr(4, line.find(':') - 4));
		if (patterns_.empty())
			stop("no interleaved graphics in " + makefile.string());
	}
	bool contains(const string &path) const
	{
		return std::any_of(patterns_.begin(), patterns_.end(), [&](const string &pattern) {
			const size_t any = pattern.find('%');
			if (any == string::npos)
				return path == pattern;
			return path.size() >= pattern.size() && starts(path, pattern.substr(0, any).c_str()) && ends(path, pattern.substr(any + 1));
		});
	}

private:
	std::vector<string> patterns_;
};

string quoted(const string &text)
{
	string out = "\"";
	for (char c : text) {
		if (c == '"' || c == '\\')
			out += '\\';
		out += c;
	}
	return out + '"';
}

// ---- The characters (src/charmaps.asm) ----

void write_characters(std::ostream &out, const fs::path &source, const string &charmap, const char *name)
{
	Lines in(source);
	string line, current;
	out << "const Character " << name << "_LIST[] = {\n";
	while (in.next(line)) {
		std::istringstream words(line);
		string word, rest;
		words >> word;
		if (word == "NEWCHARMAP") {
			words >> current;
		} else if (word == "CHARMAP" && current == charmap) {
			const size_t a = line.find('"'), b = line.find('"', a + 1), c = line.find('$', b);
			out << "\t{" << line.substr(a, b - a + 1) << ", 0x" << line.substr(c + 1, 2) << "},\n";
		}
	}
	out << "};\nconst std::span<const Character> " << name << " = " << name << "_LIST;\n\n";
}

} // namespace

int main(int argc, char **argv)
{
	if (argc != 6)
		stop("usage: catalog <disassembly> <sym> <map> <rom> <out.cpp>");
	const fs::path root = fs::path(argv[1]) / "src";
	const std::vector<Label> symbols = read_symbols(argv[2]);
	const std::set<uint32_t> section_ends = read_section_ends(argv[3]);
	const std::vector<uint8_t> rom = read_file(argv[4]);

	const InterleavedGraphics interleaved_graphics(fs::path(argv[1]) / "Makefile");

	Sources sources(root);
	std::vector<string> tops;
	for (const auto &entry : fs::directory_iterator(root))
		if (entry.path().extension() == ".asm")
			tops.push_back(entry.path().filename().string());
	std::sort(tops.begin(), tops.end());
	for (const string &top : tops)
		if (top != "ram.asm" && top != "includes.asm" && top != "charmaps.asm" && top != "rgbdscheck.asm")
			sources.read(top);

	std::map<string, uint32_t> places;
	for (const Label &label : symbols)
		places.emplace(label.name, label.rom);

	std::ofstream out(argv[5], std::ios::binary);
	out << "// Generated from the disassembly by port/tools/catalog.cpp. Do not edit.\n"
		"#include \"assets/catalog.hpp\"\n\nnamespace wl3::assets {\n\n";

	out << "const File FILE_LIST[] = {\n";
	for (const Included &include : sources.included) {
		const auto place = places.find(include.label);
		if (place == places.end())
			stop("no label for " + include.path);
		const uint32_t at = place->second + include.offset;
		string path = include.path;
		const bool packed = ends(path, ".rle");
		const uint32_t stored = static_cast<uint32_t>(fs::file_size(root / path));
		if (packed)
			path = without(path, ".rle");
		uint32_t size = stored;
		if (packed) {
			const auto [unpacked, read] = unpacked_size(rom, at);
			if (read != stored)
				stop(path + " isn't what the ROM has");
			size = unpacked;
		}
		const char *kind = "BINARY";
		bool interleaved = false;
		unsigned columns = 0;
		if (ends(path, ".2bpp")) {
			interleaved = interleaved_graphics.contains(path);
			path = without(path, ".2bpp");
			kind = "GRAPHICS";
			columns = picture_columns(root / (path + ".png"));
			path += ".png";
		} else if (starts(path, "text/")) {
			path = without(path, ".tilemap") + ".txt";
			kind = "TEXT";
		}
		out << "\t{" << quoted(path) << ", File::" << kind << ", " << packed << ", " << interleaved << ", " << columns << ", 0x"
			<< std::hex << at << std::dec << ", " << stored << ", " << size << "},\n";
	}
	out << "};\nconst std::span<const File> FILES = FILE_LIST;\n\n";

	// The tables: from each label with data to the next label, a local one's
	// going on with its global's
	struct Range {
		string path, label, kind;
		uint32_t rom, end;
	};
	std::vector<Range> tables;
	Content content;
	string copying; // the routine with code of that kind, up to its .end
	for (size_t i = 0; i < symbols.size(); i++) {
		const Label &label = symbols[i];
		const auto known = sources.labels.find(label.name);
		if (known != sources.labels.end())
			content = known->second;
		uint32_t end = i + 1 < symbols.size() ? symbols[i + 1].rom : static_cast<uint32_t>(rom.size());
		if (const auto section = section_ends.upper_bound(label.rom); section != section_ends.end())
			end = std::min(end, *section);
		const string &name = label.name;
		const string global = name.substr(0, name.find('.'));
		// code, but the game copies it to RAM, and knows it by its bytes
		if (name == "PushOAM" || name == "InitHRAMCallFunc.Func" || ends(name, ".func") ||
			(starts(global, "VBlank_") && ends(name, ".Func")))
			copying = global;
		else if (global != copying || ends(name, ".end") || ends(name, ".func_end"))
			copying.clear();
		const bool copied = !copying.empty();
		if (!copied && (content.kind == Content::CODE || content.kind == Content::INCLUDED))
			continue;
		if (end <= label.rom)
			continue;
		const char *kind = copied ? "BYTES" : content.kind == Content::COLOURS ? "COLOURS" :
			content.kind == Content::CREDITS ? "CREDITS" : "BYTES";
		const string path = without(content.source, ".asm") + ".txt";
		if (!tables.empty()) {
			Range &last = tables.back();
			if (last.end == label.rom && last.path == path && last.kind == kind && name != global &&
				last.label.substr(0, last.label.find('.')) == global && end - last.rom < 0x10000) {
				last.end = end;
				continue;
			}
		}
		tables.push_back({path, name, kind, label.rom, end});
	}
	// (the game copies PushOAM with the code after it, to a byte too many)
	const auto push_oam = std::find_if(tables.begin(), tables.end(), [](const Range &t) { return t.label == "PushOAM"; });
	if (push_oam == tables.end())
		stop("no PushOAM");
	push_oam->end = places.at("WriteAToHL_BCTimes") + 1;
	// An object without a frameset goes through the ROM's first bytes, up to
	// the $ff that ends one
	uint32_t end = 0;
	while (rom.at(end) != 0xff)
		end += 2; // (a frame and its duration)
	tables.push_back({"home/header.txt", "NullFrameset", "BYTES", 0, end + 1});
	std::stable_sort(tables.begin(), tables.end(), [](const Range &a, const Range &b) { return a.path < b.path; });
	out << "const Table TABLE_LIST[] = {\n";
	for (const Range &table : tables)
		out << "\t{" << quoted(table.path) << ", " << quoted(table.label) << ", Table::"
			<< (table.kind == "COLOURS" && (table.end - table.rom) % 2 ? "BYTES" : table.kind) << ", 0x" << std::hex << table.rom
			<< std::dec << ", " << table.end - table.rom << "},\n";
	out << "};\nconst std::span<const Table> TABLES = TABLE_LIST;\n\n";

	write_characters(out, root / "charmaps.asm", "temple", "TEXT_CHARACTERS");
	write_characters(out, root / "charmaps.asm", "credits", "CREDITS_CHARACTERS");
	out << "} // namespace wl3::assets\n";
	out.close();
	if (!out)
		stop("can't write the catalogue");
}
