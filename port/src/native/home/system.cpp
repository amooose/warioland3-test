// Home's input and system routines; see system.hpp.
#include "../platform/machine.hpp"
#include "system.hpp"

#include "memory.hpp"
#include "vblank_routines.hpp"
#include "../data/named.hpp"
#include "../data/home/system.hpp"

#include <initializer_list>

namespace wl3::home {

namespace {

constexpr uint8_t HCALL_FUNC_SIZE = 0x17; // .end - .Func

} // namespace

void update_joypad(GB *gb)
{
	const state::Input input(gb);
	const uint8_t down = Machine(gb).read_buttons();
	input.pressed() = static_cast<uint8_t>((input.down() ^ down) & down);
	input.down() = down;
}

uint8_t process_dpad_repeat(GB *gb)
{
	const state::Input input(gb);
	uint8_t &counter = input.d_pad_repeat_counter();
	uint8_t added = 0;
	uint8_t down = input.down() & PAD_CTRL_PAD;
	if (!counter || (input.pressed() & PAD_CTRL_PAD) || !down) {
		counter = 0x10; // a new press: the first repeat's delay
	} else if (!--counter) {
		input.pressed() = static_cast<uint8_t>(input.pressed() | down);
		added = down;
		counter = 0x08;
	}
	return added;
}

bool enable_double_speed(GB *gb) { return Machine(gb).double_speed(); }

void init_hram_call_func(GB *gb)
{
	copy(gb, HCALL_FUNC, &state::VBlank(gb).call_func(), HCALL_FUNC_SIZE);
}

void clear_save_data(GB *gb)
{
	for (uint16_t vals : {sCheckVals, sBackupCheckVals, s0a000, s0a800, s0a400, s0ac00})
		fill(gb, vals, 0, 8);
	state::Game(gb).unused_fffd() = 0;
}

void wait_next_hblank(GB *gb) { Machine(gb).wait_next_hblank(); }

void init_lcd(GB *gb)
{
	state::VBlank(gb).lcd_func() = 0xd9; // reti
	Machine(gb).drop_line_interrupts();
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
	const state::Bosses bosses(gb);
	const state::Wario wario(gb);
	const state::Progress progress(gb);
	if (uint8_t boss = bosses.boss_state()) {
		uint8_t index = static_cast<uint8_t>((boss - 1) * 2);
		return {static_cast<uint16_t>(BOSS_MUSIC_IDS + index), false, false, index, false};
	}
	bool transformed = wario.transformation() != 0;
	if (transformed) {
		uint8_t index = static_cast<uint8_t>((wario.transformation() & 0x1f) * 2);
		uint16_t id = static_cast<uint16_t>(rom::TRANSFORMATION_MUSIC_I_DS.addr + index);
		if (RomPtr(gb, rom::TRANSFORMATION_MUSIC_I_DS.bank, id)[0] != 0xff)
			return {id, true, true, index, false};
	}
	unsigned twice = progress.level() * 2u;
	return {static_cast<uint16_t>(rom::LEVEL_MUSIC.addr + twice), true, transformed, static_cast<uint8_t>(twice),
		twice > 0xff};
}

} // namespace

// LevelMusic is read in TransformationMusicIDs' bank after a
// transformation without music (the original doesn't switch again).
void update_level_music(GB *gb)
{
	const state::Sound sound(gb);
	LevelMusic music = level_music(gb);
	// the bank switched to (or, for a boss's, home's table, as mapped)
	Memory ids = Memory::in(gb, music.banked ? (music.by_transformation ? rom::TRANSFORMATION_MUSIC_I_DS.bank : rom::LEVEL_MUSIC.bank) : -1);
	sound.music().lo() = ids[music.id];
	sound.music().hi() = ids[static_cast<uint16_t>(music.id + 1)];
}

void init_game_state(GB *gb)
{
	const state::Game game(gb);
	game.state() = ST_TITLE;
	game.sub_state() = 0;
}

void set_perfect_state(GB *gb)
{
	const state::Game game(gb);
	game.state() = ST_PERFECT;
	game.sub_state() = 0;
}

namespace {

// Why SaveGameOrEnterPerfectScreen goes to the save (the check that said
// so, for its flags), or PERFECT
enum class SaveReason { PERFECT, TIME_ATTACK, TRANSITION, NOT_CLEARED, TREASURES };

SaveReason save_reason(GB *gb)
{
	const state::Progress progress(gb);
	if (progress.game_mode_flags() & (1 << MODE_TIME_ATTACK_F))
		return SaveReason::TIME_ATTACK;
	uint8_t transition = state::Game(gb).transition_param();
	if (transition == TRANSITION_EPILOGUE_NOT_PERFECT || transition == TRANSITION_EPILOGUE_PERFECT
		|| transition == TRANSITION_GAME_OVER)
		return SaveReason::TRANSITION;
	if (!(progress.game_mode_flags() & MODE_GAME_CLEARED))
		return SaveReason::NOT_CLEARED;
	return progress.num_collected_treasures().hi() == 1 ? SaveReason::PERFECT : SaveReason::TREASURES;
}

} // namespace

void save_game_or_enter_perfect_screen(GB *gb)
{
	const state::Game game(gb);
	if (save_reason(gb) == SaveReason::PERFECT) {
		set_perfect_state(gb);
		return;
	}
	game.pending_sub_state() = game.sub_state();
	game.state() = ST_PAUSE_MENU;
	game.sub_state() = SST_PAUSE_18;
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
	const state::Progress progress(gb);
	for (int byte = 0; byte < 3; byte++)
		for (int bit = 0; bit < 8; bit++)
			if (!(progress.musical_coin_flags(byte) >> bit & 1))
				return {false, byte, bit};
	return {(progress.musical_coin_flags(3) & 1) != 0, 3, 0};
}

} // namespace

bool has_all_musical_coin_flags(GB *gb)
{
	return check_musical_coin_flags(gb).all;
}

} // namespace wl3::home
