// home/room_transition (src/home/room_transition.asm) as plain C++. The
// callers are the Wario states (C++), which read no register after it.
#include "../level/bg_map.hpp"
#include "../native.hpp"
#include "../routines.hpp"
#include "wario.hpp"


namespace wl3::home {

void trigger_room_transition(GB *gb)
{
	Memory mem(gb);
	zero(mem.grab_state(), mem.room_pal_cycle_duration(), mem.room_animated_pals_enabled(), mem.water_current(),
		mem.last_water_current(), mem.cur_water_current(), mem.boss_state(), mem.is_boss_battle());
	mem.is_intangible() = TRUE;

	uint8_t param = mem.room_transition_param();
	if (param >> ROOMTRANSITIONF_DELAY_F & 1)
		return; // delayed, don't transition for now
	if (param >> ROOMTRANSITIONF_DOOR_F & 1) {
		mem.sub_state() = static_cast<uint8_t>(mem.sub_state() + 1);
		uint16_t ptr = 0;
		Routines(gb).in_bank(BANK_GetWarioBGPtr, ADDR_GetWarioBGPtr, [&] { ptr = level::wario_bg_ptr(gb); });
		uint8_t wbk = mem[rWBK]; // push_wram $03
		mem[rWBK] = 0x03;
		mem.wario_tile_bg_ptr() = ptr;
		mem[rWBK] = wbk;
		return;
	}
	mem.sub_state() = static_cast<uint8_t>(mem.sub_state() + 2);
	mem.music().hi() = 0xff; // stop_music
	mem.music().lo() = 0x00;
	mem.sfx().hi() = 0xff; // stop_sfx
	mem.sfx().lo() = 0x00;
}

} // namespace wl3::home

PORT_EX(TriggerRoomTransition, 0, ALL_REGISTERS) { wl3::home::trigger_room_transition(gb); }
