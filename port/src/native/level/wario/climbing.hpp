// Climbing: ladders, and fences, which he can also cross sideways.
#pragma once

#include "state.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

// What the two share: sliding down, which with the Lead Overalls is an attack
class Climbing : protected WarioState {
public:
	void update_sliding();

protected:
	explicit Climbing(GB *gb) : WarioState(gb, rom::UPDATE_WARIO_STATES_GROUP2_BANK) {}
	~Climbing() = default;

	virtual bool within_reach() const = 0; // still something to hold on to
	virtual void enter_climbing() = 0;

	static constexpr uint8_t STEP_SOUND_FRAMES = 32;

	void enter_sliding(uint8_t state);
	void climb_animation(); // with its sounds and dust
	void land();
};

class OnLadder final : public Climbing {
public:
	explicit OnLadder(GB *gb) : Climbing(gb) {}

	void enter_climbing() override;

	void update_climbing();
	void update_holding();
	void update_shaken(); // slipping down, the ground shaking
	void update_getting_off();
	void update_scratching(); // bored

private:
	bool within_reach() const override { return wario_.ladder_interaction(); }

	void enter_holding();
	void enter_getting_off();
	void enter_scratching();

	void climb_up();
	void climb_down();
	bool blocked_beside(bool right);
	bool bored();
};

class OnFence final : public Climbing {
public:
	explicit OnFence(GB *gb) : Climbing(gb) {}

	void enter_climbing() override;
	void enter_shaken_off();

	void update_climbing();
	void update_holding();
	void update_crossing();
	void update_shaken_off();

private:
	bool within_reach() const override { return wario_.is_near_fence(); }

	void enter_holding();
	void enter_crossing();

	void climb_down();
	bool jumped();
};

} // namespace wl3::level::wario
