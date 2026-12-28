#include "picture.hpp"
#include "files.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <cstring>
#include <stdexcept>

namespace wl3::assets {

namespace {

constexpr uint8_t SIGNATURE[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1a, '\n'};
enum ColourType { GREY = 0, RGB = 2, PALETTE = 3, GREY_ALPHA = 4, RGBA = 6 };

void put32(std::vector<uint8_t> &out, uint32_t v)
{
	for (int shift = 24; shift >= 0; shift -= 8)
		out.push_back(static_cast<uint8_t>(v >> shift));
}

uint32_t get32(const uint8_t *p)
{
	return static_cast<uint32_t>(p[0]) << 24 | static_cast<uint32_t>(p[1]) << 16 | static_cast<uint32_t>(p[2]) << 8 | p[3];
}

uint32_t crc32(const uint8_t *data, size_t size)
{
	static const std::array<uint32_t, 256> table = [] {
		std::array<uint32_t, 256> t{};
		for (uint32_t n = 0; n < 256; n++) {
			uint32_t c = n;
			for (int k = 0; k < 8; k++)
				c = c & 1 ? 0xedb88320u ^ c >> 1 : c >> 1;
			t[n] = c;
		}
		return t;
	}();
	uint32_t c = 0xffffffffu;
	while (size--)
		c = table[(c ^ *data++) & 0xff] ^ c >> 8;
	return ~c;
}

void put_chunk(std::vector<uint8_t> &out, const char *type, const std::vector<uint8_t> &data)
{
	put32(out, static_cast<uint32_t>(data.size()));
	const size_t start = out.size();
	out.insert(out.end(), type, type + 4);
	out.insert(out.end(), data.begin(), data.end());
	put32(out, crc32(&out[start], out.size() - start));
}

// What a zlib stream holds (RFC 1950 and 1951). Throws when it's broken.
class Inflater {
public:
	Inflater(const std::vector<uint8_t> &in, size_t limit) : in_(in), limit_(limit) {}

	std::vector<uint8_t> run()
	{
		at_ = 2; // the zlib header
		bool last;
		do {
			last = bits(1);
			switch (bits(2)) {
			case 0: stored(); break;
			case 1: compressed(fixed_lengths(), std::vector<uint8_t>(30, 5)); break;
			case 2: dynamic(); break;
			default: broken();
			}
		} while (!last);
		return std::move(out_);
	}

private:
	// Canonical Huffman codes, by length
	struct Codes {
		explicit Codes(const std::vector<uint8_t> &lengths)
		{
			for (uint8_t n : lengths)
				count[n]++;
			count[0] = 0;
			std::array<int, 17> next{};
			for (int n = 1; n < 16; n++)
				next[n + 1] = next[n] + count[n];
			symbols.resize(lengths.size());
			for (size_t i = 0; i < lengths.size(); i++)
				if (lengths[i])
					symbols[next[lengths[i]]++] = static_cast<uint16_t>(i);
		}
		std::array<int, 16> count{};
		std::vector<uint16_t> symbols;
	};

	[[noreturn]] static void broken() { throw std::runtime_error("damaged"); }

	uint8_t byte()
	{
		if (at_ >= in_.size())
			broken();
		return in_[at_++];
	}
	unsigned bits(int n)
	{
		while (held_ < n) {
			buffer_ |= static_cast<uint32_t>(byte()) << held_;
			held_ += 8;
		}
		const unsigned v = buffer_ & ((1u << n) - 1);
		buffer_ >>= n;
		held_ -= n;
		return v;
	}
	void put(uint8_t v)
	{
		if (out_.size() >= limit_)
			broken();
		out_.push_back(v);
	}
	unsigned symbol(const Codes &codes)
	{
		int code = 0, first = 0, index = 0;
		for (int n = 1; n < 16; n++) {
			code |= static_cast<int>(bits(1));
			const int count = codes.count[n];
			if (code - count < first)
				return codes.symbols[index + code - first];
			index += count;
			first = (first + count) << 1;
			code <<= 1;
		}
		broken();
	}

