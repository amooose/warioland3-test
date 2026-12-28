// The game (src/home/start.asm): what a boot or a reset sets up, then a
// frame after the other.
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
	void boot(); // InitWithoutDemoPowerUpReset, up to the first frame

	bool frame(); // a frame's logic; false to restart the game
	void end_of_frame(); // once the V-Blank function ran
	void play_requested_sounds();

private:
	void wait_for_vblank();
	void take_interrupt(int which);
	bool restart_pressed() const
	{
		constexpr uint8_t ALL_FOUR = PAD_A | PAD_B | PAD_SELECT | PAD_START;
		return !mem_.reset_disabled() && (mem_.joypad_down() & PAD_BUTTONS) == ALL_FOUR;
	}

	void clear_memory();
	void set_up_interrupts();
	void copy_ram_routines();

	GB *gb_;
	Memory mem_;
	Routines routines_;
};

// ---- A frame ----

void Game::run()
{
	for (;;) {
		try {
			for (;;) {
				// (a saved state is taken, and goes on from, here)
				gb_->cpu.pc = ADDR_InitWithoutDemoPowerUpReset__GameLoop;
				gb_->cpu.halted = false;
				if (gb_->loop_cb)
					gb_->loop_cb(gb_);
				if (!frame())
					throw Restart{false};
				wait_for_vblank();
				end_of_frame();
			}
		} catch (const Restart &restart) {
			gb_->call_depth = 0;
			if (!restart.next_demo)
				mem_.demo_power_up() = 0;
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
	// as it would have. (Not under test, where time is frozen.)
	if (!gb_->test.active)
		while (mem_[rLY] >= LY_VBLANK)
			idle(gb_, 32);

	if (mem_.room_animated_tiles_enabled())
		routines_.in_bank(BANK_UpdateRoomAnimatedTiles, ADDR_UpdateRoomAnimatedTiles,
			[&] { level::update_room_animated_tiles(gb_); });
	if (mem_.room_animated_pals_enabled())
		update_room_animated_pals(gb_);

	mem_.enable_vblank_func() = TRUE;
	return true;
}

void Game::wait_for_vblank()
{
	while (!mem_.vblank_func_executed()) {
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
	++mem_.global_counter();
	mem_.enable_vblank_func() = FALSE;
	mem_.vblank_func_executed() = FALSE;
	play_requested_sounds();
}

// The sound effect and the music asked for this frame ($ff: silence), then
// the audio engine's step
void Game::play_requested_sounds()
{
	if (mem_.sound_muted())
		return;
	auto take = [](Big16 &requested) {
		const uint16_t id = requested;
		if (id)
			requested = 0;
		return id;
	};
	const uint16_t sfx = take(mem_.sfx());
	if (sfx >> 8 == 0xff)
		audio::play_sfx(gb_, SOUND_OFF);
	else if (sfx)
		audio::play_sfx(gb_, sfx);
	const uint16_t music = take(mem_.music());
	if (music >> 8 == 0xff)
		audio::play_new_music(gb_, SOUND_OFF);
	else if (music)
		audio::play_new_music_set_noise(gb_, music);
	audio::update(gb_);
}

// ---- A boot or a reset ----

void Game::boot()
{
	gb_->cpu.ime = false; // di
	gb_->cpu.ime_delay = 0;
	clear_memory();
	set_up_interrupts();
	mem_[rRAMG] = RAMG_SRAM_ENABLE;
	routines_.in_bank(BANK_ValidateSaveData, ADDR_ValidateSaveData, [&] { pause::validate_save_data(gb_); });
	gb_->cpu.ime = true; // ei

	if (!mem_.cgb()) {
		mem_.state() = ST_GB_INCOMPATIBLE;
		mem_.sub_state() = 0;
	} else {
		init_game_state(gb_);
	}
	mem_.joypad_pressed() = 0;
	apply_bg_pals(gb_, ADDR_PalsWhite);
	mem_[rLCDC] = LCDC_ON;

	const WithoutInterrupts critical(gb_);
	audio::init(gb_);
}

void Game::clear_memory()
{
	// the stack
	gb_->cpu.sp = wStackTop - 1;
	for (int i = 0; i < 0x100; i++)
		mem_[static_cast<uint16_t>(wStackTop - 1 - i)] = 0;
	mem_[rVBK] = 0;
	map_wram(gb_, 0);
	mem_[rRP] = 0;

	mem_[rLCDC] = LCDC_ON;
	while (mem_[rLY] != LY_VBLANK + 4)
		idle(gb_, 32);
	mem_[rLCDC] = LCDC_BG_ON | LCDC_OBJ_ON;
	clear_vram(gb_);
	enable_double_speed(gb_);
	if (mem_.cgb()) {
		mem_[rVBK] = 0;
		map_wram(gb_, 0);
		mem_[rRP] = 0;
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
	mem_[rROMB1 + 0x100] = 0;
	mem_.sram_bank() = 0;
	mem_[rRAMB + 0x100] = 0;
}

void Game::set_up_interrupts()
{
	mem_[rIF] = 0;
	mem_[rIE] = 0;
	mem_[rSCY] = 0;
	mem_[rSCX] = 0;
	mem_[rSTAT] = 0;
	copy_ram_routines();
	VBLANK_NOTHING.install(gb_);
	init_hram_call_func(gb_);
	mem_[rIF] = 0;
	mem_[rIE] = IE_VBLANK;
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
	if (!gb->test.active)
		throw Restart{next_demo};
	gb->test.unrealistic = true;
	gb->test.crashed = true;
}

} // namespace

void reset(GB *gb) { restart(gb, false); }
void debug_reset(GB *gb) { restart(gb, false); }
void reset_after_demo(GB *gb) { restart(gb, true); }

void play(GB *gb) { Game(gb).run(); }

// a: what the boot ROM left, BOOTUP_A_CGB on a Game Boy Color
void start(GB *gb)
{
	Memory mem(gb);
	mem.cgb() = gb->cpu.a == BOOTUP_A_CGB ? TRUE : FALSE;
	mem.unused_fffd() = 0;
	mem.demo_power_up() = 0;
	Game(gb).boot();
}

} // namespace wl3::home

using wl3::home::Game;

// The loop's parts as the CPU runs them, one per dispatch: in play only to
// get from where a save state was taken to .GameLoop, where the native loop
// takes over, and checked against the asm by the difftest. (No register is
// live at .GameLoop or after the halt.)
namespace {

constexpr uint16_t GAME_LOOP = ADDR_InitWithoutDemoPowerUpReset__GameLoop;
constexpr uint16_t GAME_LOOP_HALT = ADDR_InitWithoutDemoPowerUpReset__after_halt - 1;
constexpr uint16_t WAIT_VBLANK_EXEC = ADDR_InitWithoutDemoPowerUpReset__wait_vblank_exec;

} // namespace

PORT_LOCAL_EX(InitWithoutDemoPowerUpReset, GameLoop, HOOK_MANUAL_RET, ALL_REGISTERS)
{
	if (!gb->test.active)
		wl3::home::play(gb);
	if (!Game(gb).frame()) {
		JUMP_TO(ADDR_Init);
		return;
	}
	gb->cpu.halted = true;
	JUMP_TO(GAME_LOOP_HALT + 1);
}
PORT_LOCAL_EX(InitWithoutDemoPowerUpReset, after_halt, HOOK_MANUAL_RET, ALL_REGISTERS) { JUMP_TO(WAIT_VBLANK_EXEC); }
PORT_LOCAL_EX(InitWithoutDemoPowerUpReset, wait_vblank_exec, HOOK_MANUAL_RET, ALL_REGISTERS)
{
	if (!wl3::Memory(gb).vblank_func_executed()) {
		// not yet: back here, with interrupts serviced in between
		JUMP_TO(WAIT_VBLANK_EXEC);
		return;
	}
	Game(gb).end_of_frame();
	JUMP_TO(GAME_LOOP);
}

PORT_EX(DebugReset, HOOK_MANUAL_RET, 0) { JUMP_TO(ADDR_Init); }
PORT_EX(Start, HOOK_MANUAL_RET, ALL_REGISTERS)
{
	wl3::home::start(gb);
	JUMP_TO(GAME_LOOP);
}
PORT_EX(Init, HOOK_MANUAL_RET, ALL_REGISTERS)
{
	wl3::Memory(gb).demo_power_up() = 0; // the first demo again
	JUMP_TO(ADDR_InitWithoutDemoPowerUpReset);
}
PORT_EX(InitWithoutDemoPowerUpReset, HOOK_MANUAL_RET, ALL_REGISTERS)
{
	Game(gb).boot();
	JUMP_TO(GAME_LOOP);
}

PORT_EX(HandleSound, 0, ALL_REGISTERS) { Game(gb).play_requested_sounds(); }

// unreferenced
PORT_EX(UnreferencedMuteSound, 0, ALL_REGISTERS)
{
	wl3::Memory mem(gb);
	if (mem.sound_muted())
		return;
	mem.sfx() = 0;
	wl3::audio::turn_music_off(gb);
	wl3::audio::turn_off_sfx(gb, SOUND_OFF);
	wl3::audio::update(gb);
	mem.sound_muted() = TRUE;
}

// unreferenced
PORT_EX(UnreferencedUnmuteSound, 0, ALL_REGISTERS)
{
	wl3::Memory mem(gb);
	if (!mem.sound_muted())
		return;
	mem.sound_muted() = 0;
	mem.sfx() = 0;
	wl3::audio::play_new_music_set_noise(gb, mem.music_id_backup());
}
