// The game (src/home/start.asm): what a boot or a reset sets up, then a
// frame after the other.
#include "../platform/machine.hpp"
#include "../../game.h"
#include "../audio/audio.hpp"
#include "../engine/main_state_table.hpp"
#include "../level/frame.hpp"
#include "../pause/pause.hpp"
#include "../routines.hpp"
#include "memory.hpp"
#include "system.hpp"
#include "vblank_routines.hpp"

namespace wl3::home {

namespace {

// Thrown to restart the game from wherever it is
struct Restart {
	bool next_demo; // the demo of the next power-up shows, not the first's
};

class Game {
public:
	explicit Game(GB *gb) : gb_(gb), mem_(gb), routines_(gb) {}

	[[noreturn]] void run(); // from the top of a frame on
	void power_on();
	void boot(); // InitWithoutDemoPowerUpReset, up to the first frame

	bool resume();
	bool frame(); // a frame's logic; false to restart the game
	void end_of_frame(); // once the V-Blank function ran
	void play_requested_sounds();

private:
	void wait_for_vblank();
	void take_interrupt(int which);
	bool restart_pressed() const
	{
		constexpr uint8_t ALL_FOUR = PAD_A | PAD_B | PAD_SELECT | PAD_START;
		return !game_.reset_disabled() && (input_.down() & PAD_BUTTONS) == ALL_FOUR;
	}

	void clear_memory();
	void set_up_interrupts();
	void copy_ram_routines();