	void stored()
	{
		buffer_ = 0;
		held_ = 0;
		const unsigned low = byte(), n = low | static_cast<unsigned>(byte()) << 8;
		at_ += 2; // (its complement)
		for (unsigned i = 0; i < n; i++)
			put(byte());
	}
	static std::vector<uint8_t> fixed_lengths()
	{
		std::vector<uint8_t> lengths(288, 8);
		std::fill(lengths.begin() + 144, lengths.begin() + 256, 9);
		std::fill(lengths.begin() + 256, lengths.begin() + 280, 7);
		return lengths;
	}
	void dynamic()
	{
		static constexpr uint8_t ORDER[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
		const unsigned literals = bits(5) + 257, distances = bits(5) + 1, used = bits(4) + 4;
		std::vector<uint8_t> of_lengths(19, 0);
		for (unsigned i = 0; i < used; i++)
			of_lengths[ORDER[i]] = static_cast<uint8_t>(bits(3));
		const Codes codes(of_lengths);
		std::vector<uint8_t> lengths;
		while (lengths.size() < literals + distances) {
			const unsigned s = symbol(codes);
			if (s < 16) {
				lengths.push_back(static_cast<uint8_t>(s));
			} else if (s == 16) {
				if (lengths.empty())
					broken();
				const uint8_t again = lengths.back();
				lengths.insert(lengths.end(), 3 + bits(2), again);
			} else {
				lengths.insert(lengths.end(), s == 17 ? 3 + bits(3) : 11 + bits(7), 0);
			}
		}
		lengths.resize(literals + distances);
		compressed({lengths.begin(), lengths.begin() + literals}, {lengths.begin() + literals, lengths.end()});
	}
	void compressed(const std::vector<uint8_t> &literal_lengths, const std::vector<uint8_t> &distance_lengths)
	{
		static constexpr uint16_t LENGTH[29] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99,
			115, 131, 163, 195, 227, 258};
		static constexpr uint8_t LENGTH_BITS[29] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
		static constexpr uint16_t DISTANCE[30] = {1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025,
			1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
		const Codes literals(literal_lengths), distances(distance_lengths);
		for (;;) {
			unsigned s = symbol(literals);
			if (s == 256)
				return;
			if (s < 256) {
				put(static_cast<uint8_t>(s));
				continue;
			}
			s -= 257;
			if (s >= 29)
				broken();
			const unsigned length = LENGTH[s] + bits(LENGTH_BITS[s]);
			const unsigned d = symbol(distances);
			if (d >= 30)
				broken();
			const size_t back = DISTANCE[d] + bits(d < 4 ? 0 : static_cast<int>(d / 2 - 1));
			if (back > out_.size())
				broken();
			for (unsigned i = 0; i < length; i++)
				put(out_[out_.size() - back]);
		}
	}

	const std::vector<uint8_t> &in_;
	size_t limit_, at_ = 0;
	uint32_t buffer_ = 0;
	int held_ = 0;
	std::vector<uint8_t> out_;
};

// Undoes the lines' filters
void unfilter(std::vector<uint8_t> &lines, size_t line_size, int height, size_t pixel_size)
{
	std::vector<uint8_t> above(line_size, 0);
	for (int y = 0; y < height; y++) {
		uint8_t *line = &lines[static_cast<size_t>(y) * (line_size + 1)];
		const uint8_t filter = *line++;
		for (size_t i = 0; i < line_size; i++) {
			const int left = i >= pixel_size ? line[i - pixel_size] : 0, up = above[i];
			const int corner = i >= pixel_size ? above[i - pixel_size] : 0;
			int guess = 0;
			if (filter == 1) {
				guess = left;
			} else if (filter == 2) {
				guess = up;
			} else if (filter == 3) {
				guess = (left + up) / 2;
			} else if (filter == 4) {
				const int p = left + up - corner, a = std::abs(p - left), b = std::abs(p - up), c = std::abs(p - corner);
				guess = a <= b && a <= c ? left : b <= c ? up : corner;
			}
			line[i] = static_cast<uint8_t>(line[i] + guess);
		}
		std::memcpy(above.data(), line, line_size);
	}
}

uint8_t shade_of(int brightness) { return static_cast<uint8_t>(3 - (brightness * 3 + 127) / 255); }

Picture decode(const std::vector<uint8_t> &png)
{
	if (png.size() < 33 || std::memcmp(png.data(), SIGNATURE, sizeof SIGNATURE))
		throw std::runtime_error("not a PNG");
	Picture picture;
	int depth = 0, type = 0;
	std::vector<uint8_t> packed, palette;
	for (size_t at = 8; at + 12 <= png.size();) {
		const size_t size = get32(&png[at]);
		if (size > png.size() - at - 12)
			throw std::runtime_error("cut short");
		const uint8_t *data = &png[at + 8];
		const std::string name(&png[at + 4], &png[at + 8]);
		if (name == "IHDR" && size >= 13) {
			const uint32_t width = get32(data), height = get32(data + 4);
			if (!width || !height || width > 4096 || height > 4096)
				throw std::runtime_error("an odd size");
			picture.width = static_cast<int>(width);
			picture.height = static_cast<int>(height);
			depth = data[8];
			type = data[9];
			if (data[12])
				throw std::runtime_error("interlaced");
		} else if (name == "PLTE") {
			palette.assign(data, data + size);
		} else if (name == "IDAT") {
			packed.insert(packed.end(), data, data + size);
		}
		at += size + 12;
	}
	const int channels = type == RGB ? 3 : type == RGBA ? 4 : type == GREY_ALPHA ? 2 : 1;
	if (!picture.width || (depth != 1 && depth != 2 && depth != 4 && depth != 8 && depth != 16))
		throw std::runtime_error("damaged");
	const size_t line_size = (static_cast<size_t>(picture.width) * channels * depth + 7) / 8;
	const size_t all = (line_size + 1) * static_cast<size_t>(picture.height);
	std::vector<uint8_t> lines = Inflater(packed, all).run();
	if (lines.size() != all)
		throw std::runtime_error("cut short");
	unfilter(lines, line_size, picture.height, depth < 8 ? 1 : static_cast<size_t>(channels * depth / 8));

	picture.shades.reserve(static_cast<size_t>(picture.width) * picture.height);
	for (int y = 0; y < picture.height; y++) {
		const uint8_t *line = &lines[static_cast<size_t>(y) * (line_size + 1) + 1];
		// a sample as 0-255 (an index as it is)
		auto sample = [&](int i) {
			if (depth >= 8)
				return static_cast<int>(line[i * (depth / 8)]);
			const int most = (1 << depth) - 1, v = line[i * depth / 8] >> (8 - depth - i * depth % 8) & most;
			return type == PALETTE ? v : v * 255 / most;
		};
		for (int x = 0; x < picture.width; x++) {
			int brightness;
			if (type == PALETTE) {
				const size_t colour = static_cast<size_t>(sample(x)) * 3;
				if (colour + 3 > palette.size())
					throw std::runtime_error("damaged");
				brightness = (palette[colour] * 299 + palette[colour + 1] * 587 + palette[colour + 2] * 114) / 1000;
			} else if (channels >= 3) {
				const int p = x * channels;
				brightness = (sample(p) * 299 + sample(p + 1) * 587 + sample(p + 2) * 114) / 1000;
			} else {
				brightness = sample(x * channels);
			}
			picture.shades.push_back(shade_of(brightness));
		}
	}
	return picture;
}

} // namespace

bool write_png(const std::string &path, const Picture &picture)
{
	const size_t line_size = (static_cast<size_t>(picture.width) + 3) / 4;
	std::vector<uint8_t> lines;
	for (int y = 0; y < picture.height; y++) {
		lines.push_back(0); // no filter
		const size_t start = lines.size();
		lines.resize(start + line_size);
		for (int x = 0; x < picture.width; x++)
			lines[start + x / 4] |= static_cast<uint8_t>((3 - picture.shades[static_cast<size_t>(y) * picture.width + x]) << (6 - x % 4 * 2));
	}

	std::vector<uint8_t> header, stream = {0x78, 0x01};
	put32(header, static_cast<uint32_t>(picture.width));
	put32(header, static_cast<uint32_t>(picture.height));
	header.insert(header.end(), {2, GREY, 0, 0, 0});
	// stored blocks: the pictures are small
	for (size_t at = 0; at < lines.size();) {
		const size_t n = std::min<size_t>(lines.size() - at, 0xffff);
		const auto low = static_cast<uint8_t>(n), high = static_cast<uint8_t>(n >> 8);
		stream.insert(stream.end(), {static_cast<uint8_t>(at + n == lines.size()), low, high, static_cast<uint8_t>(~low), static_cast<uint8_t>(~high)});
		stream.insert(stream.end(), lines.begin() + static_cast<std::ptrdiff_t>(at), lines.begin() + static_cast<std::ptrdiff_t>(at + n));
		at += n;
	}
	uint32_t a = 1, b = 0;
	for (uint8_t v : lines) {
		a = (a + v) % 65521;
		b = (b + a) % 65521;
	}
	put32(stream, b << 16 | a);

	std::vector<uint8_t> out(SIGNATURE, SIGNATURE + sizeof SIGNATURE);
	put_chunk(out, "IHDR", header);
	put_chunk(out, "IDAT", stream);
	put_chunk(out, "IEND", {});
	return write_file(path, out.data(), out.size());
}

std::optional<Picture> read_png(const std::string &path, std::string &error)
{
	const std::optional<std::vector<uint8_t>> png = read_file(path);
	if (!png) {
		error = "can't be read";
		return std::nullopt;
	}
	try {
		return decode(*png);
	} catch (const std::runtime_error &e) {
		error = std::string("isn't a picture the game can use (") + e.what() + ")";
		return std::nullopt;
	}
}

} // namespace wl3::assets
