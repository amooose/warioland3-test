// home/room_transition (src/home/room_transition.asm) as plain C++. The
// callers are the Wario states (C++), which read no register after it.
#include "../level/bg_map.hpp"
#include "../native.hpp"
#include "../routines.hpp"
#include "wario.hpp"


namespace wl3::home {

void trigger_room_transition(GB *gb)
{
	const state::Wario wario(gb);
	const state::Animation animation(gb);
	const state::Blocks blocks(gb);
	const state::Bosses bosses(gb);
	const state::Room room(gb);
	const state::Game game(gb);
	const state::Sound sound(gb);
	zero(wario.grab_state(), animation.pal_cycle_duration(), animation.animated_pals_enabled(), blocks.water_current(),
		blocks.last_water_current(), blocks.cur_water_current(), bosses.boss_state(), room.is_boss_battle());
	wario.is_intangible() = TRUE;

	uint8_t param = room.transition_param();
	if (param >> ROOMTRANSITIONF_DELAY_F & 1)
		return; // delayed, don't transition for now
	if (param >> ROOMTRANSITIONF_DOOR_F & 1) {
		game.sub_state() = static_cast<uint8_t>(game.sub_state() + 1);
		const uint16_t ptr = level::wario_bg_ptr(gb);
		wario.tile_bg_ptr() = ptr;
		return;
	}
	game.sub_state() = static_cast<uint8_t>(game.sub_state() + 2);
	sound.music().hi() = 0xff; // stop_music
	sound.music().lo() = 0x00;
	sound.sfx().hi() = 0xff; // stop_sfx
	sound.sfx().lo() = 0x00;
}

} // namespace wl3::home
