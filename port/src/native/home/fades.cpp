// Home's palette fades; see fades.hpp.
#include "fades.hpp"

#include "memory.hpp"
#include "pals.hpp"
#include "vblank_routines.hpp"

namespace wl3::home {

namespace {

constexpr int COLOURS = 8 * PAL_SIZE; // 64: through wTempBGPals and wTempOBPals
constexpr uint8_t PALS_END = 2 * COLOURS; // e after them

// The steps, each over every colour from wTempBGPals on; a colour is
// RGB555, little-endian. They walk with inc e / dec e, never carrying
// into d.
void unpack(const uint8_t *colour, uint8_t *rgb)
{
	rgb[0] = colour[0] & 0x1f;
	rgb[1] = static_cast<uint8_t>(((colour[0] & 0xe0) >> 5) | ((colour[1] & 0x03) << 3));
	rgb[2] = static_cast<uint8_t>((colour[1] & 0x7c) >> 2);
}

// wCurRGB back into the colour. Components aren't masked, so one that
// wrapped below 0 spills into the others, as in the asm.
void pack(GB *gb, uint8_t *colour, FadeFrame &f)
{
	const state::Screen screen(gb);
	uint8_t r = screen.cur_red(), g = screen.cur_green(), b = screen.cur_blue();
	colour[0] = static_cast<uint8_t>(r | (g & 0x07) << 5);
	f.c = static_cast<uint8_t>((g & 0x18) >> 3);
	f.a = static_cast<uint8_t>((b << 2 | b >> 6) | f.c); // rlca / rlca / or c
	colour[1] = f.a;
}

int speed_steps(GB *gb)
{
	uint8_t speed = state::Screen(gb).fade_speed();
	return speed == FADE_SPEED_SLOW ? 1 : speed == FADE_SPEED_NORMAL ? 2 : 4;
}

// to white: each component up by the speed's step, up to $1f
void lighten(GB *gb, FadeFrame &f)
{
	const state::Screen screen(gb);
	int step = speed_steps(gb);
	uint8_t *rgb = &screen.cur_rgb();
	for (int i = 0; i < COLOURS; i++) {
		uint8_t *colour = screen.shown_bg_pals() + 2 * i;
		unpack(colour, rgb);
		for (int c = 2; c >= 0; c--) {
			uint8_t v = static_cast<uint8_t>(rgb[c] + step);
			rgb[c] = v >= 0x1f ? 0x1f : v;
		}
		uint8_t r = screen.cur_red(), g = screen.cur_green(), b = screen.cur_blue();
		colour[0] = static_cast<uint8_t>(r | (g & 0x07) << 5);
		f.c = static_cast<uint8_t>((g & 0x18) >> 3);
		f.a = static_cast<uint8_t>(b << 2 | f.c);
		colour[1] = f.a;
	}
	f.e = PALS_END;
}

// towards wTempPals1 (on page target), each component by towards(cur,
// target)
template <class Towards>
void towards_pals1(GB *gb, FadeFrame &f, Towards towards)
{
	const state::Screen screen(gb);
	uint8_t *rgb = &screen.cur_rgb(), *target = &screen.target_rgb();
	for (int i = 0; i < COLOURS; i++) {
		uint8_t *colour = screen.shown_bg_pals() + 2 * i;
		unpack(screen.bg_pals() + 2 * i, target);
		unpack(colour, rgb);
		for (int c = 2; c >= 0; c--)
			rgb[c] = towards(rgb[c], target[c]);
		pack(gb, colour, f);
	}
	f.e = PALS_END;
}

// Down by the speed's step, stopping at 0, then up to the target if below
// it. A component at 0 wraps to $ff and down, and stays (it's not below).
uint8_t darken(GB *gb, uint8_t v, uint8_t target)
{
	int steps = speed_steps(gb);
	for (int i = 0; i < steps; i++)
		if (!--v)
			break;
	return v < target ? target : v;
}

// One frame: the set-up on the first two, then the step and the count.
template <class Step>
FadeFrame frame(GB *gb, uint8_t limit, bool unreferenced, Step step)
{
	const state::Screen screen(gb);
	const state::Game game(gb);
	FadeFrame f{};
	f.counter = screen.pal_fade_counter();
	if (f.counter < 2) {
		if (f.counter == 0) {
			game.unused_c186() = 1;
			put_aside_vblank(gb, VBLANK_STORE_PALS);
			++screen.pal_fade_counter();
			return f;
		}
		const WithoutInterrupts critical(gb);
		VBLANK_APPLY_PALS.install(gb);
	}
	f.stepped = true;
	step(f);
	f.limit = limit;
	if (++screen.pal_fade_counter() < limit)
		return f;
	put_back_vblank(gb);
	if (!unreferenced)
		screen.fade_speed() = 0;
	screen.pal_fade_counter() = 0;
	game.unused_c186() = 0;
	f.sub_state = game.sub_state();
	++game.sub_state();
	f.done = true;
	return f;
}

// 33 frames, or 18 / 10 at the faster speeds
uint8_t frames_by_speed(GB *gb)
{
	uint8_t speed = state::Screen(gb).fade_speed();
	return speed == FADE_SPEED_SLOW ? 33 : speed == FADE_SPEED_NORMAL ? 18 : 10;
}

void set_speed(GB *gb, uint8_t speed)
{
	if (speed != 0xff)
		state::Screen(gb).fade_speed() = speed;
}

} // namespace

namespace {

// A fade's own V-Blank functions: the scroll, the palettes and the sprites
class FadeVBlank : public VBlankFunction {
public:
	explicit FadeVBlank(GB *gb) : VBlankFunction(gb) {}

