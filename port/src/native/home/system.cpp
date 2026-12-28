// Home's input and system routines; see system.hpp.
#include "system.hpp"

#include "memory.hpp"
#include "vblank_routines.hpp"

#include <initializer_list>

namespace wl3::home {

namespace {

constexpr uint16_t HCALL_FUNC = ADDR_InitHRAMCallFunc__Func;
constexpr uint8_t HCALL_FUNC_SIZE = 0x17; // .end - .Func
constexpr uint16_t BOSS_MUSIC_IDS = ADDR_UpdateLevelMusic__BossMusicIDs;

} // namespace

void update_joypad(GB *gb)
{
	Memory mem(gb);
	mem[rJOYP] = JOYP_GET_CTRL_PAD;
	uint8_t dpad = static_cast<uint8_t>(~mem[rJOYP] & 0x0f);
	mem[rJOYP] = JOYP_GET_BUTTONS;
	uint8_t buttons = static_cast<uint8_t>(~mem[rJOYP] & 0x0f);
	uint8_t down = static_cast<uint8_t>(dpad << 4 | buttons);
	mem.joypad_pressed() = static_cast<uint8_t>((mem.joypad_down() ^ down) & down);
	mem.joypad_down() = down;
	mem[rJOYP] = JOYP_GET_NONE;
}

uint8_t process_dpad_repeat(GB *gb)
{
	Memory mem(gb);
	WramBank mapped(gb, BANK_wDPadRepeatCounter);
	uint8_t &counter = mem.d_pad_repeat_counter();
	uint8_t added = 0;
	uint8_t down = mem.joypad_down() & PAD_CTRL_PAD;
	if (!counter || (mem.joypad_pressed() & PAD_CTRL_PAD) || !down) {
		counter = 0x10; // a new press: the first repeat's delay
	} else if (!--counter) {
		mem.joypad_pressed() = static_cast<uint8_t>(mem.joypad_pressed() | down);
		added = down;
		counter = 0x08;
	}
	return added;
}

bool enable_double_speed(GB *gb)
{
	Memory mem(gb);
	if (mem[rSPD] & 0x80)
		return false;
	mem[rSPD] = SPD_PREPARE;
	uint8_t ie = mem[rIE];
	mem[rIE] = 0;
	mem[rJOYP] = JOYP_GET_NONE;
	// stop: with the switch armed, it changes the CPU speed
	if (gb->cpu.speed_switch_armed) {
		gb->cpu.double_speed = !gb->cpu.double_speed;
		gb->cpu.speed_switch_armed = false;
	}
	gb->div_counter = 0;
	while (!(mem[rSPD] & 0x80)) {
	}
	mem[rJOYP] = 0;
	mem[rIF] = 0;
	mem[rIE] = ie;
	return true;
}

void init_hram_call_func(GB *gb)
{
	copy(gb, HCALL_FUNC, &GameState(gb).call_func(), HCALL_FUNC_SIZE);
}

void clear_save_data(GB *gb)
{
	for (uint16_t vals : {sCheckVals, sBackupCheckVals, s0a000, s0a800, s0a400, s0ac00})
		fill(gb, vals, 0, 8);
	Memory(gb).unused_fffd() = 0;
}

void wait_next_hblank(GB *gb)
{
	Memory mem(gb);
	while (!(mem[rSTAT] & STAT_MODE))
		idle(gb, 32);
	while (mem[rSTAT] & STAT_MODE)
		idle(gb, 32);
}

void init_lcd(GB *gb)
{
	Memory mem(gb);
	mem.lcd_func() = 0xd9; // reti
	mem[rIF] = 0;
	mem[rIE] = static_cast<uint8_t>(mem[rIE] & ~(1 << B_IE_STAT));
	mem[rSTAT] = static_cast<uint8_t>(mem[rSTAT] & ~(1 << B_STAT_LYC));
}

namespace {

// The music UpdateLevelMusic picks: its ID, little-endian at id, and how
// it got there (for the hook's registers).
struct LevelMusic {
	uint16_t id;
	bool banked;            // read with the ROM bank pushed and switched
	bool by_transformation; // pushed for the transformation's look-up
	uint8_t index;          // e: the table offset
	bool carry;             // d: its carry
};

LevelMusic level_music(GB *gb)
{
	Memory mem(gb);
	if (uint8_t boss = mem.boss_state()) {
		uint8_t index = static_cast<uint8_t>((boss - 1) * 2);
		return {static_cast<uint16_t>(BOSS_MUSIC_IDS + index), false, false, index, false};
	}
	bool transformed = mem.transformation() != 0;
	if (transformed) {
		uint8_t index = static_cast<uint8_t>((mem.transformation() & 0x1f) * 2);
		uint16_t id = static_cast<uint16_t>(ADDR_TransformationMusicIDs + index);
		uint8_t bank = mem.rom_bank();
		bankswitch(gb, BANK_TransformationMusicIDs, ADDR_UpdateLevelMusic);
		bool has_music = RomPtr(gb, BANK_TransformationMusicIDs, id)[0] != 0xff;
		bankswitch(gb, bank, ADDR_UpdateLevelMusic);
		if (has_music)
			return {id, true, true, index, false};
	}
	unsigned twice = mem.level() * 2u;
	return {static_cast<uint16_t>(ADDR_LevelMusic + twice), true, transformed, static_cast<uint8_t>(twice),
		twice > 0xff};
}

} // namespace

// LevelMusic is read in TransformationMusicIDs' bank after a
// transformation without music (the asm doesn't switch again).
void update_level_music(GB *gb)
{
	Memory mem(gb);
	LevelMusic music = level_music(gb);
	uint8_t bank = mem.rom_bank();
	if (music.banked)
		bankswitch(gb, music.by_transformation ? BANK_TransformationMusicIDs : BANK_LevelMusic,
			ADDR_UpdateLevelMusic);
	// the bank switched to (or, for a boss's, home's table, as mapped)
	Memory ids = Memory::in(gb, music.banked ? (music.by_transformation ? BANK_TransformationMusicIDs : BANK_LevelMusic) : -1);
	mem.music().lo() = ids[music.id];
	mem.music().hi() = ids[static_cast<uint16_t>(music.id + 1)];
	if (music.banked)
		bankswitch(gb, bank, ADDR_UpdateLevelMusic);
}

void init_game_state(GB *gb)
{
	Memory mem(gb);
	mem.state() = ST_TITLE;
	mem.sub_state() = 0;
}

void set_perfect_state(GB *gb)
{
	Memory mem(gb);
	mem.state() = ST_PERFECT;
	mem.sub_state() = 0;
}

namespace {

// Why SaveGameOrEnterPerfectScreen goes to the save (the check that said
// so, for its flags), or PERFECT
enum class SaveReason { PERFECT, TIME_ATTACK, TRANSITION, NOT_CLEARED, TREASURES };

SaveReason save_reason(Memory mem)
{
	if (mem.game_mode_flags() & (1 << MODE_TIME_ATTACK_F))
		return SaveReason::TIME_ATTACK;
	uint8_t transition = mem.transition_param();
	if (transition == TRANSITION_EPILOGUE_NOT_PERFECT || transition == TRANSITION_EPILOGUE_PERFECT
		|| transition == TRANSITION_GAME_OVER)
		return SaveReason::TRANSITION;
	if (!(mem.game_mode_flags() & MODE_GAME_CLEARED))
		return SaveReason::NOT_CLEARED;
	return mem.num_collected_treasures().hi() == 1 ? SaveReason::PERFECT : SaveReason::TREASURES;
}

} // namespace

void save_game_or_enter_perfect_screen(GB *gb)
{
	Memory mem(gb);
	if (save_reason(mem) == SaveReason::PERFECT) {
		set_perfect_state(gb);
		return;
	}
	mem.pending_sub_state() = mem.sub_state();
	mem.state() = ST_PAUSE_MENU;
	mem.sub_state() = SST_PAUSE_18;
}

namespace {

// Where CheckHasAllMusicalCoinFlags stops: the first flag clear, in byte
// `byte` at bit `bit` (byte 3, bit 0, the last), or none
struct CoinFlagCheck {
	bool all;
	int byte, bit;
};

CoinFlagCheck check_musical_coin_flags(GB *gb)
{
	Memory mem(gb);
	for (int byte = 0; byte < 3; byte++)
		for (int bit = 0; bit < 8; bit++)
			if (!(mem.musical_coin_flags(byte) >> bit & 1))
				return {false, byte, bit};
	return {(mem.musical_coin_flags(3) & 1) != 0, 3, 0};
}

} // namespace

bool has_all_musical_coin_flags(GB *gb)
{
	return check_musical_coin_flags(gb).all;
}

} // namespace wl3::home
