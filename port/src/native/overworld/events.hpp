// The map's events and their treasures (bank20.asm): which treasures
// unlock which event (EventTreasures), the next treasure to look for and
// the marks on levels with treasures left.
#pragma once

#include "map_part.hpp"
#include "../data/named.hpp"

namespace wl3::overworld {

class Events : public MapPart {
public:
	explicit Events(GB *gb) : MapPart(gb, rom::LOAD_EVENT_TREASURES_BANK) {}

	struct Unlocked {
		bool all; // the event's treasures are all collected
		bool not_last; // none of them was the last one collected (c TRUE)
	};
	struct SideLevel {
		uint8_t side, level;
	};
	Unlocked event_unlocked(uint8_t event); // CheckIfEventIsUnlocked
	uint8_t unlocked_before(uint8_t event); // Func_819c6
	bool treasure_unlocks_event(); // CheckIfTreasureUnlocksEvent
	void next_treasure_to_collect(); // GetNextTreasureToCollect
	SideLevel map_level_id(uint8_t level); // GetMapLevelID
	SideLevel next_treasure_side_level(); // GetMapSideAndLevelForNextTreasure
	void show_missing_treasure_indicators(); // ShowMissingTreasureIndicators
	void set_top_bar_buttons(); // SetDayNightSpellSelectable to UpdateNextPrevMapButtonsSelectable
	uint8_t accessible_map_flags(); // GetAccessibleMapFlags
	void load_level_name_if_valid(); // LoadLevelNameIfValid

private:
	struct Found {
		uint8_t event;
		uint16_t next; // where the search stopped
		bool found;
	};
	bool collected(uint8_t treasure); // IsTreasureCollected
	Found event_with_treasure(uint8_t treasure); // GetEventWithTreasure
	void load_event_treasures(uint8_t event); // LoadEventTreasures
};

} // namespace wl3::overworld
