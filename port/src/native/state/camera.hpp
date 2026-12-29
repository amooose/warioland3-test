// The camera, following Wario.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Camera : public Storage {
public:
	using Storage::Storage;

	uint8_t &room_x_scroll_limit() const { return field<uint8_t, 0>(wCameraRoomXScrollLimit); }
	uint8_t &config_flags() const { return field<uint8_t, 0>(wCameraConfigFlags); }
	uint8_t &level_edge_update_flags() const { return field<uint8_t, 0>(wLevelEdgeUpdateFlags); }
	uint8_t &scy_shake() const { return field<uint8_t, 0>(wSCYShake); }
	uint8_t &scroll_down_edge() const { return field<uint8_t, 0>(wScrollDownEdge); }
	uint8_t &scroll_up_edge() const { return field<uint8_t, 0>(wScrollUpEdge); }
	uint8_t &scroll_left_edge() const { return field<uint8_t, 0>(wScrollLeftEdge); }
	uint8_t &scroll_right_edge() const { return field<uint8_t, 0>(wScrollRightEdge); }
	uint8_t &y_delta() const { return field<uint8_t, 0>(wCameraYDelta); }
	uint8_t &x_delta() const { return field<uint8_t, 0>(wCameraXDelta); }
	uint8_t &y_wait() const { return field<uint8_t, 0>(wc0d4); }
	uint8_t &x_wait() const { return field<uint8_t, 0>(wc0d5); }
	uint8_t &cam_right_spacing() const { return field<uint8_t, 0>(wCamRightSpacing); }
	uint8_t &cam_left_spacing() const { return field<uint8_t, 0>(wCamLeftSpacing); }
	uint8_t &ground_shake_counter() const { return field<uint8_t, 0>(wGroundShakeCounter); }
	Big16 &scy() const { return field<Big16, 0>(wCameraSCY); }
	Big16 &scx() const { return field<Big16, 0>(wCameraSCX); }
	uint8_t &room_y_scroll_limit() const { return field<uint8_t, 0>(wCameraRoomYScrollLimit); }
};

} // namespace wl3::state
