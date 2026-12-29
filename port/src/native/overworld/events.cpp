// The map's events and their treasures (bank20.asm). See overworld.hpp.
#include "events.hpp"
#include "level_treasures.hpp"
#include "overworld.hpp"
#include "../data/named.hpp"

namespace wl3::overworld {

bool Events::collected(uint8_t treasure)
{
	return home::is_treasure_collected(gb_, treasure);
}

// GetEventWithTreasure: the event (of EventTreasures' threes) with the
// treasure, or EVENT_00; and where its search stopped (after the treasure,
// or after the table's end)
Events::Found Events::event_with_treasure(uint8_t treasure)
{
	uint16_t entry = rom::EVENT_TREASURES.addr;
	auto next = [&] { return RomPtr(gb_, rom::EVENT_TREASURES.bank, entry++)[0]; };
	for (uint8_t event = EVENT_00;; event++) {
		uint8_t first = next();
		if (first == TREASURES_END)
			return {EVENT_00, entry, false};
		if (first == treasure)
			return {event, entry, true};
		if (next() == treasure)
			return {event, entry, true};
		if (next() == treasure)
			return {event, entry, true};
	}
}

// LoadEventTreasures: the event's three treasures, to event_treasure1, event_treasure2 and
// event_treasure3
void Events::load_event_treasures(uint8_t event)
{
	RomPtr entry = rom::EVENT_TREASURES.at(gb_) + event * 3;
	progress_.event_treasure1() = entry[0];
	progress_.event_treasure2() = entry[1];
	progress_.event_treasure3() = entry[2];
}

// CheckIfEventIsUnlocked: whether the event's treasures are all collected
// (or are the last one collected, which clears last_was_new... in the
// asm, c = FALSE); stops at the first missing one
Events::Unlocked Events::event_unlocked(uint8_t event)
{
	load_event_treasures(event);
	Unlocked result = {true, true};
	for (uint8_t treasure : {progress_.event_treasure3(), progress_.event_treasure2(), progress_.event_treasure1()}) { // CheckEventTreasure
		if (treasure == INVALID_TREASURE)
			continue;
		if (treasure == map_.last_transition_param()) {
			result.not_last = false;
			continue;
		}
		if (!collected(treasure)) {
			result.all = false;
			return result;
		}
	}
	return result;
}

// Func_819c6: unlocked, and not by the last treasure
uint8_t Events::unlocked_before(uint8_t event)
{
	Unlocked unlocked = event_unlocked(event);
	return unlocked.all && unlocked.not_last;
}

// CheckIfTreasureUnlocksEvent: whether the last treasure collected
// unlocks its event (left in wCurEvent; else EVENT_00)
bool Events::treasure_unlocks_event()
{
	uint8_t treasure = map_.last_transition_param();
	progress_.cur_event() = EVENT_00;
	Found found = event_with_treasure(treasure);
	if (found.found) {
		progress_.cur_event() = found.event;
		if (event_unlocked(found.event).all)
			return true;
	}
	progress_.cur_event() = EVENT_00;
	return false;
}

// GetNextTreasureToCollect: once the next treasure's collected (or was
// just), the first of its event's and the following ones not collected
void Events::next_treasure_to_collect()
{
	uint8_t next = progress_.next_treasure();
	if (!collected(next)) {
		uint8_t transition = game_.transition_param();
		switch (transition) {
		case 0:
		case TRANSITION_RETURN_TO_MAP:
		case TRANSITION_EPILOGUE_NOT_PERFECT:
		case TRANSITION_EPILOGUE_PERFECT:
		case TRANSITION_GAME_OVER:
			return;
		}
		if (transition == TRANSITION_NEW_GAME)
			transition = 0;
		if (transition != next)
			return;
	}
	uint16_t entry = event_with_treasure(next).next;
	for (;;) {
		uint8_t treasure = RomPtr(gb_, rom::EVENT_TREASURES.bank, entry)[0]; // on along EventTreasures
		if (treasure != INVALID_TREASURE && !collected(treasure)) {
			progress_.next_treasure() = treasure;
			return;
		}
		if (RomPtr(gb_, rom::EVENT_TREASURES.bank, entry++)[0] == TREASURES_END) {
			progress_.next_treasure() = TREASURES_END;
			return;
		}
	}
}

// GetMapLevelID: the map side (by MapSideInitialLevels) and its level
// for a level
Events::SideLevel Events::map_level_id(uint8_t level)
{
	uint16_t entry = rom::MAP_SIDE_INITIAL_LEVELS.addr;
	uint8_t side = 0xff;
	uint8_t first;
	do {
		first = RomPtr(gb_, rom::MAP_SIDE_INITIAL_LEVELS.bank, entry++)[0];
		++side;
	} while (static_cast<uint8_t>(RomPtr(gb_, rom::MAP_SIDE_INITIAL_LEVELS.bank, entry)[0] - 1) < level);
	return {side, static_cast<uint8_t>(level - first)};
}

// GetMapSideAndLevelForNextTreasure: where the next treasure is (before
// the game's cleared, only up to the gold music box's event), else the
// temple
Events::SideLevel Events::next_treasure_side_level()
{
	uint8_t next = progress_.next_treasure();
	if (next != TREASURES_END) {
		uint8_t event = event_with_treasure(next).event;
		if (event <= EVENT_GOLD_MUSIC_BOX || (progress_.game_mode_flags() & (1 << MODE_GAME_CLEARED_F))) {
			return map_level_id(level_with_treasure(gb_, progress_.next_treasure()));
		}
	}
	return {NORTH, OWNORTH_THE_TEMPLE};
}

// ShowMissingTreasureIndicators: after the game's cleared, a mark on each
// of the side's levels with treasures left (but the temple)
void Events::show_missing_treasure_indicators()
{
	if (!collection_.missing_treasure_indicators_enabled())
		return;
	progress_.event_treasure3() = progress_.ow_level();
	progress_.ow_level() = rom::MAP_SIDE_INITIAL_LEVELS.at(gb_)[map_path_.cur_map_side()];
	uint8_t count;
	switch (map_path_.next_map_side()) {
	case WEST: count = NUM_WEST_LEVELS; break;
	case SOUTH: count = NUM_SOUTH_LEVELS; break;
	case EAST: count = NUM_EAST_LEVELS; break;
	default: count = NUM_NORTH_LEVELS; break;
	}
	progress_.event_treasure1() = count;
	progress_.event_treasure2() = 0;
	bool skip = !progress_.ow_level(); // the temple
	do {
		if (!skip) {
			LevelTreasures(gb_).load_flags();
			if ((progress_.key_and_treasure_flags() & TREASURES_MASK) != TREASURES_MASK) {
				// .PlaceTreasureMissingIndicator
				uint16_t coords = map_level_coords(gb_, progress_.event_treasure2());
				map_path_.owy_coord1() = mem_[coords];
				map_path_.owx_coord1() = mem_[coords + 1];
				uint8_t *tile = home::ow_map_tile(gb_, map_path_.owy_coord1(), map_path_.owx_coord1());
				*tile = 0x7b;
				map_.attribute_of(tile) = 0x0d;
			}
		}
		skip = false;
		++progress_.ow_level();
		++progress_.event_treasure2();
	} while (progress_.event_treasure2() != progress_.event_treasure1());
	progress_.ow_level() = progress_.event_treasure3();
}

// ---------------------------------------------------------------------------
// The top bar's buttons

// The top bar's selectable buttons: the day and night spell (once found,
// and in the east with the sun medallion), the cutscene (with one to
// replay), the map sides there's a way to
void Events::set_top_bar_buttons()
{
	// SetDayNightSpellSelectable
	if (collected(DAY_OR_NIGHT_SPELL) && (map_path_.cur_map_side() != EAST || game_.got_sun_medallion()))
		map_bars_.top_bar_selectable_buttons() |= 1 << TOPBAR_DAY_NIGHT_F;
	// SetCutsceneButtonSelectable
	uint8_t cutscene = map_.stored_transition_param();
	if (cutscene != TRANSITION_RETURN_TO_MAP && cutscene)
		map_bars_.top_bar_selectable_buttons() |= 1 << TOPBAR_CUTSCENE_F;
	// SetNextPrevMapButtonsSelectable, .CheckAccessibleMapSides: the west
	// (bit 3), south, east (bit 1) and north (bits 0 and 4)
	static constexpr struct {
		uint8_t event, shift;
	} SIDES[] = {
		{EVENT_OPEN_NORTH_GATE, 3}, {EVENT_FIX_ELEVATOR, 2}, {EVENT_BLOW_MIST, 1}, {EVENT_TORCH_FOREST, 0},
	};
	for (auto side : SIDES)
		map_path_.accessible_map_sides() |= static_cast<uint8_t>(event_unlocked(side.event).all << side.shift);
	uint8_t &sides = map_path_.accessible_map_sides();
	sides |= static_cast<uint8_t>((sides & 1) << 4);
	map_bars_.top_bar_selectable_buttons() |= accessible_map_flags();
	// UpdateNextPrevMapButtonsSelectable: the selection off a side there's
	// no way to
	if (!map_bars_.ow_bars_state())
		return;
	uint8_t &selection = map_bars_.top_bar_selection();
	uint8_t selected = selection & (TOPBAR_NEXT_MAP | TOPBAR_PREV_MAP);
	if (!selected || (accessible_map_flags() & selected))
		return;
	if (selection & TOPBAR_NEXT_MAP)
		selection = static_cast<uint8_t>((selection & ~TOPBAR_NEXT_MAP) | TOPBAR_PREV_MAP);
	else
		selection = static_cast<uint8_t>((selection & ~TOPBAR_PREV_MAP) | TOPBAR_NEXT_MAP);
}

// GetAccessibleMapFlags: the next and previous sides' bits, from the
// current side's
uint8_t Events::accessible_map_flags()
{
	uint8_t sides = map_path_.accessible_map_sides();
	for (uint8_t side = map_path_.cur_map_side(); side; side--)
		sides = static_cast<uint8_t>(sides << 1);
	return sides & (TOPBAR_NEXT_MAP | TOPBAR_PREV_MAP);
}

// LoadLevelNameIfValid: the level name of the level Wario's at (not an
// exit)
void Events::load_level_name_if_valid()
{
	uint8_t level = map_path_.map_side_level_id();
	if (level >= 0x08)
		return;
	home::load_level_name(gb_, map_path_.next_map_side(), level);
}

} // namespace wl3::overworld
