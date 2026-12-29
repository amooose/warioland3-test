// The buttons.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Input : public Storage {
public:
	using Storage::Storage;

	uint8_t &down() const { return field<uint8_t, 0>(wJoypadDown); }
	uint8_t &pressed() const { return field<uint8_t, 0>(wJoypadPressed); }
	uint8_t &d_pad_repeat_counter() const { return field<uint8_t, 3>(wDPadRepeatCounter); }
};

} // namespace wl3::state
