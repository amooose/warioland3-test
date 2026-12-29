// The sprites being put together.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Sprites : public Storage {
public:
	using Storage::Storage;

	uint8_t &virtual_oam_byte_size() const { return field<uint8_t, 0>(wVirtualOAMByteSize); }
	uint8_t &cur_sprite_y_coord() const { return field<uint8_t, 0>(wCurSpriteYCoord); }
	uint8_t &cur_sprite_x_coord() const { return field<uint8_t, 0>(wCurSpriteXCoord); }
	uint8_t &cur_sprite_frame() const { return field<uint8_t, 0>(wCurSpriteFrame); }
	uint8_t &cur_sprite_attributes() const { return field<uint8_t, 0>(wCurSpriteAttributes); }
	uint8_t &virtual_oam() const { return field<uint8_t, 0>(wVirtualOAM); }
	uint8_t &virtual_oam_sprite00_y_coord() const { return field<uint8_t, 0>(wVirtualOAMSprite00YCoord); }
	uint8_t &virtual_oam_sprite00_frame() const { return field<uint8_t, 0>(wVirtualOAMSprite00Frame); }
	uint8_t &virtual_oam_sprite01_frame() const { return field<uint8_t, 0>(wVirtualOAMSprite01Frame); }
	uint8_t &virtual_oam_sprite02_frame() const { return field<uint8_t, 0>(wVirtualOAMSprite02Frame); }
};

} // namespace wl3::state
