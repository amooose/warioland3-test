// Mizuuo (mizuuo.asm): a fish swimming back and forth that now and then
// surfaces and spits at Wario; the spit flies, then drops, and splats on
// a wall, the floor or anything it hits (or is lost in water). See
// object.hpp.
#include "../object.hpp"
#include "../../data/level/objects/mizuuo.hpp"

namespace wl3::level {

namespace {

constexpr uint8_t SURFACE = 0x5f; // var1 at which it surfaces

class Mizuuo : public Object {
public:
	explicit Mizuuo(GB *gb) : Object(gb, BANK_MizuuoFunc) {}

	void init(); // MizuuoFunc
	void swimming(); // .Update1
	void surfacing(); // .Update2
	void spitting(); // .Update3
	void diving(); // .Update4
	void spit(); // MizzouProjectileFunc
	void splat(); // .Update

private:
	uint16_t frameset(uint16_t left, uint16_t right) { return facing_right() ? right : left; }
	void set_splat(); // .asm_488b5
};

} // namespace

void Mizuuo::init()
{
	flags() = (flags() & ~OBJFLAG_INVISIBLE) | OBJFLAG_NO_COLLISION;
	set_update(SWIMMING);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_frameset(frames::INIT);
	var1() = 48;
	var2() = 8;
	move_left_by_var2();
}

// turning (for the state duration), or swimming var1 pixels, turning at
// the end; at var1 $5f it surfaces instead
void Mizuuo::swimming()
{
	no_actions();
	if (state_duration()) {
		if (!count_down())
			return;
		turn_round();
		set_frameset(frameset(frames::INIT, frames::SWIMMING));
		return;
	}
	if (var1() == SURFACE) {
		--var1();
		set_update(SURFACING);
		set_frameset(frameset(frames::SWIMMING_2, frames::SWIMMING_3));
		state_duration() = 25;
		return;
	}
	if (--var1()) {
		move(facing());
		return;
	}
	set_frameset(frameset(frames::SWIMMING_4, frames::SWIMMING_5));
	state_duration() = 34;
	var1() = 96;
}

void Mizuuo::surfacing()
{
	no_actions();
	if (!count_down())
		return;
	set_update(SPITTING);
	set_frameset(frameset(frames::SURFACING, frames::SURFACING_2));
	state_duration() = 93;
}

// spits at $24 frames left; dives at the end (or when hit)
void Mizuuo::spitting()
{
	if (state()) {
		state() = 0;
	} else if (!count_down()) {
		if (state_duration() != 36)
			return;
		play_sfx(SFX_07F);
		create_object_at_offset(frameset(rom::OBJ_PARAMS_MIZZOU_PROJECTILE_LEFT, rom::OBJ_PARAMS_MIZZOU_PROJECTILE_RIGHT));
		return;
	}
	set_frameset(frameset(frames::SPITTING, frames::SPITTING_2));
	state_duration() = 25;
	set_update(DIVING);
}

void Mizuuo::diving()
{
	no_actions();
	if (!count_down())
		return;
	set_update(SWIMMING);
	set_frameset(frameset(frames::INIT, frames::SWIMMING));
}

void Mizuuo::set_splat()
{
	set_update(SPLAT);
	set_frameset(frames::SET_SPLAT);
	state_duration() = 23;
}

// rising (var1 0), then falling once its state duration's up
void Mizuuo::spit()
{
	flags() |= OBJFLAG_NO_COLLISION;
	look_at(y(), x());
	if (solid()) {
		set_splat();
		return;
	}
	uint16_t movement = tables::SPIT_MOVEMENT;
	if (var1()) {
		if (floor()) {
			set_splat();
			return;
		}
		if (wario_.is_in_water_or_sand()) {
			flags() = 0;
			return;
		}
		movement = tables::SPIT_MOVEMENT_2;
	}
	apply_y_movement(movement);
	if (state()) {
		set_splat();
		return;
	}
	if (!state_duration() || --state_duration())
		return;
	var1() = 1;
	set_frameset(frameset(frames::SPIT, frames::SPIT_2));
}

void Mizuuo::splat()
{
	no_actions();
	if (count_down())
		flags() = 0;
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(MizuuoFunc), [](GB *gb) { Mizuuo(gb).init(); }},
	{OBJECT_UPDATE(MizuuoFunc__Update1), [](GB *gb) { Mizuuo(gb).swimming(); }},
	{OBJECT_UPDATE(MizuuoFunc__Update2), [](GB *gb) { Mizuuo(gb).surfacing(); }},
	{OBJECT_UPDATE(MizuuoFunc__Update3), [](GB *gb) { Mizuuo(gb).spitting(); }},
	{OBJECT_UPDATE(MizuuoFunc__Update4), [](GB *gb) { Mizuuo(gb).diving(); }},
	{OBJECT_UPDATE(MizzouProjectileFunc_Left), [](GB *gb) { home::move_object_x(gb, -2); Mizuuo(gb).spit(); }},
	{OBJECT_UPDATE(MizzouProjectileFunc_Right), [](GB *gb) { home::move_object_x(gb, 2); Mizuuo(gb).spit(); }},
	{OBJECT_UPDATE(MizzouProjectileFunc__Update), [](GB *gb) { Mizuuo(gb).splat(); }},
};

} // namespace wl3::level
