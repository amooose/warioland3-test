// The tests' entry points into home/system.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/system.cpp"
#include "flags.hpp"
#include "hook.hpp"

using namespace wl3::home;
namespace flags = wl3::flags;

PORT_EX(UpdateJoypad, 0, 0)
{
	const wl3::state::Input input(gb);
	update_joypad(gb);
	wl3::Memory mem(gb);
	gb->cpu.c = input.down();
	gb->cpu.b = gb->cpu.c & 0xf0;
	gb->cpu.a = JOYP_GET_NONE;
	gb->cpu.f = static_cast<uint8_t>(FLAG_H | (input.pressed() ? 0 : FLAG_Z)); // and c
}

// a and f are popped by pop_wram (the WRAM bank it read, the entry's flags)
PORT_EX(ProcessDPadRepeat, 0, 0)
{
	uint8_t wram_bank = wl3::Memory(gb)[rWBK];
	if (uint8_t added = process_dpad_repeat(gb))
		gb->cpu.b = added;
	SET_HL(gb, wDPadRepeatCounter);
	gb->cpu.a = wram_bank;
}

PORT_EX(EnableDoubleSpeed, 0, 0)
{
	uint8_t carry = gb->cpu.f & FLAG_C;
	uint8_t spd = wl3::Memory(gb)[rSPD];
	uint8_t ie = wl3::Memory(gb)[rIE];
	if (!enable_double_speed(gb)) {
		gb->cpu.a = spd;
		gb->cpu.f = static_cast<uint8_t>(carry | FLAG_H); // bit 7, set
		return;
	}
	gb->cpu.a = ie; // pop af: with the flags of bit 7 (clear)
	gb->cpu.f = static_cast<uint8_t>(carry | FLAG_Z | FLAG_H);
}

PORT_EX(InitHRAMCallFunc, 0, 0)
{
	init_hram_call_func(gb);
	SET_HL(gb, HCALL_FUNC + HCALL_FUNC_SIZE);
	SET_DE(gb, hCallFunc + HCALL_FUNC_SIZE);
	gb->cpu.a = wl3::Memory(gb)[hCallFunc + HCALL_FUNC_SIZE - 1];
	gb->cpu.b = 0;
	gb->cpu.f = static_cast<uint8_t>((gb->cpu.f & FLAG_C) | FLAG_Z | FLAG_N);
}

// then on to Init
PORT_EX(ClearSaveData, HOOK_MANUAL_RET, 0)
{
	clear_save_data(gb);
	gb->cpu.a = 0;
	SET_HL(gb, s0ac00 + 8);
	gb->cpu.b = 0;
	gb->cpu.f = FLAG_Z | FLAG_N; // the last fill's dec b, after xor a
	gb->cpu.pc = ADDR_Init;
}

// returns nz if every level's Musical Coin flag is set; b and c are the
// loops' counts where it stopped
PORT_EX(CheckHasAllMusicalCoinFlags, 0, 0)
{
	CoinFlagCheck check = check_musical_coin_flags(gb);
	if (check.byte < 3) {
		gb->cpu.b = static_cast<uint8_t>(8 - check.bit);
		gb->cpu.c = static_cast<uint8_t>(3 - check.byte);
		SET_HL(gb, static_cast<uint16_t>(wMusicalCoinFlags + check.byte + 1));
	} else {
		gb->cpu.b = 0;
		gb->cpu.c = 0;
		SET_HL(gb, wMusicalCoinFlags + 3);
	}
	gb->cpu.a = check.all ? TRUE : FALSE;
	gb->cpu.f = check.all ? FLAG_C : FLAG_Z; // the last rrca's carry, or xor a
}

PORT_EX(WaitNextHBlank, 0, 0)
{
	wait_next_hblank(gb);
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z | FLAG_H; // and STAT_MODE
}

PORT_EX(InitLCD, 0, 0)
{
	init_lcd(gb);
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z; // xor a
	SET_HL(gb, rSTAT);
}

