// The tests' entry points into home/fades.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/fades.cpp"
#include "flags.hpp"
#include "hook.hpp"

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
