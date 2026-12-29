// The final battle.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class HiddenFigure : public Storage {
public:
	using Storage::Storage;

	uint8_t &scy_shake() const { return field<uint8_t, 0>(wHiddenFigureSCYShake); }
	uint8_t &scy() const { return field<uint8_t, 0>(wc08a); }
	uint8_t &shown_scx() const { return field<uint8_t, 0>(wc08b); }
	uint8_t &scx() const { return field<uint8_t, 0>(wc08c); }
	uint8_t &wy() const { return field<uint8_t, 0>(wc08d); }
	uint8_t &hands_attack() const { return field<uint8_t, 1>(w1d14b); }
	uint8_t &left_hand_hit() const { return field<uint8_t, 1>(w1d14c); }
	uint8_t &right_hand_hit() const { return field<uint8_t, 1>(w1d14d); }
	uint8_t &grab() const { return field<uint8_t, 1>(w1d14e); }
	uint8_t &left_hand_grab() const { return field<uint8_t, 1>(w1d14f); }
	uint8_t &right_hand_grab() const { return field<uint8_t, 1>(w1d150); }
	uint8_t &hands_back_off() const { return field<uint8_t, 1>(w1d151); }
	uint8_t &lives() const { return field<uint8_t, 1>(w1d15a); }
	uint8_t &right_hand_stuck() const { return field<uint8_t, 1>(w1d15b); }
	uint8_t &left_hand_stuck() const { return field<uint8_t, 1>(w1d15c); }
	uint8_t &carries_wario() const { return field<uint8_t, 1>(w1d15d); }
	uint8_t &swept() const { return field<uint8_t, 1>(w1d15e); }
	uint8_t &hands_fall() const { return field<uint8_t, 1>(w1d15f); }
	uint8_t &sweeps() const { return field<uint8_t, 1>(w1d160); }
	uint8_t &attacks() const { return field<uint8_t, 1>(w1d161); }
	uint8_t &slams_left() const { return field<uint8_t, 1>(w1d162); }
	// where the Hidden Figure's hands go back to
	Little16 &hand_home_y(bool right) const { return field<Little16, 1>(right ? w1d156 : w1d152); }
	Little16 &hand_home_x(bool right) const { return field<Little16, 1>(static_cast<uint16_t>((right ? w1d156 : w1d152) + 2)); }
};

} // namespace wl3::state
