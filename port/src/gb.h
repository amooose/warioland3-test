// Core machine state for the Wario Land 3 PC port.
//
// The port runs the game as a hybrid: routines that have been hand-ported to C
// are registered as hooks (see hooks.h) and run natively, everything else is
// executed by the SM83 interpreter (cpu.c) straight from the ROM that the
// disassembly builds. All code, native or interpreted, shares this one machine
// state, so the two can call each other freely.
#ifndef GB_H
#define GB_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define GB_SCREEN_W 160
#define GB_SCREEN_H 144

// CPU clock in single-speed mode (T-cycles per second).
#define GB_CLOCK_HZ 4194304
#define GB_CYCLES_PER_LINE 456
#define GB_LINES_PER_FRAME 154
#define GB_CYCLES_PER_FRAME (GB_CYCLES_PER_LINE * GB_LINES_PER_FRAME)

// The cartridge has 32 KiB of battery-backed RAM.
#define GB_SRAM_BANKS 4

#define AUDIO_SAMPLE_RATE 48000
// Enough for a little over one frame of stereo audio.
#define AUDIO_BUFFER_FRAMES 4096

// Interrupt flag bits
enum {
	INT_VBLANK = 1 << 0,
	INT_STAT = 1 << 1,
	INT_TIMER = 1 << 2,
	INT_SERIAL = 1 << 3,
	INT_JOYPAD = 1 << 4,
};

// Flag register bits
enum {
	FLAG_Z = 0x80,
	FLAG_N = 0x40,
	FLAG_H = 0x20,
	FLAG_C = 0x10,
};

// Joypad buttons, as a bitmask (1 = pressed)
enum {
	BTN_RIGHT = 1 << 0,
	BTN_LEFT = 1 << 1,
	BTN_UP = 1 << 2,
	BTN_DOWN = 1 << 3,
	BTN_A = 1 << 4,
	BTN_B = 1 << 5,
	BTN_SELECT = 1 << 6,
	BTN_START = 1 << 7,
};

typedef struct {
	// Registers. Kept as individual bytes; use the REG_* helpers for pairs.
	uint8_t a, f, b, c, d, e, h, l;
	uint16_t sp, pc;
	bool ime;
	int ime_delay; // EI enables interrupts after the next instruction
	bool halted;
	bool stopped;
	bool double_speed;
	bool speed_switch_armed;
} CPU;

struct GB;

// Lines of a frame from which the background scrolls differently (the native
// renderer's: video/renderer.hpp)
#define PPU_MAX_SCROLL_SPLITS 8
typedef struct {
	uint8_t line, scx, scy;
} ScrollSplit;

typedef struct {
	int lx;  // dot within current line (0..455)
	int mode;
	bool stat_line; // previous state of the combined STAT interrupt line
	bool hdma_active;
	// The ROM bank the transfer's $4000-$7fff source is in, + 1, given by
	// native code (gb_vram_dma); 0: the bank mapped at each block, as the
	// hardware reads it
	int hdma_bank;
	int window_line; // internal window line counter
	// ARGB8888, GB_SCREEN_W * GB_SCREEN_H. Allocated separately so copies
	// of the machine state (the difftest makes many) stay small.
	uint32_t *framebuffer;
	bool frame_ready;
	// Draws a whole frame at V-Blank (native_draw_frame). NULL: a scanline at
	// a time, as the hardware does, for the asm (the reference).
	void (*draw_frame)(const struct GB *gb, uint32_t *out);
	// The next frame's, the first being line 0's; none: the registers'
	ScrollSplit scroll_split[PPU_MAX_SCROLL_SPLITS + 1];
	int scroll_splits;
	// Per-pixel BG info for sprite priority while rendering a line.
	uint8_t line_bg_color[GB_SCREEN_W];
	uint8_t line_bg_attr[GB_SCREEN_W];
} PPU;

