#include "files.hpp"

#include <cstdio>
#include <filesystem>
#include <memory>

namespace wl3::assets {

namespace {

struct Close {
	void operator()(std::FILE *f) const { std::fclose(f); }
};
using Handle = std::unique_ptr<std::FILE, Close>;

} // namespace

std::optional<std::vector<uint8_t>> read_file(const std::string &path)
{
	const Handle f(std::fopen(path.c_str(), "rb"));
	if (!f)
		return std::nullopt;
	std::vector<uint8_t> data;
	uint8_t part[16384];
	while (const size_t n = std::fread(part, 1, sizeof part, f.get()))
		data.insert(data.end(), part, part + n);
	if (std::ferror(f.get()))
		return std::nullopt;
	return data;
}

bool write_file(const std::string &path, const void *data, size_t size)
{
	std::error_code error;
	std::filesystem::create_directories(std::filesystem::path(path).parent_path(), error);
	Handle f(std::fopen(path.c_str(), "wb"));
	return f && std::fwrite(data, 1, size, f.get()) == size && std::fclose(f.release()) == 0;
}

} // namespace wl3::assets
