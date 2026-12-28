// The rock (rock.asm), to be thrown.
#include "throwable.hpp"

namespace wl3::level {

class Rock : public Throwable {
public:
	explicit Rock(GB *gb) : Throwable(gb, BANK_RockFunc, KIND) {}

private:
	static constexpr Kind KIND{.update = ADDR_RockFunc__Update, .whole = ADDR_Frameset_69bfe, .broken = ADDR_Frameset_69c01,
		.broken_frames = 25, .bump_speed = 1};
};

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(RockFunc), [](GB *gb) { Rock(gb).init(); }},
	{OBJECT_UPDATE(RockFunc__Update), [](GB *gb) { Rock(gb).update(); }},
};

} // namespace wl3::level