typedef struct {
	bool on;
	bool dac;
	int length; // remaining length counter
	bool length_enable;
	int volume;
	int env_period, env_timer;
	bool env_up;
	int freq;    // 11-bit frequency value
	int timer;   // frequency timer, counts down in T-cycles
	int duty_pos;
	int duty;
	// Channel 1 sweep
	int sweep_period, sweep_timer, sweep_shift;
	bool sweep_down, sweep_enabled;
	int sweep_shadow;
	// Channel 3 wave
	int wave_pos;
	// Channel 4 noise
	uint16_t lfsr;
} APUChannel;

typedef struct {
	APUChannel ch[4];
	bool power;
	int frame_seq_timer;
	int frame_seq_step;
	// Resampling
	double sample_acc;
	int16_t *buffer; // AUDIO_BUFFER_FRAMES stereo frames, allocated separately
	int buffer_len; // in stereo frames
} APU;

typedef struct GB {
	CPU cpu;
	PPU ppu;
	APU apu;

	uint8_t *rom;
	size_t rom_size;
	int rom_banks;
	int rom_bank;    // currently mapped ROMX bank
	int sram_bank;
	bool sram_enabled;

	uint8_t vram[2][0x2000];
	uint8_t wram[8][0x1000];
	uint8_t sram[GB_SRAM_BANKS][0x2000];
	uint8_t oam[0xa0];
	uint8_t io[0x80];
	uint8_t hram[0x7f];
	uint8_t ie;

	uint8_t bg_pal[64];
	uint8_t obj_pal[64];

	uint16_t div_counter;
	uint8_t joypad; // BTN_* bits

	uint64_t cycles; // total T-cycles executed (in CPU speed units)
	bool sram_dirty;
	int lcd_off_dots; // time since the last frame while the LCD is off

	// Called once per frame at the start of VBlank (or every frame's worth
	// of time while the LCD is off). The frontend presents the framebuffer,
	// paces to 60 Hz, plays audio and polls input from here. Because it is a
	// callback, native code may run across frame boundaries freely.
	void (*frame_cb)(struct GB *gb);
	void *user;
	uint64_t frame_count;

	// For per-frame traces (trace.c); unused otherwise. pc_cb runs before
	// every instruction or native routine. The read tap catches the next
	// read of tap_addr: it returns tap_value instead if tap_override, then
	// leaves the value it returned in tap_value and clears tap_addr.
	void (*pc_cb)(struct GB *gb, int bank); // bank: the one pc is in
	// sees (and may replace) every read of memory
	uint8_t (*read_cb)(struct GB *gb, uint16_t addr, uint8_t value);
	// Counts of the instructions the interpreter runs (not native code):
	// one per ROM byte, then one per address $0000-$ffff for code in RAM.
	uint64_t *asm_profile;
	// Counts of the reads of ROMX through the memory map (the bank mapped),
	// one per ROM byte: what still relies on bank switching (--romx-report)
	uint64_t *romx_reads;
	// and for each ROM byte, the routine running at its last read (bank << 16 | pc)
	uint32_t *romx_reader;
	uint16_t tap_addr;
	bool tap_override;
	uint8_t tap_value;

	// Set while the difftest runs a routine in isolation: gb_call then
	// executes without advancing the rest of the hardware.
	bool no_tick;
	// How many gb_call()s are in progress. Save states can only be taken or
	// loaded at depth 0, when no native code is mid-routine.
	int call_depth;
	// A jmp_buf in the loop that runs the game, or NULL. When native code
	// calls into the game's reset (InitWithoutDemoPowerUpReset, which throws
	// the stack away), gb_call_ret longjmps there instead of nesting the
	// rest of the session inside the call, which would never return.
	void *reset_unwind;
	// The native frame loop (game_loop, src/native/home/start.cpp) is
	// running: it never returns, so a reset from inside it unwinds
	// (reset_unwind) as one from a nested call does.
	bool in_frame_loop;
	// Called at the top of each pass of the native frame loop, where no
	// native code is mid-routine and a game frame has just ended: the
	// frontend takes and loads save states there, and a trace check
	// compares the frame. Code that loads a state here longjmps to
	// reset_unwind after it, leaving the loop.
	void (*loop_cb)(struct GB *gb);

	// Support for the difftest and fuzzer; all zero in normal play.
	struct {
		bool active;    // illegal opcodes set crashed instead of exiting
		// The native run goes by play's rules for ROM banks (no switches,
		// see gb_switches_banks), a wrong one mapped (--play-banks)
		bool play_banks;
		bool crashed;
		// Memory accesses left before out_of_budget is called (0: no limit).
		// Stops native code that loops forever on garbage input.
		uint64_t budget;
		void (*out_of_budget)(struct GB *gb);
		// The registers hooks the CPU dispatched during the check may
		// clobber (their contracts): the native routine's results there
		// aren't the asm's, so they aren't compared. Reached that way, a
		// hook runs code the routine doesn't (fuzzed RAM code, say).
		unsigned nested_clobbers;
		// Offsets into this struct of the RAM bytes read, if read_log_cap.
		uint32_t *read_log;
		int read_log_len, read_log_cap;
		// One byte per ROM byte, set when an instruction there executes.
		uint8_t *exec_map;
		// Set when the run does something real game code never does, which
		// a fuzzed input can provoke: a data access to the stack (other than
		// push/pop/call/ret), switching the ROM bank from code running in
		// the switchable bank, or executing RAM other than HRAM and the WRAM
		// code buffers. Native and asm can't be compared then.
		bool unrealistic;
		bool in_stack_op;
		// Time flows in this check (see difftest.c): reads of the clock
		// registers then give whatever the moment of the read happens to be.
		bool timed;
		// The input is a fuzzed variant, not a real call (set for the asm
		// run only, where op, the opcode being executed, is meaningful).
		bool fuzzed;
		uint8_t op;
		uint16_t stack_lo, stack_hi;
	} test;
} GB;