// the CopyHLToDE's registers
static void vblank_func_regs(GB *gb, uint16_t func, uint8_t size)
{
	SET_HL(gb, static_cast<uint16_t>(func + size));
	SET_DE(gb, static_cast<uint16_t>(wVBlankFunc + size));
	gb->cpu.a = wl3::Memory(gb)[static_cast<uint16_t>(func + size - 1)];
	gb->cpu.b = 0;
	gb->cpu.f = static_cast<uint8_t>((gb->cpu.f & FLAG_C) | FLAG_Z | FLAG_N);
}

PORT_EX(VBlank_Ret, 0, 0)
{
	VBLANK_NOTHING.install(gb);
	vblank_func_regs(gb, ADDR_VBlank_Ret__Func, 0x01);
}

PORT_EX(VBlank_TimeAttackDescription, 0, 0)
{
	VBLANK_SCREEN.install(gb);
	vblank_func_regs(gb, ADDR_VBlank_TimeAttackDescription__Func, 0x10);
}

// hl is left on the ID's high byte, de the table offset. After a bank
// push, a and f are popped: the bank it came from, and the flags of the
// transformation's index (z) or of the and a that found none (z, h).
PORT_EX(UpdateLevelMusic, 0, 0)
{
	wl3::Memory mem(gb);
	uint8_t bank = wl3::state::Game(gb).rom_bank();
	LevelMusic music = level_music(gb);
	update_level_music(gb);
	SET_HL(gb, static_cast<uint16_t>(music.id + 1));
	gb->cpu.d = music.carry;
	gb->cpu.e = music.index;
	if (!music.banked) {
		gb->cpu.a = mem[static_cast<uint16_t>(music.id + 1)];
		// add hl, de: z kept from add a, h and c from the 16-bit add
		uint8_t f = static_cast<uint8_t>(music.index ? 0 : FLAG_Z);
		if ((BOSS_MUSIC_IDS & 0x0fff) + music.index > 0x0fff)
			f |= FLAG_H;
		if (BOSS_MUSIC_IDS + music.index > 0xffff)
			f |= FLAG_C;
		gb->cpu.f = f;
		return;
	}
	gb->cpu.a = bank;
	gb->cpu.f = music.by_transformation ? FLAG_Z : FLAG_Z | FLAG_H;
}

PORT_EX(InitGameState, 0, 0)
{
	init_game_state(gb);
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z; // xor a
}

PORT_EX(SetPerfectState, 0, 0)
{
	set_perfect_state(gb);
	SET_HL(gb, wState);
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z; // xor a
}

// a and f from the last check (or SetPerfectState's)
PORT_EX(SaveGameOrEnterPerfectScreen, 0, 0)
{
	wl3::Memory mem(gb);
	SaveReason reason = save_reason(gb);
	uint8_t carry = gb->cpu.f & FLAG_C;
	uint8_t transition = wl3::state::Game(gb).transition_param();
	uint8_t treasures = wl3::state::Progress(gb).num_collected_treasures().hi();
	save_game_or_enter_perfect_screen(gb);
	if (reason == SaveReason::PERFECT) {
		SET_HL(gb, wState);
		gb->cpu.a = 0;
		gb->cpu.f = FLAG_Z; // xor a
		return;
	}
	gb->cpu.a = SST_PAUSE_18;
	switch (reason) {
	case SaveReason::TIME_ATTACK:
		gb->cpu.f = static_cast<uint8_t>(carry | FLAG_H); // bit, set
		break;
	case SaveReason::TRANSITION: // the cp that matched
		gb->cpu.f = flags::cp(transition, transition);
		break;
	case SaveReason::NOT_CLEARED:
		gb->cpu.f = FLAG_Z | FLAG_H; // and
		break;
	default: // dec, not to 0 (the and before it cleared carry)
		gb->cpu.f = flags::dec(0, treasures);
		break;
	}
}
