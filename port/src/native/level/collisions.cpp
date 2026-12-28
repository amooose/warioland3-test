// Wario's collisions with the level's blocks (collisions.asm). See
// collisions.hpp.
#include "collisions.hpp"
#include "block_types.hpp"
#include "wario/transitions.hpp"
#include "../home/level_map.hpp"
#include "../home/floor_transition.hpp"
#include "../home/wario.hpp"

namespace wl3::level {

namespace {

class Collisions : public LevelPart {
public:
	explicit Collisions(GB *gb) : LevelPart(gb, BANK_Func_19b51), last_(gb->cpu.b) {}

	uint8_t at_hpos(uint8_t point);
	uint8_t beside(bool right);
	uint8_t touch(); // the block at wBlockPtr
	uint8_t body(int height, int right = 0);
	uint8_t ground();
	uint8_t standing();
	uint8_t landing();
	uint8_t side(bool right);
	uint8_t front() { return side(mem_.direction()); }
	uint8_t head();
	uint8_t both_sides();

	template <class F>
	uint8_t for_wario(F check)
	{
		mem_.block_func_wario_flag() = TRUE;
		const uint8_t result = check();
		mem_.block_func_wario_flag() = FALSE;
		return result;
	}

private:
	void can_break() { mem_.block_func_break_flag() = TRUE; }
	void can_break_with_head()
	{
		if (mem_.transformation() != TRANSFORMATION_PUFFY_WARIO)
			can_break();
	}
	void can_break_landing()
	{
		if (mem_.is_smash_attacking())
			can_break();
	}

	// Points from Wario's position. A side's is `in` pixels inside his box,
	// and the box's offsets are bytes.
	void look(int up, int right = 0);
	int side_of_box(bool right, uint8_t in) const;
	int above_box(uint8_t by) const { return static_cast<uint8_t>(by - mem_.collision_box_top()); }

	uint8_t touch_above();
	uint8_t under_gap();

