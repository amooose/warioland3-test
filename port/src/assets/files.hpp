// Whole files.
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace wl3::assets {

std::optional<std::vector<uint8_t>> read_file(const std::string &path);
bool write_file(const std::string &path, const void *data, size_t size); // makes its folder

} // namespace wl3::assets
