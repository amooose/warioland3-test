// The scenes' objects.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class SceneObjects : public Storage {
public:
	using Storage::Storage;

	uint8_t &unused_2d078() const { return field<uint8_t, 2>(w2d078); }
	uint8_t &unused_2d096() const { return field<uint8_t, 2>(w2d096); }
	uint8_t &unused_2d0c0() const { return field<uint8_t, 2>(w2d0c0); }
	uint8_t &compass_obj() const { return field<uint8_t, 2>(wCompassObj); }
	uint8_t &compass_obj_x_coord() const { return field<uint8_t, 2>(wCompassObjXCoord); }
	uint8_t &compass_obj_frame() const { return field<uint8_t, 2>(wCompassObjFrame); }
	uint8_t &compass_obj_state() const { return field<uint8_t, 2>(wCompassObjState); }
	uint8_t &compass_obj_script_var() const { return field<uint8_t, 2>(wCompassObjUnk7); }
	Little16 &cur_scene_obj_ptr() const { return field<Little16, 2>(wCurSceneObjPtr); }
	uint8_t &owui_obj1_y_coord() const { return field<uint8_t, 2>(wOWUIObj1YCoord); }
	uint8_t &owui_obj1_x_coord() const { return field<uint8_t, 2>(wOWUIObj1XCoord); }
	uint8_t &owui_obj1_frame() const { return field<uint8_t, 2>(wOWUIObj1Frame); }
	uint8_t &owui_obj1_attributes() const { return field<uint8_t, 2>(wOWUIObj1Attributes); }
	uint8_t &owui_obj1_duration() const { return field<uint8_t, 2>(wOWUIObj1Duration); }
	uint8_t &owui_obj1_frameset_offset() const { return field<uint8_t, 2>(wOWUIObj1FramesetOffset); }
	uint8_t &owui_obj1_state() const { return field<uint8_t, 2>(wOWUIObj1State); }
	uint8_t &owui_obj1_script_var() const { return field<uint8_t, 2>(wOWUIObj1Unk7); }
	uint8_t &owui_obj2_y_coord() const { return field<uint8_t, 2>(wOWUIObj2YCoord); }
	uint8_t &owui_obj2_x_coord() const { return field<uint8_t, 2>(wOWUIObj2XCoord); }
	uint8_t &owui_obj2_frame() const { return field<uint8_t, 2>(wOWUIObj2Frame); }
	uint8_t &owui_obj2_attributes() const { return field<uint8_t, 2>(wOWUIObj2Attributes); }
	uint8_t &owui_obj2_duration() const { return field<uint8_t, 2>(wOWUIObj2Duration); }
	uint8_t &owui_obj2_frameset_offset() const { return field<uint8_t, 2>(wOWUIObj2FramesetOffset); }
	uint8_t &owui_obj2_state() const { return field<uint8_t, 2>(wOWUIObj2State); }
	uint8_t &cur_scene_obj() const { return field<uint8_t, 2>(wCurSceneObj); }
	uint8_t &cur_scene_obj_x_coord() const { return field<uint8_t, 2>(wCurSceneObjXCoord); }
	uint8_t &cur_scene_obj_frame() const { return field<uint8_t, 2>(wCurSceneObjFrame); }
	uint8_t &cur_scene_obj_attributes() const { return field<uint8_t, 2>(wCurSceneObjAttributes); }
	uint8_t &unused_2d801() const { return field<uint8_t, 2>(w2d801); }
	// The step and the frames the map's scenes keep for each scene object (0 to 15)
	StepTimer object_timer(int n) const
	{
		uint8_t *timer = &field<uint8_t, BANK_w2d122>(static_cast<uint16_t>(w2d122 + (n - 1) * 2));
		return {timer[0], timer[1]};
	}

	SceneObject object(int n) const; // 1 to 15, 0 the current one (wCurSceneObj)
	SceneObject at(uint16_t base) const;
	SceneObject ui(int n) const; // the bars' (wOWUIObj1 on), 1 to 8
	ShadowSprite shadow(int n) const; // the cutscenes' two, over the current object
	SceneObject compass() const;
	SceneObject bar_coin() const; // the bottom bar's 8 coin (over the compass)
};

} // namespace wl3::state