// Pair helpers
#define REG_AF(gb) ((uint16_t)((gb)->cpu.a << 8 | (gb)->cpu.f))
#define REG_BC(gb) ((uint16_t)((gb)->cpu.b << 8 | (gb)->cpu.c))
#define REG_DE(gb) ((uint16_t)((gb)->cpu.d << 8 | (gb)->cpu.e))
#define REG_HL(gb) ((uint16_t)((gb)->cpu.h << 8 | (gb)->cpu.l))
// Functions rather than macros so the value is evaluated exactly once
// (SET_HL(gb, gb_pop16(gb)) must pop once).
static inline void set_pair(uint8_t *hi, uint8_t *lo, uint16_t v)
{
	*hi = (uint8_t)(v >> 8);
	*lo = (uint8_t)v;
}
#define SET_BC(gb, v) set_pair(&(gb)->cpu.b, &(gb)->cpu.c, (uint16_t)(v))
#define SET_DE(gb, v) set_pair(&(gb)->cpu.d, &(gb)->cpu.e, (uint16_t)(v))
#define SET_HL(gb, v) set_pair(&(gb)->cpu.h, &(gb)->cpu.l, (uint16_t)(v))

// gb.c
bool gb_init(GB *gb, const char *rom_path);
void gb_free(GB *gb);
void gb_reset(GB *gb);
// Run until the PPU finishes a frame.
void gb_run_frame(GB *gb);
// Advance all hardware by the given number of CPU T-cycles.
void gb_tick(GB *gb, int cycles);
bool gb_load_sram(GB *gb, const char *path);
bool gb_save_sram(GB *gb, const char *path);

// mem.c
uint8_t gb_read(GB *gb, uint16_t addr);
void gb_write(GB *gb, uint16_t addr, uint8_t val);
uint16_t gb_read16(GB *gb, uint16_t addr);
// The byte of RAM (WRAM, VRAM, SRAM, OAM, I/O, HRAM) at addr in the current
// banks, or NULL for ROM and unmapped addresses.
uint8_t *gb_ram_byte(GB *gb, uint16_t addr);
void gb_write16(GB *gb, uint16_t addr, uint16_t val);
uint8_t gb_io_read(GB *gb, uint8_t reg);
void gb_io_write(GB *gb, uint8_t reg, uint8_t val);
void gb_push16(GB *gb, uint16_t val);
uint16_t gb_pop16(GB *gb);

