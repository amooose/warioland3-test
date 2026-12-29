// The treasure collection.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Collection : public Storage {
public:
	using Storage::Storage;

	uint8_t &missing_treasure_indicators_enabled() const { return field<uint8_t, 2>(wMissingTreasureIndicatorsEnabled); }
	uint8_t &page() const { return field<uint8_t, 2>(wCollectionPage); }
	uint8_t &cell() const { return field<uint8_t, 2>(wCollectionCell); }
	uint8_t &is_collection_open() const { return field<uint8_t, 2>(wIsCollectionOpen); }
	uint8_t &level_grey_treasure_id() const { return field<uint8_t, 2>(wLevelGreyTreasureID); }
	uint8_t &level_treasure_i_ds() const { return field<uint8_t, 2>(wLevelTreasureIDs); }
	uint8_t &level_red_treasure_id() const { return field<uint8_t, 2>(wLevelRedTreasureID); }
	uint8_t &level_green_treasure_id() const { return field<uint8_t, 2>(wLevelGreenTreasureID); }
	uint8_t &level_blue_treasure_id() const { return field<uint8_t, 2>(wLevelBlueTreasureID); }
	uint8_t &level_grey_treasure_pal() const { return field<uint8_t, 2>(wLevelGreyTreasurePal); }
	uint8_t &level_treasure_pals() const { return field<uint8_t, 2>(wLevelTreasurePals); }
	uint8_t &level_red_treasure_pal() const { return field<uint8_t, 2>(wLevelRedTreasurePal); }
	uint8_t &level_green_treasure_pal() const { return field<uint8_t, 2>(wLevelGreenTreasurePal); }
	uint8_t &level_blue_treasure_pal() const { return field<uint8_t, 2>(wLevelBlueTreasurePal); }
	uint8_t &bottom_bar_treasure_i_ds() const { return field<uint8_t, 2>(wBottomBarTreasureIDs); }
	uint8_t &row() const { return field<uint8_t, 2>(wCollectionRow); }
	uint8_t &col() const { return field<uint8_t, 2>(wCollectionCol); }
	uint8_t &link_state() const { return field<uint8_t, 2>(wCollectionLinkState); }
	uint8_t &link_state_counter() const { return field<uint8_t, 2>(wCollectionLinkStateCounter); }
	uint8_t &scroll_mode() const { return field<uint8_t, 2>(wCollectionScrollMode); }
	uint8_t &linked_cells() const { return field<uint8_t, 2>(wCollectionLinkedCells); }
	uint8_t &pal_cell() const { return field<uint8_t, 2>(w2dffe); }
	uint8_t &pal_treasure() const { return field<uint8_t, 2>(w2dfff); }
};

} // namespace wl3::state
