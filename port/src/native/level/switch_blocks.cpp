// The blocks a level's switch turns on and off (switch.asm)
#include "switch_blocks.hpp"

namespace wl3::level {

void SwitchBlocks::turn(uint8_t bank, uint8_t end_page, bool on)
{
	const uint8_t from = on ? BLOCKS_ON : BLOCKS_OFF;
	in_sram(bank, [&] {
		for (unsigned at = MAP_TOP << 8; at < static_cast<unsigned>(end_page << 8); at++) {
			if ((at & 0xff) >= LEVEL_WIDTH)
				continue;
			Byte block = mem_[static_cast<uint16_t>(at)];
			const uint8_t kind = block & ~BLOCK_HAS_OBJECT;
			if (kind >= from && kind < from + KINDS)
				block = static_cast<uint8_t>(on ? block - KINDS : block + KINDS);
		}
	});
}

void SwitchBlocks::update()
{
	if (!mem_.switch_state_updated())
		return;
	mem_.switch_state_updated() = FALSE;
	const bool on = mem_.switch_state() == BLOCKS_ON;
	turn(BANK_sLevelBlockObjectMap, MAP_END, on);
	turn(BANK_s2a000, MAP_END - 0x10, on); // the level's lower third
}

} // namespace wl3::level

// No caller reads a register it leaves
PORT_EX(UpdateSwitchableBlocks, 0, ALL_REGISTERS) { wl3::level::SwitchBlocks(gb).update(); }
