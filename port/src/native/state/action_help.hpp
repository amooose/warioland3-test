// The action help's demonstrations.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class ActionHelp : public Storage {
public:
	using Storage::Storage;

	uint8_t &blacked_out() const { return field<uint8_t, 3>(wActionHelpBlackedOut); }
	uint8_t &counter() const { return field<uint8_t, 3>(wActionHelpCounter); }
	uint8_t &power_up() const { return field<uint8_t, 3>(wActionHelpPowerUp); }
	uint8_t &state() const { return field<uint8_t, 3>(wActionHelpState); }
	uint8_t &unused_3d50d() const { return field<uint8_t, 3>(w3d50d); }
	uint8_t &frozen() const { return field<uint8_t, 3>(wActionHelpFrozen); }
	uint8_t &obj_anim_was_reset() const { return field<uint8_t, 3>(wObjAnimWasReset); }
	uint8_t &wario_var() const { return field<uint8_t, 3>(wActionHelpWarioVar); }
	Big16 &wario_oam_ptr() const { return field<Big16, 3>(wActionHelpWarioOAMPtr); }
	uint8_t &wario_oam_bank() const { return field<uint8_t, 3>(wActionHelpWarioOAMBank); }
	uint8_t &demo_power_up() const { return hram_field<uint8_t>(hDemoPowerUp); }
};

} // namespace wl3::state
