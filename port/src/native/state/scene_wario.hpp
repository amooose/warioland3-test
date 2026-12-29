// Wario in the scenes.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class SceneWario : public Storage {
public:
	using Storage::Storage;

	uint8_t &y_coord() const { return field<uint8_t, 2>(wSceneWarioYCoord); }
	uint8_t &x_coord() const { return field<uint8_t, 2>(wSceneWarioXCoord); }
	uint8_t &frame() const { return field<uint8_t, 2>(wSceneWarioFrame); }
	uint8_t &attributes() const { return field<uint8_t, 2>(wSceneWarioAttributes); }
	uint8_t &duration() const { return field<uint8_t, 2>(wSceneWarioDuration); }
	uint8_t &state() const { return field<uint8_t, 2>(wSceneWarioState); }
	uint8_t &script_var() const { return field<uint8_t, 2>(wSceneWarioUnk7); }
	uint8_t &state_group() const { return field<uint8_t, 2>(wSceneWarioStateGroup); }
	Little16 &oam_ptr() const { return field<Little16, 2>(wSceneWarioOAMPtr); }
	uint8_t &oam_bank() const { return field<uint8_t, 2>(wSceneWarioOAMBank); }
	uint8_t &sounds() const { return field<uint8_t, 2>(w2d14c); }
	uint8_t &ignore_scroll() const { return field<uint8_t, 2>(wSceneWarioIgnoreScroll); }
	uint8_t &animation_finished() const { return field<uint8_t, 2>(w2d14e); }
	uint8_t &flicker_step() const { return field<uint8_t, 2>(w2d150); }
	uint8_t &flicker_frames() const { return field<uint8_t, 2>(w2d151); }
	uint8_t &bounce_step() const { return field<uint8_t, 2>(w2d892); }
	uint8_t &panic_step() const { return field<uint8_t, 2>(w2d892); }
	uint8_t &bounce_frames() const { return field<uint8_t, 2>(w2d893); }
	uint8_t &panic_frames() const { return field<uint8_t, 2>(w2d893); }
	uint8_t &bounce_shake() const { return field<uint8_t, 2>(w2d894); }
	uint8_t &panicking() const { return field<uint8_t, 2>(w2d894); }

	SceneObject object() const;
};

} // namespace wl3::state