	// The last result, or what else the asm has in b there: a block that
	// breaks with no replacement of its own becomes that
	uint8_t last_;
};

void Collisions::look(int up, int right)
{
	mem_.pos_y() = static_cast<uint16_t>(mem_.wario_y() - up);
	mem_.pos_x() = static_cast<uint16_t>(mem_.wario_x() + right);
}

int Collisions::side_of_box(bool right, uint8_t in) const
{
	return right ? static_cast<uint8_t>(mem_.collision_box_right() - in)
		     : -static_cast<uint8_t>(-mem_.collision_box_left() - in);
}

uint8_t Collisions::touch()
{
	last_ = process_block(gb_, last_);
	gb_->cpu.b = last_;
	return last_;
}

uint8_t Collisions::at_hpos(uint8_t point)
{
	last_ = home::block_ptr(gb_, mem_.point()).bank;
	mem_.collision_points() = point;
	return touch();
}

uint8_t Collisions::beside(bool right)
{
	uint8_t &column = mem_.block_pointer().lo();
	column += right ? 1 : -1;
	return column == (right ? 0x00 : 0xff) ? last_ : touch();
}

// The block a row up from the last one
uint8_t Collisions::touch_above()
{
	uint8_t &row = mem_.block_pointer().hi();
	--row;
	if (row == MAP_TOP - 1) {
		row = MAP_END - 1;
		--mem_.block_ptr_bank();
	}
	return touch();
}

// ---- What he's in ----

uint8_t Collisions::body(int height, int right)
{
	look(height, right);
	zero(mem_.water_interaction(), mem_.ladder_interaction(), mem_.room_transition_param(), mem_.is_in_sand(),
		mem_.is_near_fence(), mem_.is_in_air_current());
	return at_hpos(BODY);
}

uint8_t Collisions::both_sides()
{
	mem_.touched_floor() = FALSE;
	if (body(0, side_of_box(false, 3)) && !mem_.touched_floor())
		return last_;
	mem_.touched_floor() = FALSE;
	if (!body(0, side_of_box(true, 3)))
		mem_.touched_floor() = TRUE;
	return last_;
}

// ---- Under him ----

uint8_t Collisions::ground()
{
	mem_.wario_slope_interaction() = 0;
	look(0);
	return at_hpos(FEET);
}

uint8_t Collisions::standing()
{
	mem_.unused_ced3() = 1;
	if (ground())
		return last_;
	mem_.unused_ced3() = 0;
	for (bool right : {false, true}) {
		look(0, side_of_box(right, 3));
		if (at_hpos(FEET_SIDE))
			return last_;
	}
	const uint8_t object = mem_.is_on_steppable_object();
	if (object)
		mem_.pos_y() = static_cast<uint16_t>(mem_.wario_y());
	return object;
}

uint8_t Collisions::landing()
{
	mem_.wario_slope_interaction() = 0;
	can_break_landing();
	look(0);
	if (at_hpos(LANDING))
		return last_;
	for (bool right : {false, true}) {
		can_break_landing();
		look(0, side_of_box(right, 3));
		if (at_hpos(LANDING_SIDE))
			return last_;
		if (const uint8_t object = mem_.is_on_steppable_object())
			return object;
	}
	return 0;
}

// ---- Beside him ----

// Low on his side; and an attack there also breaks the block above
uint8_t Collisions::side(bool right)
{
	can_break();
	const bool flat = mem_.transformation() == TRANSFORMATION_FLAT_WARIO;
	look(static_cast<uint8_t>((flat ? 1 : 7) - mem_.collision_box_bottom()), side_of_box(right, 1));
	mem_.feet_block_row() = mem_.pos_y().lo() & 0xf0;
	const uint8_t wall = at_hpos(FRONT);
	if (!(wall & 0x0f))
		return under_gap();
	if (!mem_.attack_counter())
		return wall;
	can_break();
	touch_above();
	mem_.unused_c18d() = 1;
	return 1;
}

// Nothing's in the way low down. If his head's a block higher and that one
// stops him, he crouches (or slides) under it.
uint8_t Collisions::under_gap()
{
	const uint8_t head_row = static_cast<uint8_t>(mem_.wario_y().lo() + mem_.collision_box_top() + 2) & 0xf0;
	if (!mem_.is_crouching() && mem_.feet_block_row() != head_row) {
		can_break();
		last_ = head_row;
		const uint8_t wall = touch_above();
		if (!(wall & 0x0f))
			return wall;
		if (mem_.jump_vel_table() || mem_.attack_counter() || mem_.water_interaction() ||
			mem_.is_crouching() || mem_.is_on_steppable_object() || mem_.transformation() || mem_.is_in_sand())
			return wall;
		const uint8_t pad = mem_.joypad_down();
		const bool right = (pad & PAD_RIGHT) || (!(pad & PAD_LEFT) && mem_.direction());
		home::move_wario_x(gb_, right ? 2 : -2);
		wario::go(gb_, wario::CROUCH_OR_SLIDE);
	}
	mem_.unused_c18d() = 0;
	return 0;
}

// ---- Above him ----

uint8_t Collisions::head()
{
	mem_.jump_collision() = TRUE;
	can_break_with_head();
	look(above_box(2));
	if (at_hpos(HEAD))
		return last_;
	mem_.jump_collision() = FALSE;
	for (bool right : {false, true}) {
		can_break_with_head();
		look(above_box(2), side_of_box(right, 3));
		if (at_hpos(HEAD_SIDE))
			return last_;
	}
	return 0;
}

} // namespace

uint8_t check_centre_collision(GB *gb) { return Collisions(gb).standing(); }
uint8_t check_front_collision(GB *gb) { return Collisions(gb).front(); }
uint8_t check_up_collision(GB *gb) { return Collisions(gb).head(); }
uint8_t check_airborne_collision(GB *gb) { return Collisions(gb).landing(); }
static uint8_t check_landing(GB *gb)
{
	Collisions collisions(gb);
	return collisions.for_wario([&] { return collisions.landing(); });
}
void follow_ground(GB *gb)
{
	if (check_landing(gb))
		home::trigger_floor_transition(gb);
	else
		home::handle_downwards_floor_transition(gb);
}
uint8_t check_right_collision(GB *gb) { return Collisions(gb).side(true); }
uint8_t check_left_collision(GB *gb) { return Collisions(gb).side(false); }
uint8_t check_ground(GB *gb) { return Collisions(gb).ground(); }
uint8_t check_sides(GB *gb) { return Collisions(gb).both_sides(); }
template <int height> uint8_t check_body(GB *gb) { return Collisions(gb).body(height); }
template uint8_t check_body<0>(GB *);
template uint8_t check_body<4>(GB *);
template uint8_t check_body<12>(GB *);
template uint8_t check_body<24>(GB *);
template uint8_t check_body<26>(GB *);
uint8_t check_block(GB *gb, uint8_t points) { return Collisions(gb).at_hpos(points); }
uint8_t check_block_beside(GB *gb, bool right) { return Collisions(gb).beside(right); }
uint8_t check_wario_bottom(GB *gb, bool right)
{
	Collisions collisions(gb);
	return collisions.for_wario([&] { return collisions.side(right); });
}

} // namespace wl3::level