// cpu.c
// Execute one instruction (or service an interrupt). Returns T-cycles used.
int cpu_step(GB *gb);
#if WL3_INTERPRETER
// Runs one instruction of the original code at PC (interp.c); returns its
// cycles. Only in the development build.
int interp_exec(GB *gb);
#endif
// Call the routine at addr (in the currently mapped bank) and run it to
// completion, through hooks or the interpreter. Used by native code to call
// routines that may or may not have been ported yet.
void gb_call(GB *gb, uint16_t addr);
// Runs the native routine at addr straight from native code, if it has one
// that returns (not HOOK_MANUAL_RET): no CPU dispatch, return address or
// stack, as a direct call. False if there's none (then use gb_call_ret).
// The asm's ROM bank switches are bookkeeping in play: native code reads ROM
// and finds its routines by bank. They're kept under test, where the hooks
// are compared against the asm, and where code runs from the bank mapped
// (the asm by address, a DMA's source).
static inline bool gb_switches_banks(const GB *gb) { return gb->test.active && !gb->test.play_banks; }
// Native code in play read ROM through the bank mapped, which isn't kept:
// reports it on stderr (the first few times). It should name the bank
void gb_mapped_read_in_play(const GB *gb, uint16_t addr);
// maps bank for real (wROMBank and the MBC), for code that runs from it
void gb_map_rom_bank(GB *gb, uint8_t bank);
// a call by address into code with no native routine: it runs from the bank
// mapped, so with bank mapped for it
void gb_call_asm_in(GB *gb, uint8_t bank, uint16_t addr);
bool gb_call_native(GB *gb, uint16_t addr);
// The same for the routine at bank:addr, found and run whatever bank is
// mapped (no bank switch): native code that knows its callee's bank
bool gb_call_native_in(GB *gb, int bank, uint16_t addr);
// The asm's jp addr at the end of a routine, from a hook that returns
// normally: what runs there returns for it. A ROM routine with a native
// routine that returns, or RAM code ram_tail_jump knows, runs directly;
// anything else runs on the CPU at this sp until its ret pops the hook's
// return address, which the hook's own return then pops again (sp is put
// back; nothing is written). No stack is used that the asm doesn't.
void gb_tail_jump(GB *gb, uint16_t addr);
// gb_call, but pushing ret as the return address, as the asm's own call
// would: for callees that may look at the stack. ret is where the asm's call
// instruction returns to; it is never executed here.
void gb_call_ret(GB *gb, uint16_t addr, uint16_t ret);
// The same, for a callee that may pop past the call's frame and return to
// the caller's caller (as the game's block functions are free to): then it
// returns false, with PC and SP where the code left them, and the native
// caller (a PORT_JUMP) must return straight away.
bool gb_call_ret_unwind(GB *gb, uint16_t addr, uint16_t ret);

// Debugging: dump recently executed instructions, stop-and-dump at an address.
void cpu_dump_history(GB *gb, int n);
void cpu_set_breakpoint(int bank, uint16_t addr);

// src/native/video/renderer.cpp
void native_draw_frame(const GB *gb, uint32_t *out);

// ppu.c
void ppu_tick(GB *gb, int cycles);
void ppu_lcd_off(GB *gb);
void ppu_hdma_start(GB *gb, uint8_t val);
// Starts the VRAM DMA set up in rVDMA_SRC/DEST (len: rVDMA_LEN's value), a
// ROM source read from bank for the whole transfer, whatever is mapped
void gb_vram_dma(GB *gb, uint8_t bank, uint8_t len);
// The same from WRAM bank `bank`
void gb_vram_dma_ram(GB *gb, int bank, uint8_t len);

// apu.c
void apu_reset(GB *gb);
void apu_tick(GB *gb, int cycles);
uint8_t apu_read(GB *gb, uint8_t reg);
void apu_write(GB *gb, uint8_t reg, uint8_t val);

#ifdef __cplusplus
}
#endif

#endif
