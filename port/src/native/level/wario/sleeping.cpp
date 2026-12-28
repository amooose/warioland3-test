#include "sleeping.hpp"

namespace wl3::level::wario {

namespace {

constexpr Animation DOZE_OFF{ADDR_Frameset_1421c, ADDR_Frameset_14225};
constexpr Animation SLEEP{ADDR_Frameset_1422e, ADDR_Frameset_14237};
constexpr Animation WAKE_UP{ADDR_Frameset_14240, ADDR_Frameset_14249};

} // namespace

void Sleeping::enter()
{
	mem_.wario_state() = WST_SLEEPING;
	zero(mem_.sfx_loop_counter(), mem_.wario_state_counter(), mem_.wario_state_cycles());
	animate(IDLE_LOOK, DOZE_OFF);
}

void Sleeping::update()
{
	const bool ended = anim_and_ended(OAM1);
	const uint8_t phase = mem_.wario_state_counter();
	if (phase == WAKING_UP) {
		if (ended)
			go(STAND);
		return;
	}
	if (ended)
		play_sfx(SFX_SLEEP);
	if (phase == ASLEEP) {
		if (mem_.joypad_down())
			next_phase(WAKE_UP);
	} else if (ended) {
		next_phase(SLEEP);
	}
}

void Sleeping::next_phase(Animation animation)
{
	inc_counter();
	animate(animation);
}

} // namespace wl3::level::wario
