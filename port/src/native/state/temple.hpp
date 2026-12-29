// The temple's scenes, the prologue and the epilogue.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Temple : public Storage {
public:
	using Storage::Storage;

	// One of the fields, for a table to name; and a timer of two of them
	using Field = uint8_t &(Temple::*)() const;
	struct Timer {
		Field step, frames;
	};
	uint8_t &operator[](Field field) const { return (this->*field)(); }
	StepTimer operator[](const Timer &timer) const { return {(*this)[timer.step], (*this)[timer.frames]}; }

	uint8_t &visit_step() const { return field<uint8_t, 2>(w2d0e4); }
	uint8_t &visit_frames() const { return field<uint8_t, 2>(w2d0e5); }
	uint8_t &prologue_note1() const { return field<uint8_t, 2>(w2d150); }
	uint8_t &prologue_note2() const { return field<uint8_t, 2>(w2d151); }
	uint8_t &prologue_note3() const { return field<uint8_t, 2>(wd152); }
	uint8_t &prologue_note4() const { return field<uint8_t, 2>(wd153); }
	uint8_t &prologue_note5() const { return field<uint8_t, 2>(wd154); }
	uint8_t &prologue_note6() const { return field<uint8_t, 2>(wd155); }
	uint8_t &prologue_fade() const { return field<uint8_t, 2>(w2d880); }
	uint8_t &pal_fade2_colour2_green_unk1() const { return field<uint8_t, 2>(wPalFade2Colour2GreenUnk1); }
	uint8_t &shake_step() const { return field<uint8_t, 2>(w2d896); }
	uint8_t &shake_frames() const { return field<uint8_t, 2>(w2d897); }
	uint8_t &music_boxes_step() const { return field<uint8_t, 2>(w2d8a0); }
	uint8_t &note_staff_step() const { return field<uint8_t, 2>(w2d8a0); }
	uint8_t &plane_parts_step() const { return field<uint8_t, 2>(w2d8a0); }
	uint8_t &music_boxes_frames() const { return field<uint8_t, 2>(w2d8a1); }
	uint8_t &note_staff_frames() const { return field<uint8_t, 2>(w2d8a1); }
	uint8_t &plane_parts_frames() const { return field<uint8_t, 2>(w2d8a1); }
	uint8_t &plane_part1_action() const { return field<uint8_t, 2>(wPlanePart1Action); }
	uint8_t &plane_parts() const { return field<uint8_t, 2>(wPlaneParts); }
	uint8_t &music_box1() const { return field<uint8_t, 2>(wTempleMusicBox1); }
	uint8_t &music_box1_action() const { return field<uint8_t, 2>(wTempleMusicBox1Action); }
	uint8_t &plane_part1_counter() const { return field<uint8_t, 2>(wPlanePart1Counter); }
	uint8_t &music_box1_counter() const { return field<uint8_t, 2>(wTempleMusicBox1Counter); }
	uint8_t &plane_part2_action() const { return field<uint8_t, 2>(wPlanePart2Action); }
	uint8_t &music_box2_action() const { return field<uint8_t, 2>(wTempleMusicBox2Action); }
	uint8_t &plane_part2_counter() const { return field<uint8_t, 2>(wPlanePart2Counter); }
	uint8_t &music_box2_counter() const { return field<uint8_t, 2>(wTempleMusicBox2Counter); }
	uint8_t &plane_part3_action() const { return field<uint8_t, 2>(wPlanePart3Action); }
	uint8_t &music_box3() const { return field<uint8_t, 2>(wTempleMusicBox3); }
	uint8_t &music_box3_action() const { return field<uint8_t, 2>(wTempleMusicBox3Action); }
	uint8_t &plane_part3_counter() const { return field<uint8_t, 2>(wPlanePart3Counter); }
	uint8_t &music_box3_counter() const { return field<uint8_t, 2>(wTempleMusicBox3Counter); }
	uint8_t &plane_part4_action() const { return field<uint8_t, 2>(wPlanePart4Action); }
	uint8_t &music_box4() const { return field<uint8_t, 2>(wTempleMusicBox4); }
	uint8_t &music_box4_action() const { return field<uint8_t, 2>(wTempleMusicBox4Action); }
	uint8_t &plane_part4_counter() const { return field<uint8_t, 2>(wPlanePart4Counter); }
	uint8_t &music_box4_counter() const { return field<uint8_t, 2>(wTempleMusicBox4Counter); }
	uint8_t &music_box5_action() const { return field<uint8_t, 2>(wTempleMusicBox5Action); }
	uint8_t &music_box5_counter() const { return field<uint8_t, 2>(wTempleMusicBox5Counter); }
	uint8_t &pal_fade2_colour3_green_unk1() const { return field<uint8_t, 2>(wPalFade2Colour3GreenUnk1); }
	uint8_t &music_box_glow_step() const { return field<uint8_t, 2>(w2d8b0); }
	uint8_t &rocks() const { return field<uint8_t, 2>(wTempleRocks); }
	uint8_t &music_box_glow_frames() const { return field<uint8_t, 2>(w2d8b1); }
	uint8_t &rock1_size() const { return field<uint8_t, 2>(wTempleRock1Size); }
	uint8_t &rock5_action() const { return field<uint8_t, 2>(wTempleRock5Action); }
	uint8_t &rock5_counter() const { return field<uint8_t, 2>(wTempleRock5Counter); }
	uint8_t &pal_fade2_colour4_green_sign() const { return field<uint8_t, 2>(wPalFade2Colour4GreenSign); }
	uint8_t &left_hand_step() const { return field<uint8_t, 2>(w2d8da); }
	uint8_t &right_hand_step() const { return field<uint8_t, 2>(w2d8dc); }
	uint8_t &scene() const { return field<uint8_t, 2>(wTempleScene); }
	uint8_t &music_is_playing() const { return field<uint8_t, 2>(wTempleMusicIsPlaying); }
	uint8_t &music_delay_counter() const { return field<uint8_t, 2>(wTempleMusicDelayCounter); }
	uint8_t &scene_state() const { return field<uint8_t, 2>(w2da04); }
	uint8_t &scene_counter() const { return field<uint8_t, 2>(wTempleSceneCounter); }
	uint8_t &pal_fade6_colour2_green_current() const { return field<uint8_t, 2>(wPalFade6Colour2GreenCurrent); }
	uint8_t &pal_fade6_colour2_green_target() const { return field<uint8_t, 2>(wPalFade6Colour2GreenTarget); }
	uint8_t &pal_fade6_colour2_green_sign() const { return field<uint8_t, 2>(wPalFade6Colour2GreenSign); }
	uint8_t &pal_fade7_colour3_red_sign() const { return field<uint8_t, 2>(wPalFade7Colour3RedSign); }
	uint8_t &pal_fade7_colour3_red_unk1() const { return field<uint8_t, 2>(wPalFade7Colour3RedUnk1); }
	// Volcano Eruption's: where each rock is on its path (over wPalFade1)
	Little16 &rock_path(int n) const { return field<Little16, BANK_wPalFade1>(static_cast<uint16_t>(wPalFade1 + n * 2)); }
};

} // namespace wl3::state
