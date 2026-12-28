// The small leaf (small_leaf.asm): a one-way platform that wilts once
// Wario's stood on it, then comes back. See object.hpp.
#include "../object_engine/shared_states.hpp"

namespace wl3::level {

namespace {

constexpr uint16_t REGROWN = ADDR_SmallLeafFunc__Update4;
constexpr uint16_t IDLE = ADDR_SmallLeafFunc__Update1;
constexpr uint16_t WILTING = ADDR_SmallLeafFunc__Update2;
constexpr uint16_t GONE = ADDR_SmallLeafFunc__Update3;

class SmallLeaf : public SharedStates {
public:
	explicit SmallLeaf(GB *gb) : SharedStates(gb, BANK_SmallLeafFunc) {}

	void init(); // SmallLeafFunc
	void reset(); // .Init
	void regrown(); // .Update4
	void idle(); // .Update1
	void wilting(); // .Update2
	void gone(); // .Update3

private:
	bool attacked(); // vanishes (Func_3173) if so; else clears the state
};

} // namespace

void SmallLeaf::init()
{
	flags() = (flags() & ~OBJFLAG_INVISIBLE) | OBJFLAG_NO_COLLISION;
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_sides(-7, 6);
	set_bottom(-13);
	reset();
}

void SmallLeaf::reset()
{
	set_update(IDLE);
	set_frameset(ADDR_Frameset_68a9f);
}

void SmallLeaf::regrown()
{
	no_actions();
	if (count_down())
		reset();
}

bool SmallLeaf::attacked()
{
	uint8_t s = state();
	if (s == OBJSTATE_VANISH_TOUCH || (s & ~1) == OBJSTATE_ATTACKED_LEFT_START) {
		vanish_for_good();
		return true;
	}
	state() = 0;
	return false;
}

// until Wario steps on it
void SmallLeaf::idle()
{
	one_way_platform();
	if (attacked())
		return;
	if (!(flags() & OBJFLAG_STEPPED))
		return;
	flags() &= ~OBJFLAG_STEPPED;
	set_frameset(ADDR_Frameset_68aa8);
	state_duration() = 40;
	set_update(WILTING);
}

// no longer solid for its last frames
void SmallLeaf::wilting()
{
	if (attacked())
		return;
	if (state_duration() < 15)
		no_actions();
	if (!count_down())
		return;
	state_duration() = 155;
	flags() = (flags() & ~OBJFLAG_STEPPED) | OBJFLAG_INVISIBLE;
	set_update(GONE);
}

void SmallLeaf::gone()
{
	no_actions();
	if (!count_down())
		return;
	flags() &= ~OBJFLAG_INVISIBLE;
	set_frameset(ADDR_Frameset_68abb);
	state_duration() = 40;
	set_update(REGROWN);
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(SmallLeafFunc), [](GB *gb) { SmallLeaf(gb).init(); }},
	{OBJECT_UPDATE(SmallLeafFunc__Update4), [](GB *gb) { SmallLeaf(gb).regrown(); }},
	{OBJECT_UPDATE(SmallLeafFunc__Update1), [](GB *gb) { SmallLeaf(gb).idle(); }},
	{OBJECT_UPDATE(SmallLeafFunc__Update2), [](GB *gb) { SmallLeaf(gb).wilting(); }},
	{OBJECT_UPDATE(SmallLeafFunc__Update3), [](GB *gb) { SmallLeaf(gb).gone(); }},
};

} // namespace wl3::level

using SmallLeaf = wl3::level::SmallLeaf;

PORT_LOCAL_EX(SmallLeafFunc, Init, 0, ALL_REGISTERS) { wl3::level::through_h(gb); SmallLeaf(gb).reset(); }
