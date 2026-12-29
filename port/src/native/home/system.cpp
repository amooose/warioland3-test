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

// The boss's while he's fought, then the transformation's if it has one,
// then the level's.
//
// The original doesn't switch back from the transformations' bank after one
// without music, and reads the level's from there.
void update_level_music(GB *gb)
{
	const state::Bosses bosses(gb);
	const state::Wario wario(gb);
	const state::Sound sound(gb);
	auto play = [&](const auto &id) {
		sound.music().lo() = id[0];
		sound.music().hi() = id[1];
	};

	if (const uint8_t boss = bosses.boss_state()) {
		const Memory home(gb); // (its table isn't in a bank)
		const uint16_t at = static_cast<uint16_t>(BOSS_MUSIC_IDS + static_cast<uint8_t>((boss - 1) * 2));
		sound.music().lo() = home[at];
		sound.music().hi() = home[static_cast<uint16_t>(at + 1)];
		return;
	}
	uint8_t bank = rom::LEVEL_MUSIC.bank;
	if (const uint8_t transformation = wario.transformation()) {
		bank = rom::TRANSFORMATION_MUSIC_I_DS.bank;
		const RomPtr id = rom::TRANSFORMATION_MUSIC_I_DS.at(gb) + static_cast<uint8_t>((transformation & 0x1f) * 2);
		if (id[0] != 0xff)
			return play(id);
	}
	play(RomPtr(gb, bank, static_cast<uint16_t>(rom::LEVEL_MUSIC.addr + state::Progress(gb).level() * 2)));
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
