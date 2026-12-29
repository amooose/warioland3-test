// home/load_golf_sprite (src/home/load_golf_sprite.asm) as plain C++; see
// sprites.hpp.
#include "memory.hpp"
#include "pals.hpp"
#include "../native.hpp"
#include "../routines.hpp"
#include "sprites.hpp"

namespace wl3::home {

void start_golf_vdma(GB *gb, uint16_t src)
{
	const state::Golf golf(gb);
	set_vram_dma(gb, src, golf.attributes_dest());
	gb_write(gb, rVDMA_LEN, golf.attributes_dma_length());
}

void copy_golf_bg_pals(GB *gb, Source src)
{
	apply_pals(gb, src, Palettes::BACKGROUND, 0, 8);
}

namespace {

// HoldGolfWarioLastFrame: the states that stay on their last frame
void hold_golf_wario_last_frame(GB *gb)
{
	const state::Golf golf(gb);
	uint8_t state = golf.wario_state();
	if (state != GOLF_WARIO_CHARGING && state != GOLF_WARIO_ATTACKING_1 && state != GOLF_WARIO_MISSING &&
		state != GOLF_WARIO_TURNING)
		return;
	golf.counter() = static_cast<uint8_t>(golf.counter() + 1);
	golf.wario_current_frame() = golf.anim_last_frame();
}

} // namespace

void update_golf_wario_animation(GB *gb)
{
	static constexpr uint16_t OAM_BANKS = ADDR_UpdateGolfWarioAnimation__OAMBanks;
	static constexpr uint16_t OAM_TABLE = ADDR_UpdateGolfWarioAnimation__OAMTable;
	static constexpr uint16_t FRAMESETS = ADDR_UpdateGolfWarioAnimation__Framesets;
	Memory mem(gb);
	const state::Golf golf(gb);
	const state::Game game(gb);
	Routines routines(gb);
	uint8_t state = golf.wario_state();
	uint8_t oam_bank = mem[static_cast<uint16_t>(OAM_BANKS + state)];
	game.temp_bank() = oam_bank;

	uint8_t entry = golf.wario_dir() ? static_cast<uint8_t>(state + NUM_GOLF_WARIO_STATES) : state;
	entry = static_cast<uint8_t>(entry << 1);
	uint16_t oam = static_cast<uint16_t>(OAM_TABLE + entry);
	golf.oam_ptr().lo() = mem[oam];
	golf.oam_ptr().hi() = mem[static_cast<uint16_t>(oam + 1)];
	uint16_t frameset = mem.word(static_cast<uint16_t>(FRAMESETS + entry));

	bool finished = update_golf_object_animation(gb, frameset, &golf.wario_duration(), nullptr, game.temp_bank());
	golf.has_wario_animation_finished() = finished;

	if (golf.has_wario_animation_finished())
		hold_golf_wario_last_frame(gb);
	golf.wario_frame() = golf.wario_current_frame();

	load_golf_sprite(gb, &golf.wario_sprite(), game.temp_bank());
}

} // namespace wl3::home
