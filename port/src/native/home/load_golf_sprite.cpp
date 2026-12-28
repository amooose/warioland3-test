// home/load_golf_sprite (src/home/load_golf_sprite.asm) as plain C++; see
// sprites.hpp. The callers are C++ (the golf V-Blank functions and
// animations), which read no register after these.
#include "../native.hpp"
#include "../routines.hpp"
#include "sprites.hpp"

namespace wl3::home {

void start_golf_vdma(GB *gb, uint16_t src)
{
	Memory mem(gb);
	mem[rVDMA_SRC_HIGH] = static_cast<uint8_t>(src >> 8);
	mem[rVDMA_SRC_LOW] = static_cast<uint8_t>(src);
	mem[rVDMA_DEST_HIGH] = mem.golf_attributes_dest().hi();
	mem[rVDMA_DEST_LOW] = mem.golf_attributes_dest().lo();
	mem[rVDMA_LEN] = mem.unk_1dc13();
}

void copy_golf_bg_pals(GB *gb, Source src)
{
	Memory mem(gb);
	mem[rBGPI] = 0x80;
	for (uint32_t i = 0; i < 4 * 0x10; i++)
		mem[rBGPI + 1] = src.read(gb, i);
}

namespace {

// HoldGolfWarioLastFrame: the states that stay on their last frame
void hold_golf_wario_last_frame(Memory mem)
{
	uint8_t state = mem.golf_wario_state();
	if (state != GOLF_WARIO_CHARGING && state != GOLF_WARIO_ATTACKING_1 && state != GOLF_WARIO_MISSING &&
		state != GOLF_WARIO_TURNING)
		return;
	mem.golf_counter() = static_cast<uint8_t>(mem.golf_counter() + 1);
	mem.golf_wario_current_frame() = mem.golf_anim_last_frame();
}

} // namespace

void update_golf_wario_animation(GB *gb)
{
	static constexpr uint16_t OAM_BANKS = ADDR_UpdateGolfWarioAnimation__OAMBanks;
	static constexpr uint16_t OAM_TABLE = ADDR_UpdateGolfWarioAnimation__OAMTable;
	static constexpr uint16_t FRAMESETS = ADDR_UpdateGolfWarioAnimation__Framesets;
	Memory mem(gb);
	Routines routines(gb);
	uint8_t state = mem.golf_wario_state();
	uint8_t oam_bank = mem[static_cast<uint16_t>(OAM_BANKS + state)];
	mem.temp_bank() = oam_bank;

	uint8_t entry = mem.golf_wario_dir() ? static_cast<uint8_t>(state + NUM_GOLF_WARIO_STATES) : state;
	entry = static_cast<uint8_t>(entry << 1);
	uint16_t oam = static_cast<uint16_t>(OAM_TABLE + entry);
	mem.golf_oam_ptr().lo() = mem[oam];
	mem.golf_oam_ptr().hi() = mem[static_cast<uint16_t>(oam + 1)];
	uint16_t frameset = mem.word(static_cast<uint16_t>(FRAMESETS + entry));

	uint8_t bank = mem.rom_bank();
	routines.switch_bank(mem.temp_bank());
	bool finished = update_golf_object_animation(gb, frameset, &mem.golf_wario_duration(), nullptr, mem.temp_bank());
	mem.has_golf_wario_animation_finished() = finished;
	routines.switch_bank(bank);

	if (mem.has_golf_wario_animation_finished())
		hold_golf_wario_last_frame(mem);
	mem.golf_wario_frame() = mem.golf_wario_current_frame();

	bank = mem.rom_bank();
	routines.switch_bank(mem.temp_bank());
	load_golf_sprite(gb, &mem.golf_wario_sprite(), mem.temp_bank());
	routines.switch_bank(bank);
}

} // namespace wl3::home

using namespace wl3::home;

// hl = the source
PORT_EX(Func_2c30, 0, ALL_REGISTERS) { start_golf_vdma(gb, REG_HL(gb)); }
PORT_EX(Func_2c46, 0, ALL_REGISTERS) { copy_golf_bg_pals(gb, REG_HL(gb)); }
PORT_EX(UpdateGolfWarioAnimation, 0, ALL_REGISTERS) { update_golf_wario_animation(gb); }
PORT_COVERED(HoldGolfWarioLastFrame);
