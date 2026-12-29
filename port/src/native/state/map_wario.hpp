// Wario on the map.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class MapWario : public Storage {
public:
	using Storage::Storage;

	uint8_t &map_level() const { return field<uint8_t, 2>(w2d068); }
	uint8_t &level_y() const { return field<uint8_t, 2>(w2d069); }
	uint8_t &level_x() const { return field<uint8_t, 2>(w2d06a); }
	uint8_t &y() const { return field<uint8_t, 2>(w2d100); }
	uint8_t &x() const { return field<uint8_t, 2>(w2d101); }
	uint8_t &duration() const { return field<uint8_t, 2>(w2d104); }
	uint8_t &pose() const { return field<uint8_t, 2>(w2d106); }
	Little16 &sprites() const { return field<Little16, 2>(w2d107); }
	Little16 &frameset() const { return field<Little16, 2>(w2d109); }

	SceneObject object() const;
};

} // namespace wl3::state
