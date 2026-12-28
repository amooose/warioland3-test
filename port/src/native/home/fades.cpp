// Home's palette fades; see fades.hpp.
#include "fades.hpp"

#include "../flags.hpp"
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
void pack(Memory mem, uint8_t *colour, FadeFrame &f)
{
	uint8_t r = mem.cur_red(), g = mem.cur_green(), b = mem.cur_blue();
	colour[0] = static_cast<uint8_t>(r | (g & 0x07) << 5);
	f.c = static_cast<uint8_t>((g & 0x18) >> 3);
	f.a = static_cast<uint8_t>((b << 2 | b >> 6) | f.c); // rlca / rlca / or c
	colour[1] = f.a;
}

int speed_steps(Memory mem)
{
	uint8_t speed = mem.fade_speed();
	return speed == FADE_SPEED_SLOW ? 1 : speed == FADE_SPEED_NORMAL ? 2 : 4;
}

// to white: each component up by the speed's step, up to $1f
void lighten(GB *gb, FadeFrame &f)
{
	Memory mem(gb);
	int step = speed_steps(mem);
	uint8_t *rgb = &mem.cur_rgb();
	for (int i = 0; i < COLOURS; i++) {
		uint8_t *colour = mem.shown_bg_pals() + 2 * i;
		unpack(colour, rgb);
		for (int c = 2; c >= 0; c--) {
			uint8_t v = static_cast<uint8_t>(rgb[c] + step);
			rgb[c] = v >= 0x1f ? 0x1f : v;
		}
		uint8_t r = mem.cur_red(), g = mem.cur_green(), b = mem.cur_blue();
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
	Memory mem(gb);
	uint8_t *rgb = &mem.cur_rgb(), *target = &mem.target_rgb();
	for (int i = 0; i < COLOURS; i++) {
		uint8_t *colour = mem.shown_bg_pals() + 2 * i;
		unpack(mem.bg_pals() + 2 * i, target);
		unpack(colour, rgb);
		for (int c = 2; c >= 0; c--)
			rgb[c] = towards(rgb[c], target[c]);
		pack(mem, colour, f);
	}
	f.e = PALS_END;
}

// Down by the speed's step, stopping at 0, then up to the target if below
// it. A component at 0 wraps to $ff and down, and stays (it's not below).
uint8_t darken(Memory mem, uint8_t v, uint8_t target)
{
	int steps = speed_steps(mem);
	for (int i = 0; i < steps; i++)
		if (!--v)
			break;
	return v < target ? target : v;
}

// One frame: the set-up on the first two, then the step and the count.
template <class Step>
FadeFrame frame(GB *gb, uint8_t limit, bool unreferenced, Step step)
{
	Memory mem(gb);
	FadeFrame f{};
	f.counter = mem.pal_fade_counter();
	if (f.counter < 2) {
		if (f.counter == 0) {
			mem.unused_c186() = 1;
			put_aside_vblank(gb, VBLANK_STORE_PALS);
			++mem.pal_fade_counter();
			return f;
		}
		const WithoutInterrupts critical(gb);
		VBLANK_APPLY_PALS.install(gb);
	}
	f.stepped = true;
	step(f);
	f.limit = limit;
	if (++mem.pal_fade_counter() < limit)
		return f;
	put_back_vblank(gb);
	if (!unreferenced)
		mem.fade_speed() = 0;
	mem.pal_fade_counter() = 0;
	mem.unused_c186() = 0;
	f.sub_state = mem.sub_state();
	++mem.sub_state();
	f.done = true;
	return f;
}

// 33 frames, or 18 / 10 at the faster speeds
uint8_t frames_by_speed(Memory mem)
{
	uint8_t speed = mem.fade_speed();
	return speed == FADE_SPEED_SLOW ? 33 : speed == FADE_SPEED_NORMAL ? 18 : 10;
}

void set_speed(GB *gb, uint8_t speed)
{
	if (speed != 0xff)
		Memory(gb).fade_speed() = speed;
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
		store_bg_pals(gb_, mem_.shown_bg_pals());
		store_ob_pals(gb_, mem_.shown_ob_pals());
		transfer_sprites();
	}
	// shows the ones the fade works out
	void apply()
	{
		scroll();
		apply_bg_pals(gb_, mem_.shown_bg_pals());
		apply_ob_pals(gb_, mem_.shown_ob_pals());
		transfer_sprites();
	}
};

} // namespace

const VBlankRoutine VBLANK_STORE_PALS{VBLANK_ROUTINE(VBlank_88d__Func, VBlank_88d__end), [](GB *gb) { FadeVBlank(gb).store(); }};
const VBlankRoutine VBLANK_APPLY_PALS{VBLANK_ROUTINE(VBlank_8bf__Func, VBlank_8bf__end), [](GB *gb) { FadeVBlank(gb).apply(); }};

FadeFrame fade_bg_to_white(GB *gb, uint8_t speed)
{
	set_speed(gb, speed);
	return frame(gb, frames_by_speed(Memory(gb)), false, [&](FadeFrame &f) { lighten(gb, f); });
}

