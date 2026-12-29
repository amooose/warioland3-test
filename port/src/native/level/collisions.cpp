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
	explicit Collisions(GB *gb, uint8_t last = 0) : LevelPart(gb, BANK_Func_19b51), last_(last) {}

	uint8_t at_hpos(uint8_t point);
	uint8_t beside(bool right);
	uint8_t touch(); // the block at wBlockPtr
	uint8_t body(int height, int right = 0);
	uint8_t ground();
	uint8_t standing();
	uint8_t landing();
	uint8_t side(bool right);
	uint8_t front() { return side(wario_.direction()); }
	uint8_t head();
	uint8_t both_sides();

	template <class F>
	uint8_t for_wario(F check)
	{
		blocks_state_.block_func_wario_flag() = TRUE;
		const uint8_t result = check();
		blocks_state_.block_func_wario_flag() = FALSE;
		return result;
	}

private:
	void can_break() { blocks_state_.block_func_break_flag() = TRUE; }
	void can_break_with_head()
	{
		if (wario_.transformation() != TRANSFORMATION_PUFFY_WARIO)
			can_break();
	}
	void can_break_landing()
	{
		if (wario_.is_smash_attacking())
			can_break();
	}

	// Points from Wario's position. A side's is `in` pixels inside his box,
	// and the box's offsets are bytes.
	void look(int up, int right = 0);
	int side_of_box(bool right, uint8_t in) const;
	int above_box(uint8_t by) const { return static_cast<uint8_t>(by - wario_.collision_box_top()); }

	uint8_t touch_above();
	uint8_t under_gap();

	// The last result, or what else the asm has in b there: a block that
	// breaks with no replacement of its own becomes that
	uint8_t last_;
};

void Collisions::look(int up, int right)
{
	blocks_state_.pos_y() = static_cast<uint16_t>(wario_.y() - up);
	blocks_state_.pos_x() = static_cast<uint16_t>(wario_.x() + right);
}

int Collisions::side_of_box(bool right, uint8_t in) const
{
	return right ? static_cast<uint8_t>(wario_.collision_box_right() - in)
		     : -static_cast<uint8_t>(-wario_.collision_box_left() - in);
}

uint8_t Collisions::touch()
{
	return last_ = process_block(gb_, last_);
}

uint8_t Collisions::at_hpos(uint8_t point)
{
	last_ = home::block_ptr(gb_, blocks_state_.point()).bank;
	blocks_state_.collision_points() = point;
	return touch();
}

uint8_t Collisions::beside(bool right)
{
	uint8_t &column = blocks_state_.block_pointer().lo();
	column += right ? 1 : -1;
	return column == (right ? 0x00 : 0xff) ? last_ : touch();
}

// The block a row up from the last one
uint8_t Collisions::touch_above()
{
	uint8_t &row = blocks_state_.block_pointer().hi();
	--row;
	if (row == MAP_TOP - 1) {
		row = MAP_END - 1;
		--blocks_state_.block_ptr_bank();
	}
	return touch();
}

// ---- What he's in ----

uint8_t Collisions::body(int height, int right)
{
	look(height, right);
	zero(blocks_state_.water_interaction(), wario_.ladder_interaction(), room_.transition_param(), wario_.is_in_sand(),
		wario_.is_near_fence(), wario_.is_in_air_current());
	return at_hpos(BODY);
}

uint8_t Collisions::both_sides()
{
	wario_.touched_floor() = FALSE;
	if (body(0, side_of_box(false, 3)) && !wario_.touched_floor())
		return last_;
	wario_.touched_floor() = FALSE;
	if (!body(0, side_of_box(true, 3)))
		wario_.touched_floor() = TRUE;
	return last_;
}

// ---- Under him ----

uint8_t Collisions::ground()
{
	wario_.slope_interaction() = 0;
	look(0);
	return at_hpos(FEET);
}

uint8_t Collisions::standing()
{
	blocks_state_.unused_ced3() = 1;
	if (ground())
		return last_;
	blocks_state_.unused_ced3() = 0;
	for (bool right : {false, true}) {
		look(0, side_of_box(right, 3));
		if (at_hpos(FEET_SIDE))
			return last_;
	}
	const uint8_t object = wario_.is_on_steppable_object();
	if (object)
		blocks_state_.pos_y() = static_cast<uint16_t>(wario_.y());
	return object;
}

uint8_t Collisions::landing()
{
	wario_.slope_interaction() = 0;
	can_break_landing();
	look(0);
	if (at_hpos(LANDING))
		return last_;
	for (bool right : {false, true}) {
		can_break_landing();
		look(0, side_of_box(right, 3));
		if (at_hpos(LANDING_SIDE))
			return last_;
		if (const uint8_t object = wario_.is_on_steppable_object())
			return object;
	}
	return 0;
}

// ---- Beside him ----

// Low on his side; and an attack there also breaks the block above
uint8_t Collisions::side(bool right)
{
	can_break();
	const bool flat = wario_.transformation() == TRANSFORMATION_FLAT_WARIO;
	look(static_cast<uint8_t>((flat ? 1 : 7) - wario_.collision_box_bottom()), side_of_box(right, 1));
	blocks_state_.feet_block_row() = blocks_state_.pos_y().lo() & 0xf0;
	const uint8_t wall = at_hpos(FRONT);
	if (!(wall & 0x0f))
		return under_gap();
	if (!wario_.attack_counter())
		return wall;
	can_break();
	touch_above();
	blocks_state_.unused_c18d() = 1;
	return 1;
}

// Nothing's in the way low down. If his head's a block higher and that one
// stops him, he crouches (or slides) under it.
uint8_t Collisions::under_gap()
{
	const uint8_t head_row = static_cast<uint8_t>(wario_.y().lo() + wario_.collision_box_top() + 2) & 0xf0;
	if (!wario_.is_crouching() && blocks_state_.feet_block_row() != head_row) {
		can_break();
		last_ = head_row;
		const uint8_t wall = touch_above();
		if (!(wall & 0x0f))
			return wall;
		if (wario_.jump_vel_table() || wario_.attack_counter() || blocks_state_.water_interaction() ||
			wario_.is_crouching() || wario_.is_on_steppable_object() || wario_.transformation() || wario_.is_in_sand())
			return wall;
		const uint8_t pad = input_.down();
		const bool right = (pad & PAD_RIGHT) || (!(pad & PAD_LEFT) && wario_.direction());
		home::move_wario_x(gb_, right ? 2 : -2);
		wario::go(gb_, wario::CROUCH_OR_SLIDE);
	}
	blocks_state_.unused_c18d() = 0;
	return 0;
}

// ---- Above him ----

uint8_t Collisions::head()
{
	blocks_state_.jump_collision() = TRUE;
	can_break_with_head();
	look(above_box(2));
	if (at_hpos(HEAD))
		return last_;
	blocks_state_.jump_collision() = FALSE;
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
uint8_t check_block_beside(GB *gb, bool right, uint8_t last) { return Collisions(gb, last).beside(right); }
uint8_t check_wario_bottom(GB *gb, bool right)
{
	Collisions collisions(gb);
	return collisions.for_wario([&] { return collisions.side(right); });
}

} // namespace wl3::level
