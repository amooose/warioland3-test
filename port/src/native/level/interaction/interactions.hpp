// Wario and the objects he touches. Every frame the objects on screen are
// checked in turn; the first one he overlaps acts on him by its interaction
// (or, for the few that let the frame go on, the next one too): coins and
// treasure are taken, enemies are bumped, stepped on, attacked, picked up
// or sting him, platforms carry him, and many things transform him.
//
// The object learns what happened to it from its `action` (OBJACTION_*),
// with the sides it was touched on.
#pragma once

#include "../wario/state.hpp"
#include "../../data/named.hpp"

namespace wl3::level {

class Interactions : wario::WarioState {
public:
	explicit Interactions(GB *gb) : WarioState(gb, rom::PROCESS_INTERACTIONS_BANK) {}

	void process();

private:
	using Handler = void (Interactions::*)();
	static const Handler HANDLERS[NUM_OBJ_INTERACTIONS];

	// -- The object he touches (contact.cpp) --------------------------------

	bool next_contact();
	bool touches(uint16_t object);
	void find_side();
	// Lets the next object he touches act on him too
	void keep_looking() { keep_looking_ = true; }
	bool keep_looking_ = false;

	ObjectSlot object() const { return object_.at(object_.ptr()); }
	void set_action(uint8_t action);

	// The sides, as the object is to him: above means he's above it
	bool from(uint8_t sides) const { return interaction_.interaction_side() & sides; }
	bool from_above() const { return from(INTERACTION_UP); }
	bool from_below() const { return from(INTERACTION_DOWN); }
	bool from_above_or_below() const { return from(INTERACTION_UP | INTERACTION_DOWN); }
	bool at_front() const { return from(interaction_.direction() == DIRECTION_RIGHT ? INTERACTION_LEFT : INTERACTION_RIGHT); }
	bool at_back() const { return from(interaction_.direction() == DIRECTION_RIGHT ? INTERACTION_RIGHT : INTERACTION_LEFT); }
	bool object_on_left() const { return interaction_.screen_x_pos() < wario_.screen_x_pos(); }
	uint8_t side_of_object() const { return object_on_left() ? INTERACTION_LEFT : INTERACTION_RIGHT; }
	void add_side() { interaction_.interaction_side() = interaction_.interaction_side() | side_of_object(); }

	// How far he overlaps it, measured from each side, or 0xff
	uint8_t &depth_above() const { return interaction_.depth_above(); }
	uint8_t &depth_below() const { return interaction_.depth_below(); }
	uint8_t &depth_on_right() const { return interaction_.depth_on_right(); }
	uint8_t &depth_on_left() const { return interaction_.depth_on_left(); }

	void face_away() { wario_.direction() = object_on_left() ? DIRECTION_RIGHT : DIRECTION_LEFT; }
	bool is_heavy() const { return interaction_.interaction_type() & HEAVY_OBJ; }
	bool has(uint8_t power_up) const { return progress_.power_up_level() >= power_up; }
	bool being_stung() const { return wario_.invincible_counter() == 1; }
	bool is_holding() const { return (wario_.grab_state() & GRAB_STATE_MASK) == GRAB_IDLE; }
	bool room_to_stand();

	void touch_nothing() {}
	void touch_and_mark() { set_action(OBJACTION_06); }

	// -- Taking things (taking.cpp) -----------------------------------------

	void add_coins(uint8_t coins); // in BCD
	void take_coin();
	void take_big_coin();
	void take_colour_coin();
	void take_musical_coin();
	void take_key(uint8_t key);
	void take_grey_key() { take_key(GREY_KEY_F); }
	void take_red_key() { take_key(RED_KEY_F); }
	void take_green_key() { take_key(GREEN_KEY_F); }
	void take_blue_key() { take_key(BLUE_KEY_F); }
	void touch_chest(uint8_t key, uint8_t treasure, uint8_t screen);
	void touch_grey_chest() { touch_chest(GREY_KEY_F, GREY_TREASURE_F, LVLEND_GREY_TREASURE); }
	void touch_red_chest() { touch_chest(RED_KEY_F, RED_TREASURE_F, LVLEND_RED_TREASURE); }
	void touch_green_chest() { touch_chest(GREEN_KEY_F, GREEN_TREASURE_F, LVLEND_GREEN_TREASURE); }
	void touch_blue_chest() { touch_chest(BLUE_KEY_F, BLUE_TREASURE_F, LVLEND_BLUE_TREASURE); }
	void open_chest();
	void vanish_other_objects();

