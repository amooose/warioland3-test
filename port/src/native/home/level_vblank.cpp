// home/level_vblank (src/home/level_vblank.asm), converted from the register-level
// C port by tools/c2cpp.py: the same logic, as a class over AsmModule,
// keeping the original's registers, flags and return addresses for its
// callers (see src/native/asm_module.hpp).
#include "../asm_module.hpp"

namespace wl3::home {

namespace {

class HomeLevelVblank : public AsmModule {
public:
	using AsmModule::AsmModule;

	// apply scroll X and Y, including shake effect, then push OAM (a and f
	// as hTransferVirtualOAM leaves them: its dec loop keeps the carry of
	// the shake's add)
	void apply_scroll_and_oam()
	{
		uint8_t scy = mem_.scy(), shake = mem_.scy_shake();
		alu_.add(scy, shake); // the add's flags
		mem_[rSCY] = static_cast<uint8_t>(scy + shake);
		mem_[rSCX] = mem_.scx();
		cpu_.a = static_cast<uint8_t>(wVirtualOAM >> 8);
		transfer_virtual_oam(gb_);
	}

	// called during level V-Blank: the pending DMA, or the tile queue (the
	// RAM code at wVBlankFunc + $10 takes hl and bc)
	void port_LevelVBlankFunc()
	{
		if (!mem_.is_dma_transfer_pending()) {
			mem_[rRAMB + 0x100] = 0; // SRAM0
			apply_scroll_and_oam();
			// the tiles in wBGMapTileVRAM0Queue to the addresses in
			// wBGMapAddressQueue
			SET_HL(gb_, wBGMapAddressQueue);
			SET_BC(gb_, wBGMapTileVRAM0Queue);
			gb_tail_jump(gb_, wVBlankFunc + 0x10);
			return;
		}
		pending_vram_dma(gb_);
		mem_.is_dma_transfer_pending() = 0;
		apply_scroll_and_oam();
		mem_.bg_map_tile_queue_size() = 0;
		mem_.bg_map_address_queue_size() = 0;
		// the asm's c, hl (the shake's, ld hl, wSCYShake / add [hl]) and
		// xor a
		cpu_.c = static_cast<uint8_t>(rVDMA_LEN);
		SET_HL(gb_, wSCYShake);
		cpu_.a = 0;
		cpu_.f = FLAG_Z;
	}

	// called within level V-Blank: the RAM code at wVBlankFuncExtended
	// takes hl and bc
	void port_ProcessLevelTileQueue_VRAM1()
	{
		cpu_.a = BANK_v1Tiles0; // BANK("VRAM1")
		mem_[rVBK] = cpu_.a;
		SET_HL(gb_, wBGMapAddressQueue);
		SET_BC(gb_, wBGMapTileVRAM1Queue);
		gb_tail_jump(gb_, wVBlankFuncExtended);
	}

	void port_ClearLevelTileQueue()
	{
		cpu_.a = 0;
		cpu_.f = FLAG_Z; // xor a
		mem_.bg_map_tile_queue_size() = 0;
		mem_.bg_map_address_queue_size() = 0;
	}
};

} // namespace

} // namespace wl3::home

using wl3::home::HomeLevelVblank;

PORT_EX(LevelVBlankFunc, 0, 0) { HomeLevelVblank(gb).port_LevelVBlankFunc(); }
PORT_EX(ProcessLevelTileQueue_VRAM1, 0, 0) { HomeLevelVblank(gb).port_ProcessLevelTileQueue_VRAM1(); }
PORT_EX(ClearLevelTileQueue, 0, 0) { HomeLevelVblank(gb).port_ClearLevelTileQueue(); }
