// Count Richtertoffen (count_richtertoffen.asm): a vampire that jumps after
// Wario and shakes the ground where he lands. Landing on Wario, he flattens
// him.
#include "enemy.hpp"

namespace wl3::level {

class CountRichtertoffen : public Enemy {
public:
	explicit CountRichtertoffen(GB *gb) : Enemy(gb, BANK_CountRichtertoffenFunc, KIND) {}

	void init()
	{
		Enemy::init(UPDATE);
		set_sides(-8, 7);
		object_.coll_box_bottom() = static_cast<uint8_t>(-4);
		reset();
	}

private:
	enum : uint8_t {
		LAND_ON_WARIO = OBJSTATE_ACTIVATE,
		JUMPING = OBJSTATE_SPECIAL_1,
		FALLING = OBJSTATE_SPECIAL_2,
		LANDED = OBJSTATE_SPECIAL_3,
		ON_WARIO = OBJSTATE_5A,
	};

	void reset() override
	{
		set_interaction(OBJ_INTERACTION_RICHTERTOFFEN);
		state() = OBJSTATE_FALL;
		var3() = 0;
		show(kind_.standing);
	}
	void start_walking() override
	{
		if ((flags() & OBJFLAG_ACTIVE) && (flags() & OBJFLAG_ON_SCREEN))
			enter(OBJSTATE_WALK, ADDR_Frameset_683bc, 44);
	}
	void walk() override // on the spot
	{
		if (count_down())
			jump_at_wario();
		else
			on_floor();
	}

	void own_state(uint8_t which) override
	{
		switch (which) {
		case LAND_ON_WARIO:
			enter(ON_WARIO, SQUASH, 20);
			stand_on_wario();
			return;
		case JUMPING: rise_up(); return;
		case FALLING: come_down(); return;
		case LANDED: recover(); return;
		case ON_WARIO: flatten_wario(); return;
		}
		reset();
	}

	// -- Jumping --
	void jump(Side side)
	{
		face(side);
		enter(JUMPING, JUMP, 22);
		var3() = 0;
		play_sfx(SFX_066);
	}
	// Off him, once he's flat
	void jump_at_wario() { jump(wario_.transformation() == TRANSFORMATION_FLAT_WARIO ? other(facing()) : wario_side()); }
	void start_falling()
	{
		show(ADDR_Frameset_683c7);
		state() = FALLING;
		var3() = 0;
	}
	void rise_up()
	{
		if (count_down()) {
			start_falling();
			return;
		}
		look_at(y() - 18, x());
		if (ceiling() & 0x0f) {
			var2() = 1;
			turn_round();
			start_falling();
			return;
		}
		apply_y_movement(ADDR_Data_603d0);
		fly_ahead();
	}
	void come_down()
	{
		look_at(y(), x());
		if (landing_floor()) {
			y() = blocks_state_.pos_y();
			enter(LANDED, SQUASH, 24);
			var3() = 0;
			play_sfx(SFX_075);
			ground_shake(24);
		} else if (wario_.is_in_water_or_sand()) {
			vanish(true);
		} else {
			apply_y_movement(ADDR_Data_603e0);
			fly_ahead();
		}
	}
	void fly_ahead()
	{
		look_at(y() - 10, facing_right() ? x() + 7 : x() - 8);
		if (wall()) {
			turn_round();
			show(JUMP);
		} else {
			move_ahead();
		}
	}
	void recover() // bounces a little, by a table of 15 steps
	{
		if (var3() == 15) {
			if (count_down())
				state() = OBJSTATE_LAND;
			return;
		}
		if (var3() == 14)
			show(kind_.standing);
		apply_y_movement(ADDR_Data_604b0);
	}

	// -- On Wario --
	void stand_on_wario() { y() = static_cast<uint16_t>(wario_.y() - 8); }
	void flatten_wario()
	{
		if (state_duration() == 20) {
			if (wario_.auto_move_state()) { // he's still falling
				move_down_fast();
				return;
			}
			stand_on_wario();
		}
		if (count_down()) {
			no_actions_for(31);
			jump_at_wario();
		}
	}

	// -- What's done to him --
	void start_bumped(Side) override { jump(right_of_wario() ? RIGHT : LEFT); }
	void touched(uint8_t side_state) override
	{
		if (side_state != OBJSTATE_0B && side_state != OBJSTATE_0C) {
			reset();
			return;
		}
		face(side_state == OBJSTATE_0B ? RIGHT : LEFT);
		start_falling();
	}
	void start_standing_fall() override
	{
		state() = OBJSTATE_STANDING_FALL;
		var3() = 0;
		show(ADDR_Frameset_683de);
	}
	void lying() override // the ground's shaking doesn't wake him
	{
		if (count_down())
			state() = OBJSTATE_10;
		else
			fall_if_no_floor(OBJSTATE_12);
	}
	void start_turning() override { enter(OBJSTATE_TURN_AROUND, kind_.standing, 48); }
	void turning() override
	{
		if (count_down())
			state() = OBJSTATE_LAND;
		else
			fall_if_no_floor(OBJSTATE_STANDING_FALL_START);
	}

	static constexpr uint16_t UPDATE = ADDR_CountRichtertoffenFunc__Update;
	static constexpr Look JUMP{ADDR_Frameset_683c1, ADDR_Frameset_683c4}, SQUASH{ADDR_Frameset_683d4};
	static constexpr Kind KIND{.num_states = STATES, .standing = ADDR_Frameset_683e1, .hit = ADDR_Frameset_683d9,
		.knocked = ADDR_Frameset_683ca, .tough = true, .heavy = true};
};

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(CountRichtertoffenFunc), [](GB *gb) { CountRichtertoffen(gb).init(); }},
	{OBJECT_UPDATE(CountRichtertoffenFunc__Update), [](GB *gb) { CountRichtertoffen(gb).update(); }},
};

} // namespace wl3::level
