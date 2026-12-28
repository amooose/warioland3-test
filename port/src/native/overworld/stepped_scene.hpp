// The scenes with steps (the prologue's, the temple's and the epilogue's):
// a step, and the frames it's been on; and within a step sub-steps, with
// theirs.
#pragma once

#include "scene_common.hpp"

namespace wl3::overworld {

class SteppedScene : public MapPart {
protected:
	using MapPart::MapPart;

	uint8_t &scene_step() { return wram_.scene_step(); }
	uint8_t &scene_frames() { return wram_.scene_frames(); }
	uint8_t &sub_step() { return wram_.scene_sub_step(); }
	uint8_t &sub_frames() { return wram_.scene_sub_frames(); }

	void next_step()
	{
		scene_frames() = 0;
		++scene_step();
	}
	void wait(uint8_t frames)
	{
		if (scene_frames() >= frames)
			next_step();
	}

	void next_sub()
	{
		sub_frames() = 0;
		++sub_step();
	}
	void wait_sub(uint8_t frames)
	{
		if (sub_frames() >= frames)
			next_sub();
	}
	// Until scene Wario's animation is over: it leads to that state
	void wait_wario(uint8_t state)
	{
		if (wram_.scene_wario_state() == state)
			next_sub();
	}
	void end_sub() // and on to the next step
	{
		sub_step() = 0;
		sub_frames() = 0;
		next_step();
	}

	// Scene Wario walking: x after this frame's
	uint8_t walk_right() { return SceneCommon(gb_).walk(true); }
	uint8_t walk_left() { return SceneCommon(gb_).walk(false); }
};

} // namespace wl3::overworld
