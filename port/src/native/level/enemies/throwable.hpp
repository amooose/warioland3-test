// Things Wario can pick up and throw, which break on what they hit.
#pragma once

#include "../object_engine/shared_states.hpp"

namespace wl3::level {

class Throwable : public SharedStates {
public:
	void init();
	void update() { run(state()); }
	void run(uint8_t state); // (the hooks name states too)

protected:
	struct Kind {
		uint16_t update; // its update function
		uint16_t whole, broken; // framesets
		uint8_t broken_frames;
		uint8_t bump_speed;
		// Rolling as it flies; 0 if it doesn't
		uint16_t rolling_left = 0, rolling_right = 0;
	};
	Throwable(GB *gb, uint8_t code_bank, const Kind &kind) : SharedStates(gb, code_bank), kind_(kind) {}

private:
	void start_bumped(Side from);
	void start_picked_up(Side side);
	void start_carried(Side side);
	void carried(Side side);
	void start_fully_thrown(Side side);
	void knock_away(Side to, uint16_t update);
	void smash();
	void broken();

	bool rolls() const { return kind_.rolling_left; }
	void show_whole()
	{
		if (rolls())
			set_frameset(kind_.whole);
	}
	void show_rolling(Side side)
	{
		if (rolls())
			set_frameset(side == LEFT ? kind_.rolling_left : kind_.rolling_right);
	}

	const Kind &kind_;
};

} // namespace wl3::level