using namespace wl3::level;

// The result goes to b. No caller reads another register these leave.
PORT_EX(CheckCentreCollision, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_centre_collision(gb); }
PORT_EX(CheckFrontCollision, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_front_collision(gb); }
PORT_EX(CheckUpCollision, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_up_collision(gb); }
PORT_EX(CheckAirborneCollision, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_airborne_collision(gb); }
PORT_EX(Func_19741, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_right_collision(gb); }
PORT_EX(Func_197b1, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_left_collision(gb); }
PORT_EX(Func_19706, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_wario_bottom(gb, true); }
PORT_EX(Func_19713, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_wario_bottom(gb, false); }
PORT_EX(Func_198c7, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_ground(gb); }
PORT_EX(Func_19a77, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_sides(gb); }
PORT_EX(Func_19acd, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_body<12>(gb); }
PORT_EX(Func_19ae4, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_body<26>(gb); }
PORT_EX(Func_19afb, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_body<24>(gb); }
PORT_EX(Func_19b12, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_body<0>(gb); }
PORT_EX(Func_19b25, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_body<4>(gb); }

PORT_EX(Func_19b51, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_block(gb, FEET); }
PORT_EX(Func_19b7b, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_block(gb, LANDING); }
PORT_EX(Func_19b8b, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_block(gb, FEET_SIDE); }
PORT_EX(Func_19b9b, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_block(gb, HEAD_SIDE); }
PORT_EX(Func_19bc3, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_block(gb, FRONT); }
PORT_EX(_ProcessBlockOnLeft, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_block_beside(gb, false); }
PORT_EX(_ProcessBlockOnRight, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_block_beside(gb, true); }
// unreferenced: the same, with no check for the map's edge
PORT_EX(Func_19bab, 0, ALL_REGISTERS & ~R_B)
{
	--wl3::Memory(gb).block_pointer().lo();
	gb->cpu.b = Collisions(gb).touch();
}
PORT_EX(Func_19bb7, 0, ALL_REGISTERS & ~R_B)
{
	++wl3::Memory(gb).block_pointer().lo();
	gb->cpu.b = Collisions(gb).touch();
}
// He's landed on the floor of a floor transition, or falls to the next:
// jumps on to the home routine, with a = b
PORT_EX(Func_19720, HOOK_MANUAL_RET, ALL_REGISTERS & ~(R_A | R_F | R_B))
{
	const uint8_t landed = check_landing(gb);
	gb->cpu.b = landed;
	gb->cpu.a = landed;
	gb->cpu.f = static_cast<uint8_t>((landed ? 0 : FLAG_Z) | FLAG_H); // and a
	JUMP_TO(landed ? ADDR_TriggerFloorTransition : ADDR_TriggerDownwardsFloorTransition);
}

PORT_COVERED(Func_19b3a);
PORT_COVERED(Func_19b5c);
PORT_COVERED(Func_19bce);
PORT_COVERED(DecrementBlockPtr);
PORT_COVERED(IncrementBlockPtr);
PORT_COVERED(Func_19bd3);
PORT_COVERED(Func_19beb);
PORT_COVERED(Func_19bfb);
PORT_COVERED(Func_19c0b);
PORT_COVERED(Func_19823);
PORT_COVERED(Func_19832);
PORT_COVERED(CheckBottomRightCollision);
PORT_COVERED(CheckBottomLeftCollision);
PORT_COVERED(Func_19942);