	GB *gb_;
	Memory mem_;
	state::ActionHelp action_help_{gb_};
	state::Animation animation_{gb_};
	state::Game game_{gb_};
	state::Input input_{gb_};
	state::Sound sound_{gb_};
	state::VBlank vblank_{gb_};
	Machine machine_{gb_};
	Display display_{gb_};
	Routines routines_;
};

// ---- Where a machine's state is ----

// The original's place in its code tells: power-on, the top of its loop, or
// the wait for the V-Blank at the end of it
constexpr uint16_t POWER_ON = ADDR_EntryPoint;
constexpr uint16_t TOP_OF_LOOP = ADDR_InitWithoutDemoPowerUpReset__GameLoop;
constexpr uint16_t WAIT = ADDR_InitWithoutDemoPowerUpReset__after_halt - 1; // its halt
constexpr uint16_t WAIT_END = ADDR_InitWithoutDemoPowerUpReset__wait_vblank_exec + 6; // and loop

bool waiting_for_vblank(const GB *gb) { return gb->cpu.pc >= WAIT && gb->cpu.pc < WAIT_END; }

// ---- A frame ----

// Goes on from the machine's state; whether it's a wait for the V-Blank
bool Game::resume()
{
	if (gb_->cpu.pc == POWER_ON)
		power_on();
	gb_->cpu.halted = false;
	return waiting_for_vblank(gb_);
}

void Game::run()
{
	bool resumed = false, waiting = false;
	for (;;) {
		try {
			if (!resumed) {
				resumed = true;
				waiting = resume();
			}
			for (;; waiting = false) {
				if (!waiting) {
					gb_->cpu.pc = TOP_OF_LOOP; // for a state saved here
					if (gb_->loop_cb) {
						gb_->loop_cb(gb_);
						waiting = resume(); // from one loaded
					}
				}
				if (!waiting && !frame())
					throw Restart{false};
				wait_for_vblank();
				end_of_frame();
			}
		} catch (const Restart &restart) {
			if (!restart.next_demo)
				action_help_.demo_power_up() = 0;
			waiting = false;
			boot();
		}
	}
}

bool Game::frame()
{
	update_joypad(gb_);
	if (restart_pressed()) {
		audio::turn_music_off(gb_);
		audio::turn_off_sfx(gb_, SOUND_OFF);
		audio::update(gb_);
		return false;
	}
	engine::run_main_state(gb_);

	// The game logic took most of the frame on the hardware, but native code
	// takes no time: without this, LY would still be in V-Blank here, and
	// UpdateRoomAnimatedTiles / UpdateRoomAnimatedPals, which only animate
	// when LY is well before V-Blank, would never animate. Let V-Blank end
	// as it would have.
	machine_.wait_for_vblank_end();

	if (animation_.animated_tiles_enabled())
		level::update_room_animated_tiles(gb_);
	if (animation_.animated_pals_enabled())
		update_room_animated_pals(gb_);

	vblank_.enable_vblank_func() = TRUE;
	return true;
}

void Game::wait_for_vblank()
{
	while (!vblank_.vblank_func_executed()) {
		const uint8_t pending = gb_->ie & gb_->io[0x0f] & 0x1f;
		if (pending && gb_->cpu.ime)
			take_interrupt(__builtin_ctz(pending));
		else
			idle(gb_, 4);
	}
}

// V-Blank's; the others do nothing
void Game::take_interrupt(int which)
{
	gb_->io[0x0f] = static_cast<uint8_t>(gb_->io[0x0f] & ~(1 << which));
	const WithoutInterrupts critical(gb_);
	idle(gb_, 20);
	if (which == 0)
		vblank_interrupt(gb_);
}

void Game::end_of_frame()
{
	++game_.global_counter();
	vblank_.enable_vblank_func() = FALSE;
	vblank_.vblank_func_executed() = FALSE;
	play_requested_sounds();
}

// The sound effect and the music asked for this frame ($ff: silence), then
// the audio engine's step
void Game::play_requested_sounds()
{
	if (sound_.sound_muted())
		return;
	auto take = [](Big16 &requested) {
		const uint16_t id = requested;
		if (id)
			requested = 0;
		return id;
	};
	const uint16_t sfx = take(sound_.sfx());
	if (sfx >> 8 == 0xff)
		audio::play_sfx(gb_, SOUND_OFF);
	else if (sfx)
		audio::play_sfx(gb_, sfx);
	const uint16_t music = take(sound_.music());
	if (music >> 8 == 0xff)
		audio::play_new_music(gb_, SOUND_OFF);
	else if (music)
		audio::play_new_music_set_noise(gb_, music);
	audio::update(gb_);
}

// ---- A boot or a reset ----

// a: what the boot ROM left, BOOTUP_A_CGB on a Game Boy Color
void Game::power_on()
{
	game_.cgb() = gb_->cpu.a == BOOTUP_A_CGB ? TRUE : FALSE;
	game_.unused_fffd() = 0;
	action_help_.demo_power_up() = 0;
	boot();
	gb_->cpu.pc = TOP_OF_LOOP;
}

void Game::boot()
{
	gb_->cpu.ime = false; // di
	gb_->cpu.ime_delay = 0;
	clear_memory();
	set_up_interrupts();
	machine_.enable_saved_memory();
	pause::validate_save_data(gb_);
	gb_->cpu.ime = true; // ei

	if (!game_.cgb()) {
		game_.state() = ST_GB_INCOMPATIBLE;
		game_.sub_state() = 0;
	} else {
		init_game_state(gb_);
	}
	input_.pressed() = 0;
	apply_bg_pals(gb_, ADDR_PalsWhite);
	display_.show(LCDC_ON);

	const WithoutInterrupts critical(gb_);
	audio::init(gb_);
}

void Game::clear_memory()
{
	// the stack
	gb_->cpu.sp = wStackTop - 1;
	for (int i = 0; i < 0x100; i++)
		mem_[static_cast<uint16_t>(wStackTop - 1 - i)] = 0;
	display_.use_vram(0);
	machine_.infrared_off();

	display_.show(LCDC_ON);
	while (display_.line() != LY_VBLANK + 4)
		idle(gb_, 32);
	display_.show(LCDC_BG_ON | LCDC_OBJ_ON);
	clear_vram(gb_);
	enable_double_speed(gb_);
	if (game_.cgb()) {
		display_.use_vram(0);
		machine_.infrared_off();
	}

	// all WRAM but the stack, the sprites, and HRAM but hDemoPowerUp,
	// hUnused_fffd and hCGB
	fill(gb_, 0xc000, 0, 0x0f00);
	clear_wram(gb_);
	fill(gb_, 0xfe00, 0, 0x100);
	fill(gb_, 0xff80, 0, hDemoPowerUp - 0xff80);

	fill_bg_map0(gb_, 0x7f);
	clear_bg_map1(gb_);

	// BANK("Main State Table"), which the game loop runs with: for real,
	// as play switches no banks after it, and a save state taken there
	// must also run on the asm
	gb_map_rom_bank(gb_, BANK_MainStateTable);
	machine_.clear_rom_bank_high();
	use_sram(gb_, 0);
}

void Game::set_up_interrupts()
{
	machine_.block_all();
	display_.set_scroll(0, 0);
	machine_.block_line_interrupts();
	copy_ram_routines();
	VBLANK_NOTHING.install(gb_);
	init_hram_call_func(gb_);
	machine_.allow_only_vblank();
	init_lcd(gb_);
}

// hTransferVirtualOAM: PushOAM.end - PushOAM bytes, and one more
void Game::copy_ram_routines()
{
	uint8_t at = static_cast<uint8_t>(hTransferVirtualOAM);
	for (uint16_t from = ADDR_PushOAM; from < ADDR_WriteAToHL_BCTimes + 1; from++)
		mem_[static_cast<uint16_t>(0xff00 | at++)] = mem_[from];
}

// Under test a reset isn't comparable: the original starts all over
void restart(GB *gb, bool next_demo)
{
	if (Machine(gb).can_restart())
		throw Restart{next_demo};
}

} // namespace

void reset(GB *gb) { restart(gb, false); }
void debug_reset(GB *gb) { restart(gb, false); }
void reset_after_demo(GB *gb) { restart(gb, true); }

} // namespace wl3::home

using namespace wl3::home;

bool game_can_play(const GB *gb)
{
	return gb->cpu.pc == POWER_ON || (gb->cpu.sp == wStackTop - 1 && (gb->cpu.pc == TOP_OF_LOOP || waiting_for_vblank(gb)));
}

void game_play(GB *gb) { Game(gb).run(); }