	// -- Enemies (enemies.cpp) ----------------------------------------------

	void touch_enemy();
	void touch_side();
	void bump();
	void bump_off();
	void bump_off_loudly(); // the boss reacts
	void bump_off_unnoticed();
	void attack();
	void attack_or_bump_off();
	void attack_or_bump_off_loudly();
	void vanish_object(); // touched by him transformed

	void step_on();
	void step_on_transformed();
	void drop_flat();
	void bounce_off_top();
	void bounce_high();
	void drop_from_below();
	void smash();
	void smash_or_bump_off();
	void smash_or_bump_off_loudly();

	void pick_up_or_step_on();
	bool pick_up();

	void sting();
	void touch_sting_front();
	void touch_sting_back();
	void touch_sting_top();
	void touch_sting_bottom();
	void touch_hard_front();
	void touch_boss_sting_front();
	void touch_boss_sting_top();
	void touch_boss_sting_bottom();
	void touch_boss_sting_front_or_smash();
	void touch_hebarii();
	void touch_wormwould();
	void touch_robo_mouse();
	void grab_by_hand();
	void grab_by_front();
	void block_front();

	// -- In water (water.cpp) -----------------------------------------------

	bool untouchable_in_water();
	void bump_in_water();
	void step_on_in_water();
	void sting_in_water();
	void sting_or_bump_in_water(bool stings);
	void touch_in_water();
	void touch_sting_in_water();
	void touch_haridama();
	void touch_scowler();
	void touch_pesce();
	void touch_launcher_in_water();
	void knock_back_in_water();
	void knock_back_in_water_from_above();
	void touch_turtle();
	void plan_teleport();
	void teleport(uint8_t state);
	void teleport_in_water();
	void teleport_on_land();

	// -- Things in his way (solid.cpp) --------------------------------------

	void stand_on();
	void stand_on_or_smash();
	void push_out();
	void run_into();
	void push_down();
	void attack_or_push_out();
	bool touch_top_or_sides();
	void touch_solid();
	void touch_solid_or_step_on();
	void touch_walkable();
	void touch_stove();
	void touch_froggy();
	void touch_froggy_side();
	void stand_on_or_pick_up();
	void hit_by_rock();
	void touch_tadpole();

	// -- Transformations (transforming.cpp) ---------------------------------

	bool is_lasting() const { return wario_.transformation() & TRANSFORMATIONF_PERSISTENT; }
	bool resists(uint8_t transformation) const { return is_lasting() || wario_.transformation() == transformation; }
	bool can_become(uint8_t transformation);
	void transform(uint8_t transformation, uint8_t touch, uint8_t spike_reaction);
	void transform_vulnerable(uint8_t transformation);

	void set_on_fire();
	void light_torch();
	void make_fat();
	void electrify();
	void make_invisible();
	void make_zombie();
	void make_vampire();
	void put_in_bubble();
	void make_snowman();
	void freeze();
	void wrap_in_string();
	void blow_up();
	void make_bouncy();
	void make_crazy();
	void make_blind();
	void split();
	void carry_by_magic();
	void launch();
	void flatten();
	void shoot_ball();
	void hang_on_rail();
	void hang_on_owl();
	void hold_up();
	void wash_off();

	void touch_silky();
	void touch_silk();
	void touch_pneumo();
	void touch_bouncy();
	void touch_fire_bot();
	void touch_orange_bird();
	void touch_richtertoffen();
	void touch_omodon();
	void touch_shooter();
	void touch_tortoise();
};

} // namespace wl3::level
