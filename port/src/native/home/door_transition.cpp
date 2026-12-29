// Door transitions (src/home/door_transition.asm): the tiles around Wario
// covered step by step, up and left in turn, from the V-Blank function, as
// the level's sub-state counts the steps.
#include "door_transition.hpp"
#include "memory.hpp"
#include "vblank_routines.hpp"

namespace wl3::home {

namespace {

constexpr uint8_t GFX_RAM = 0x03; // the WRAM bank both use

class DoorTransition {
public:
	explicit DoorTransition(GB *gb) : gb_(gb), mem_(gb) {}

	void set_vblank(); // VBlank_DoorTransition
	void update(); // DoorTransition
	void effect(); // VBlank_DoorTransition.DoTransitionEffect

private:
	void prepare_next_step();
	void cover_tile(uint16_t at);
	uint16_t fill_upwards(uint16_t at, uint8_t n);
	uint16_t fill_left(uint16_t at, uint8_t n);

	GB *gb_;
	Memory mem_;
	state::Game game_{gb_};
	state::Room room_{gb_};
	state::Screen screen_{gb_};
	state::Sound sound_{gb_};
	state::Wario wario_{gb_};
	Display display_{gb_};
};

void DoorTransition::set_vblank() { put_aside_vblank(gb_, VBLANK_DOOR); }

// .PrepareNextStepInTransitionEffect: 2 more tiles each way, from one
// tile down and left (wrapping in the BG map), for 16 steps
void DoorTransition::prepare_next_step()
{
	if (room_.door_transition_counter() >= 16)
		return;
	room_.transition_effect_step() = static_cast<uint8_t>(room_.transition_effect_step() + 2);
	// wDoorTransitionEffectBGPtr (low byte first): one row below
	uint8_t &lo = room_.door_transition_effect_bg_ptr().lo();
	uint8_t &hi = room_.door_transition_effect_bg_ptr().hi();
	unsigned below = lo + TILEMAP_WIDTH;
	lo = static_cast<uint8_t>(below);
	uint8_t row = static_cast<uint8_t>(hi + (below >> 8));
	if (row >= (v0BGMap0 + TILEMAP_WIDTH * TILEMAP_HEIGHT) >> 8)
		row = static_cast<uint8_t>(row - ((TILEMAP_WIDTH * TILEMAP_HEIGHT) >> 8)); // wrap up
	hi = row;
	// one column left
	lo = static_cast<uint8_t>(lo - 1);
	if ((lo & 0x1f) == 0x1f)
		lo = static_cast<uint8_t>(lo + TILEMAP_WIDTH); // wrap right
}

// a step of the transition per two frames, the orientation toggling;
// after 17, the V-Blank function back, the music and SFX stopped and the
// level's next sub-state
void DoorTransition::update()
{
	if (!(room_.door_transition_counter() | room_.door_transition_orientation())) {
		game_.unused_c186() = 0x01;
		set_vblank();
		room_.door_transition_orientation() ^= 1;
		room_.transition_effect_step() = 1;
		// starting with Wario's tile
		room_.door_transition_effect_bg_ptr() = wario_.tile_bg_ptr();
	} else if (room_.door_transition_orientation() ^= 1) { // .already_started
		prepare_next_step();
	} else if (++room_.door_transition_counter() >= 17) { // .skip_incr_step
		put_back_vblank(gb_);
		room_.door_transition_counter() = 0;
		game_.unused_c186() = 0;
		room_.door_transition_orientation() = 0;
		sound_.music().hi() = 0xff; // stop_music
		sound_.music().lo() = 0x00;
		sound_.sfx().hi() = 0xff; // stop_sfx
		sound_.sfx().lo() = 0x00;
		++game_.sub_state();
	}
}

// one tile: the attribute's palette 7 (and $7f / or $0f, in VRAM1), the
// tile $7f
void DoorTransition::cover_tile(uint16_t at)
{
	display_.use_vram(1); // BANK("VRAM1")
	mem_[at] = static_cast<uint8_t>((mem_[at] & 0x7f) | 0x0f);
	display_.use_vram(0); // BANK("VRAM0")
	mem_[at] = 0x7f;
}

// n tiles up (n 0 being 256), wrapping down below v0BGMap0
uint16_t DoorTransition::fill_upwards(uint16_t at, uint8_t n)
{
	do {
		cover_tile(at);
		at = static_cast<uint16_t>(at - TILEMAP_WIDTH);
		if ((at >> 8) < (v0BGMap0 >> 8))
			at = static_cast<uint16_t>((((at >> 8) + 0x04) & 0xff) << 8 | (at & 0xff)); // wrap down
	} while (--n);
	return at;
}

// n tiles right along the row (ld [hli]), wrapping back at its end
uint16_t DoorTransition::fill_left(uint16_t at, uint8_t n)
{
	do {
		cover_tile(at);
		at++;
		if (!(at & 0x1f))
			at = static_cast<uint16_t>(at - TILEMAP_WIDTH); // wrap left
	} while (--n);
	return at;
}

// the scroll, then the step's tiles: up then left, or left then up
void DoorTransition::effect()
{
	display_.set_scroll(screen_.scx(), screen_.scy());
	uint8_t step = room_.transition_effect_step();
	uint16_t at = room_.door_transition_effect_bg_ptr();
	if (room_.door_transition_orientation()) {
		at = fill_upwards(at, step);
		fill_left(at, static_cast<uint8_t>(step + 1));
	} else { // .left_then_up
		at = fill_left(at, step);
		fill_upwards(at, step);
	}
}

} // namespace

const VBlankRoutine VBLANK_DOOR{VBLANK_ROUTINE(VBlank_DoorTransition__Func, VBlank_DoorTransition__end),
	[](GB *gb) { DoorTransition(gb).effect(); }};

void update_door_transition(GB *gb) { DoorTransition(gb).update(); }

} // namespace wl3::home
