// The tests' entry points into home/start.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/start.cpp"
#include "hook.hpp"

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
		{
		gb->call_depth = 0; // a reset may come from inside a call
		game_play(gb);
	}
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
	if (!wl3::state::VBlank(gb).vblank_func_executed()) {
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
	Game(gb).power_on();
	JUMP_TO(GAME_LOOP);
}
PORT_EX(Init, HOOK_MANUAL_RET, ALL_REGISTERS)
{
	wl3::state::ActionHelp(gb).demo_power_up() = 0; // the first demo again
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
	const wl3::state::Sound sound(gb);
	wl3::Memory mem(gb);
	if (sound.sound_muted())
		return;
	sound.sfx() = 0;
	wl3::audio::turn_music_off(gb);
	wl3::audio::turn_off_sfx(gb, SOUND_OFF);
	wl3::audio::update(gb);
	sound.sound_muted() = TRUE;
}

// unreferenced
PORT_EX(UnreferencedUnmuteSound, 0, ALL_REGISTERS)
{
	const wl3::state::Sound sound(gb);
	wl3::Memory mem(gb);
	if (!sound.sound_muted())
		return;
	sound.sound_muted() = 0;
	sound.sfx() = 0;
	wl3::audio::play_new_music_set_noise(gb, sound.music_id_backup());
}
