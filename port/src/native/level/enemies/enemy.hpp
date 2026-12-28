// What the enemies Wario can bump, attack, pick up and throw have in common.
//
// What happens to one is a state (wCurObjState): the interactions and the
// object engine set the ones up to $29, most of which start another one
// ($30 on). An enemy says how it looks, overrides what it does differently,
// and has up to a dozen states of its own (own_state).
#pragma once

#include "../object_engine/shared_states.hpp"

namespace wl3::level {

// Its animation, by the side it faces
struct Look {
	uint16_t left, right;

	constexpr Look() : left(0), right(0) {}
	constexpr Look(uint16_t both) : left(both), right(both) {}
	constexpr Look(uint16_t to_left, uint16_t to_right) : left(to_left), right(to_right) {}
};

class Enemy : public SharedStates {
public:
	void update() { run(state()); }
	void run(uint8_t state); // (the hooks name states too)

protected:
	struct Kind {
		uint8_t num_states;
		Look standing, bumped, hit, knocked, turning;
		uint8_t turn_frames = 0, turns_at = 0; // the frames left when it faces the other way
		bool tough = false; // it takes garlic, or a super smash, to defeat it
		bool heavy = false;
	};
	static constexpr uint8_t STATES = 0x5d, STATES_WITH_FULL_THROW = 0x60;

	Enemy(GB *gb, uint8_t code_bank, const Kind &kind) : SharedStates(gb, code_bank), kind_(kind) {}

	// -- What it does (enemy.cpp has the usual) --
	virtual void reset(); // falls to the ground, facing Wario
	virtual void start_walking();
	virtual void walk() = 0;
	virtual void start_turning();
	virtual void turning();
	virtual void own_state(uint8_t state); // those the others don't use

	// -- What's done to it --
	virtual bool shaken(); // by the ground: it wobbles
	virtual void start_bumped(Side from);
	virtual void bumped_by(Side from) { SharedStates::bumped(other(from)); }
	virtual void attacked(Side from);
	virtual void flung(Side to);
	virtual void pounded(); // smashed, or touched by what makes it vanish
	virtual void touched(uint8_t side_state); // OBJSTATE_0B to OBJSTATE_0E
	virtual void start_picked_up(Side side);
	virtual void start_carried(Side side);
	virtual void start_fully_thrown(Side side);
	virtual void start_wobble(Side side);
	virtual void start_standing_fall();
	virtual void standing_fall() { fall_standing(); }
	virtual void start_wobbling_fall();
	virtual void start_knocked_off(Side side);
	virtual void knocked_away(Side side, Height height) { bounce_off(side, height); }
	virtual void start_stunned(Side side);
	virtual void start_lying();
	virtual void lying();
	virtual void start_getting_up();
	virtual void getting_up();

	virtual void set_hit_box() {} // the collision box while something's done to it
	virtual void become_harmless() { set_interaction(OBJ_INTERACTION_00); }

	// -- Tools --
	void init(uint16_t update); // as its update function from now on
	void show(Look look) { set_frameset(facing_right() ? look.right : look.left); }
	void face_wario() { face(wario_side()); }
	void enter(uint8_t new_state, Look look, uint8_t frames);

	bool wario_ahead(uint8_t distance) const;
	// He's level and near: it turns to him, or takes up `state`
	bool notices_wario(uint8_t distance_y, uint8_t distance_x, uint8_t state, Look look, uint8_t frames);

	bool shaken(uint8_t new_state); // by the ground
	bool on_floor(); // or it falls
	// Of the floor, or against a wall: its sides are `reach` from its x
	// (the left one is a pixel further out than half its width)
	bool at_edge(uint8_t half_width) { return at_edge_by(reach(half_width)); }
	bool at_wall(uint8_t half_width) { return at_wall_by(reach(half_width)); }
	bool at_edge_by(uint8_t reach);
	bool at_wall_by(uint8_t reach);
	void move_ahead() { move(facing()); }
	void move_ahead_slowly() { move_slowly(facing()); }
	bool walk_on(uint8_t half_width); // false when something's in its way
	bool turned(uint8_t turns_at); // a frame of turning round; true when it has
	void knock(uint8_t new_state, Look look, uint8_t speed);
	bool start_rolling(uint8_t side_state); // pushed by a side it isn't hurt by
	bool rolled(Side side); // a frame of it; true when it's over
	void stunned(Side side);
	void carried(Side side);

	const Kind &kind_;

private:
	bool shrugs_off(uint8_t power) const;
	uint8_t reach(uint8_t half_width) const { return static_cast<uint8_t>(facing_right() ? half_width : half_width + 1); }
	void restart_animation();
};

} // namespace wl3::level
