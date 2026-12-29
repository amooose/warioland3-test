// The blocks Wario or an object touches.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Blocks : public Storage {
public:
	using Storage::Storage;

	uint8_t &collision_points() const { return field<uint8_t, 0>(wCollisionPoints); }
	uint8_t &block_func_break_flag() const { return field<uint8_t, 0>(wBlockFuncBreakFlag); }
	uint8_t &block_func_special_collision() const { return field<uint8_t, 0>(wBlockFuncSpecialCollision); }
	uint8_t &block_func_wario_flag() const { return field<uint8_t, 0>(wBlockFuncWarioFlag); }
	uint8_t &water_interaction() const { return field<uint8_t, 0>(wWaterInteraction); }
	uint8_t &feet_block_row() const { return field<uint8_t, 0>(wc0dc); }
	uint8_t &unused_c18d() const { return field<uint8_t, 0>(wUnused_c18d); }
	uint8_t &floor() const { return field<uint8_t, 0>(wFloor); }
	uint8_t &block_ptr_bank() const { return field<uint8_t, 0>(wBlockPtrBank); }
	uint8_t &block_function_table() const { return field<uint8_t, 0>(wBlockFunctionTable); }
	uint8_t &jump_collision() const { return field<uint8_t, 0>(wJumpCollision); }
	uint8_t &unused_ced3() const { return field<uint8_t, 0>(wUnused_ced3); }
	uint8_t &multi_block_param() const { return field<uint8_t, 0>(wMultiBlockParam); }
	uint8_t &multi_block_sram_bank() const { return field<uint8_t, 0>(wcedb); }
	uint8_t &multi_block_flag() const { return field<uint8_t, 0>(wcede); }
	uint8_t &multi_block_id() const { return field<uint8_t, 0>(wcedf); }
	uint8_t &water_current() const { return field<uint8_t, 0>(wWaterCurrent); }
	uint8_t &last_water_current() const { return field<uint8_t, 0>(wLastWaterCurrent); }
	uint8_t &cur_water_current() const { return field<uint8_t, 0>(wCurWaterCurrent); }
	uint8_t &is_in_water_or_sand_backup() const { return hram_field<uint8_t>(hIsInWaterOrSandBackup); }
	uint8_t &y_pos_hi_backup() const { return hram_field<uint8_t>(hYPosHiBackup); }
	uint8_t &y_pos_lo_backup() const { return hram_field<uint8_t>(hYPosLoBackup); }
	uint8_t &x_pos_hi_backup() const { return hram_field<uint8_t>(hXPosHiBackup); }
	uint8_t &x_pos_lo_backup() const { return hram_field<uint8_t>(hXPosLoBackup); }
	Big16 &block_y() const { return field<Big16, 0>(wBlockYPos); }
	Big16 &block_x() const { return field<Big16, 0>(wBlockXPos); }
	Big16 &block_pointer() const { return field<Big16, 0>(wBlockPtr); }
	Big16 &bg_pointer() const { return field<Big16, 0>(wBGPtr); }
	Position &point() const { return hram_field<Position>(hPos); } // the one being looked at
	Big16 &pos_y() const { return point().y; }
	Big16 &pos_x() const { return point().x; }
	Position &block_point() const { return field<Position, 0>(wBlockPos); } // block_y and block_x
	Position &backup_block_point() const { return field<Position, 0>(wBackupBlockPos); }
	Big16 &multi_block() const { return field<Big16, 0>(wcedc); } // the last block of a big one broken
	// what a block in the room does (a routine of the block types)
	Little16 &block_function(uint8_t block) const { return field<Little16, 0>(static_cast<uint16_t>(wBlockFunctionTable + block * 2)); }
};

} // namespace wl3::state
