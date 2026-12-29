// What V-Blank is asked to draw.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class VBlank : public Storage {
public:
	using Storage::Storage;

	uint8_t &backup_vblank_func() const { return field<uint8_t, 0>(wBackupVBlankFunc); }
	uint8_t &vblank_func_executed() const { return field<uint8_t, 0>(wVBlankFuncExecuted); }
	uint8_t &enable_vblank_func() const { return field<uint8_t, 0>(wEnableVBlankFunc); }
	uint8_t &changed_blocks() const { return field<uint8_t, 0>(wc18e); }
	uint8_t &changed_blocks_end() const { return field<uint8_t, 0>(wc19e); }
	uint8_t &changed_blocks_next() const { return field<uint8_t, 0>(wc19f); }
	uint8_t &is_dma_transfer_pending() const { return field<uint8_t, 0>(wIsDMATransferPending); }
	uint8_t &pending_dma_source_bank() const { return field<uint8_t, 0>(wPendingDMASourceBank); }
	Big16 &pending_dma_source_ptr() const { return field<Big16, 0>(wPendingDMASourcePtr); }
	uint8_t &pending_dma_destination_bank() const { return field<uint8_t, 0>(wPendingDMADestinationBank); }
	Big16 &pending_dma_destination_ptr() const { return field<Big16, 0>(wPendingDMADestinationPtr); }
	uint8_t &pending_dma_length() const { return field<uint8_t, 0>(wPendingDMALength); }
	uint8_t &vblank_func() const { return field<uint8_t, 0>(wVBlankFunc); }
	uint8_t &lcd_func() const { return field<uint8_t, 0>(wLCDFunc); }
	uint8_t &vblank_func_extended() const { return field<uint8_t, 0>(wVBlankFuncExtended); }
	uint8_t &dma_source_bank() const { return field<uint8_t, 0>(wDMASourceBank); }
	Big16 &dma_source_ptr() const { return field<Big16, 0>(wDMASourcePtr); }
	uint8_t &bg_map_tile_queue_size() const { return field<uint8_t, 0>(wBGMapTileQueueSize); }
	uint8_t &bg_map_tile_vram0_queue() const { return field<uint8_t, 0>(wBGMapTileVRAM0Queue); }
	uint8_t &bg_map_tile_vram1_queue() const { return field<uint8_t, 0>(wBGMapTileVRAM1Queue); }
	uint8_t &bg_map_address_queue_size() const { return field<uint8_t, 0>(wBGMapAddressQueueSize); }
	uint8_t &bg_map_address_queue() const { return field<uint8_t, 0>(wBGMapAddressQueue); }
	uint8_t &hdma_bank() const { return field<uint8_t, 2>(wHDMABank); }
	uint8_t &hdma() const { return field<uint8_t, 2>(wHDMA); }
	uint8_t &queued_vdma() const { return field<uint8_t, 2>(w2d0b5); }
	uint8_t &hdma_dest_vram_bank() const { return field<uint8_t, 2>(wHDMADestVRAMBank); }
	uint8_t &lcdc_flags_to_flip() const { return field<uint8_t, 2>(wLCDCFlagsToFlip); }
	uint8_t &backup_vram0_tiles0() const { return field<uint8_t, 4>(w4d000); }
	uint8_t &backup_vram0_tiles2() const { return field<uint8_t, 5>(w5d000); }
	uint8_t &backup_vram1_tiles0() const { return field<uint8_t, 6>(w6d000); }
	uint8_t &backup_vram1_tiles2() const { return field<uint8_t, 7>(w7d000); }
	uint8_t &call_func() const { return hram_field<uint8_t>(hCallFunc); }
	QueuedTile &queued_tile(int n) const { return field<QueuedTile, 0>(static_cast<uint16_t>(wBGMapTileVRAM0Queue + n * 3)); }
	// where the next block's tiles, or attributes, go in their queue
	Big16 &tile_queue_place(bool attributes) const { return field<Big16, 0>(attributes ? wc0b3 : wcce7); }

	HdmaConfig hdma_at(uint16_t base) const; // wHDMA or queued_vdma
	HdmaConfig scene_tiles() const; // tiles to load (wHDMA)
	HdmaConfig name_tiles() const; // and the level names' and bars' (queued_vdma)
};

} // namespace wl3::state
