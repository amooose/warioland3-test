// An object's update, each frame: it's copied to wCurObj, reacts to what
// Wario did to it, runs its own update function, moves on in its animation,
// is unloaded if it's far off screen, and is copied back.
#pragma once

#include "shared_states.hpp"

namespace wl3::level {

class CurrentObject : public SharedStates {
public:
	explicit CurrentObject(GB *gb) : SharedStates(gb) {}

	enum Mode {
		NORMAL,
		IN_TEMPLE, // which has one of its own (HiddenFigure)
		FLOOR_TRANSITION, // new ones start, but none move
	};
	void update(ObjectSlot slot, Mode mode);
	void place(ObjectSlot slot, Mode mode); // only on the screen: one the other player's game updates

private:
	void show_on_screen();
	void place_on_screen(Mode mode);
	void load(ObjectSlot slot);
	void store(ObjectSlot slot);
	void react();
	void run_update_function(uint8_t bank);
	uint8_t code_bank() const;

	void set_state(uint8_t state, uint8_t no_action_frames);
	void set_state_by_side(uint8_t from_right, uint8_t from_left);
	void set_state_by_direction(uint8_t no_action_frames);
	void start_wobble();

	void unload_off_screen();
};

} // namespace wl3::level