	// keeps the ones on the screen
	void store()
	{
		scroll();
		store_bg_pals(gb_, screen_.shown_bg_pals());
		store_ob_pals(gb_, screen_.shown_ob_pals());
		transfer_sprites();
	}
	// shows the ones the fade works out
	void apply()
	{
		scroll();
		apply_bg_pals(gb_, screen_.shown_bg_pals());
		apply_ob_pals(gb_, screen_.shown_ob_pals());
		transfer_sprites();
	}
};

} // namespace

const VBlankRoutine VBLANK_STORE_PALS{VBLANK_ROUTINE(VBlank_88d__Func, VBlank_88d__end), [](GB *gb) { FadeVBlank(gb).store(); }};
const VBlankRoutine VBLANK_APPLY_PALS{VBLANK_ROUTINE(VBlank_8bf__Func, VBlank_8bf__end), [](GB *gb) { FadeVBlank(gb).apply(); }};

FadeFrame fade_bg_to_white(GB *gb, uint8_t speed)
{
	set_speed(gb, speed);
	return frame(gb, frames_by_speed(gb), false, [&](FadeFrame &f) { lighten(gb, f); });
}

FadeFrame darken_bg_to_pal(GB *gb, uint8_t speed)
{
	set_speed(gb, speed);
	return frame(gb, frames_by_speed(gb), false, [&](FadeFrame &f) {
		towards_pals1(gb, f, [&](uint8_t v, uint8_t t) { return darken(gb, v, t); });
	});
}

FadeFrame slow_fade_in_screen(GB *gb)
{
	return frame(gb, 33, false, [&](FadeFrame &f) {
		towards_pals1(gb, f, [](uint8_t v, uint8_t t) {
			return t == v ? v : t > v ? static_cast<uint8_t>(v + 1) : static_cast<uint8_t>(v - 1);
		});
	});
}

namespace {

// unreferenced: wTempBGPals (and wTempOBPals) darkened by 1 per component
// and frame, down to 0, in 33 frames
FadeFrame func_54e(GB *gb)
{
	const state::Screen screen(gb);
	return frame(gb, 0x21, true, [&](FadeFrame &f) {
		Memory mem(gb);
		uint8_t *rgb = &screen.cur_rgb();
		for (int i = 0; i < COLOURS; i++) {
			uint8_t *colour = screen.shown_bg_pals() + 2 * i;
			unpack(colour, rgb);
			for (int c = 2; c >= 0; c--)
				if (rgb[c])
					rgb[c]--;
			pack(gb, colour, f);
		}
		f.e = PALS_END;
	});
}

// unreferenced: up by 1 per component and frame until equal to
// wTempPals1's, in 33 frames (the pages fixed at $c0 and $c1)
FadeFrame func_7cf(GB *gb)
{
	return frame(gb, 0x21, true, [&](FadeFrame &f) {
		towards_pals1(gb, f, [](uint8_t v, uint8_t t) { return v == t ? v : static_cast<uint8_t>(v + 1); });
	});
}

} // namespace

} // namespace wl3::home