FadeFrame darken_bg_to_pal(GB *gb, uint8_t speed)
{
	set_speed(gb, speed);
	Memory mem(gb);
	return frame(gb, frames_by_speed(mem), false, [&](FadeFrame &f) {
		towards_pals1(gb, f, [&](uint8_t v, uint8_t t) { return darken(mem, v, t); });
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
	return frame(gb, 0x21, true, [&](FadeFrame &f) {
		Memory mem(gb);
		uint8_t *rgb = &mem.cur_rgb();
		for (int i = 0; i < COLOURS; i++) {
			uint8_t *colour = mem.shown_bg_pals() + 2 * i;
			unpack(colour, rgb);
			for (int c = 2; c >= 0; c--)
				if (rgb[c])
					rgb[c]--;
			pack(mem, colour, f);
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

using namespace wl3::home;
namespace flags = wl3::flags;

namespace {

// The registers a fade frame leaves: d is the page its loop walked; b the
// frame count it compared with (or, for the unreferenced two, 0).
void fade_regs(GB *gb, const FadeFrame &f, uint8_t d, bool limit_in_b = true)
{
	wl3::Memory mem(gb);
	if (!f.stepped) { // the first frame: VBlank_88d, then inc [hl]
		gb->cpu.a = mem[ADDR_VBlank_88d__Func + 2];
		gb->cpu.b = 0;
		SET_DE(gb, wVBlankFunc + 3);
		SET_HL(gb, wPalFadeCounter);
		gb->cpu.f = FLAG_C; // cp 2's carry, kept since
		return;
	}
	gb->cpu.c = f.c;
	if (!f.done) {
		gb->cpu.a = static_cast<uint8_t>(f.counter + 1);
		gb->cpu.b = limit_in_b ? f.limit : 0;
		gb->cpu.d = d;
		gb->cpu.e = f.e;
		SET_HL(gb, wPalFadeCounter);
		gb->cpu.f = flags::cp(gb->cpu.a, f.limit);
		return;
	}
	gb->cpu.a = 0;
	gb->cpu.b = 0;
	SET_DE(gb, wVBlankFunc + 3);
	SET_HL(gb, wSubState);
	gb->cpu.f = flags::inc(0, f.sub_state); // after xor a
}

} // namespace

PORT_EX(FadeBGToWhite, 0, 0)
{
	fade_regs(gb, fade_bg_to_white(gb), wTempBGPals >> 8);
}

PORT_EX(FadeBGToWhite_Normal, 0, 0)
{
	fade_regs(gb, fade_bg_to_white(gb, FADE_SPEED_NORMAL), wTempBGPals >> 8);
}

PORT_EX(SlowFadeBGToWhite, 0, 0)
{
	fade_regs(gb, fade_bg_to_white(gb, FADE_SPEED_FAST), wTempBGPals >> 8);
}

PORT_EX(FastFadeToWhite, 0, 0)
{
	fade_regs(gb, fade_bg_to_white(gb, FADE_SPEED_SLOW), wTempBGPals >> 8);
}

PORT_EX(DarkenBGToPal, 0, 0)
{
	fade_regs(gb, darken_bg_to_pal(gb), wTempPals1 >> 8);
}

PORT_EX(DarkenBGToPal_Normal, 0, 0)
{
	fade_regs(gb, darken_bg_to_pal(gb, FADE_SPEED_NORMAL), wTempPals1 >> 8);
}

PORT_EX(DarkenBGToPal_Fast, 0, 0)
{
	fade_regs(gb, darken_bg_to_pal(gb, FADE_SPEED_FAST), wTempPals1 >> 8);
}

PORT_EX(SlowFadeFromWhite, 0, 0)
{
	fade_regs(gb, darken_bg_to_pal(gb, FADE_SPEED_SLOW), wTempPals1 >> 8);
}

PORT_EX(SlowFadeInScreen, 0, 0)
{
	fade_regs(gb, slow_fade_in_screen(gb), wTempPals1 >> 8);
}

PORT_EX(Func_54e, 0, 0)
{
	fade_regs(gb, func_54e(gb), wTempBGPals >> 8, false);
}

PORT_EX(Func_7cf, 0, 0)
{
	fade_regs(gb, func_7cf(gb), 0xc0, false);
}

// the last CopyHLToDE's registers
static void vblank_func_regs(GB *gb, uint16_t func)
{
	SET_HL(gb, func + 3);
	SET_DE(gb, wVBlankFunc + 3);
	gb->cpu.a = wl3::Memory(gb)[func + 2];
	gb->cpu.b = 0;
	gb->cpu.f = static_cast<uint8_t>((gb->cpu.f & FLAG_C) | FLAG_Z | FLAG_N);
}

PORT_EX(VBlank_88d, 0, 0)
{
	put_aside_vblank(gb, VBLANK_STORE_PALS);
	vblank_func_regs(gb, ADDR_VBlank_88d__Func);
}

PORT_EX(VBlank_8bf, 0, 0)
{
	const WithoutInterrupts critical(gb);
	VBLANK_APPLY_PALS.install(gb);
	vblank_func_regs(gb, ADDR_VBlank_8bf__Func);
}

// What their .Funcs jump to (their caller keeps the registers)
PORT_LOCAL_EX(VBlank_88d, asm_8a9, 0, ALL_REGISTERS) { VBLANK_STORE_PALS.run(gb); }
PORT_LOCAL_EX(VBlank_8bf, asm_8d0, 0, ALL_REGISTERS) { VBLANK_APPLY_PALS.run(gb); }
