// A frame of the level: Wario, the objects and what they do to each other,
// the camera and what it brings into view; then whether the level's over
// or paused.
#pragma once

#include "level_part.hpp"
#include "../data/named.hpp"

namespace wl3::level {

class LevelFrame : public LevelPart {
public:
	explicit LevelFrame(GB *gb) : LevelPart(gb, rom::UPDATE_LEVEL_BANK) {}

	void update();
	// a frame of a group of blocks that change together. `last` is what the
	// first becomes if it has no replacement of its own
	void change_blocks(uint8_t last = 0);

private:
	enum : uint8_t { FLOOR_SPEED = 4 }; // pixels a frame, from floor to floor

	uint8_t scrolling() const { return camera_.config_flags() & CAM_SCROLLING_MASK; }
	bool against_hidden_figure() const { return camera_.config_flags() == HIDDEN_FIGURE_CAMCONFIG; }
	bool changing_floors() const;
	// Whose collisions the blocks see
	void for_wario(bool on) { blocks_state_.block_func_wario_flag() = on ? TRUE : FALSE; }

	void update_following();
	void update_by_floor();
	void run_particles();
	void run_wario();
	void run_objects_and_place_wario();
	void run_interactions();
	void show_camera();
	void show_hidden_figure();
	void scroll_vertically();
	void change_floors();
	void end_floor_change(uint8_t dir);
	void draw_changes();

	void finish();
	void end_level();
	void press_pause();

	void change_connected_blocks(uint8_t last);
	void step_to_next_block();
};

} // namespace wl3::level
