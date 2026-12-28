// Runs the overworld's event cutscenes (bank27.asm). See cutscenes.hpp.
#include "cutscenes.hpp"

#include "../home/ow.hpp"
#include "../home/system.hpp"
#include "../overworld/prologue.hpp"
#include "cutscene.hpp"

namespace wl3::cutscenes {

namespace {

constexpr struct {
	uint8_t event;
	const Scene *scene;
} SCENES[] = {
	{EVENT_BLOW_MIST, &blow_mist},
	{EVENT_BLUE_MUSIC_BOX, &blue_music_box},
	{EVENT_COLLECT_DEMONS_BLOOD, &collect_demons_blood},
	{EVENT_CUT_BALOON, &cut_baloon},
	{EVENT_CUT_TREE, &cut_tree},
	{EVENT_DRILL_HOLES, &drill_holes},
	{EVENT_EXPEL_TORNADO, &expel_tornado},
	{EVENT_EXPLODE_BOMBS, &explode_bombs},
	{EVENT_EXTINGUISH_FIRE, &extinguish_fire},
	{EVENT_FEED_OCTOHON, &feed_octohon},
	{EVENT_FIX_ELEVATOR, &fix_elevator},
	{EVENT_FOOT_STONE, &foot_stone},
	{EVENT_FREEZE_SEA, &freeze_sea},
	{EVENT_GOLD_MUSIC_BOX, &gold_music_box},
	{EVENT_GREEN_MUSIC_BOX, &green_music_box},
	{EVENT_LEAVES_FALL, &leaves_fall},
	{EVENT_MAKE_WIRE, &make_wire},
	{EVENT_MIX_CHEMICALS, &mix_chemicals},
	{EVENT_OPEN_BLUE_SNAKE_DOOR, &open_blue_snake_door},
	{EVENT_OPEN_CRATER_HOLE, &open_crater_hole},
	{EVENT_OPEN_GOLDEN_SNAKE_DOOR, &open_golden_snake_door},
	{EVENT_OPEN_NORTH_GATE, &open_north_gate},
	{EVENT_OPEN_PARAGOOM_CAGE, &open_paragoom_cage},
	{EVENT_OPEN_SKY_DOOR, &open_sky_door},
	{EVENT_OPEN_TREE_MOUTH, &open_tree_mouth},
	{EVENT_PLACE_BRICK, &place_brick},
	{EVENT_PLACE_CART_WHEELS, &place_cart_wheels},
	{EVENT_PLACE_PROPELLER, &place_propeller},
	{EVENT_PLANT_SEEDS, &plant_seeds},
	{EVENT_PURIFY_WATER, &purify_water},
	{EVENT_RAINSTORM, &rainstorm},
	{EVENT_RAISE_ICE_BLOCKS, &raise_ice_blocks},
	{EVENT_RAISE_PIPE, &raise_pipe},
	{EVENT_RAISE_TOWER, &raise_tower},
	{EVENT_RED_MUSIC_BOX, &red_music_box},
	{EVENT_REMOVE_WARPS, &remove_warps},
	{EVENT_REVEAL_CASTLE, &reveal_castle},
	{EVENT_REVEAL_DARK_ROOM, &reveal_dark_room},
	{EVENT_REVEAL_WARPED_VOID, &reveal_warped_void},
	{EVENT_SPRAY_IRON_WALL, &spray_iron_wall},
	{EVENT_SUMMON_LIGHTNING, &summon_lightning},
	{EVENT_SUMMON_MOON, &summon_moon},
	{EVENT_SUMMON_SNAKES, &summon_snakes},
	{EVENT_SUMMON_SUN, &summon_sun},
	{EVENT_TORCH_FOREST, &torch_forest},
	{EVENT_TREASURE_MAP, &treasure_map},
	{EVENT_VOLCANO_ERUPTION, &volcano_eruption},
	{EVENT_YELLOW_MUSIC_BOX, &yellow_music_box},
};

// The event's cutscene, or null for one without
const Scene *find_scene(uint8_t event)
{
	for (const auto &entry : SCENES) {
		if (entry.event == event)
			return entry.scene;
	}
	return nullptr;
}

} // namespace

void load(GB *gb)
{
	Memory mem(gb, BANK_DoCutsceneFunc);
	Routines routines(gb, BANK_DoCutsceneFunc);
	const uint8_t event = mem.cur_event();
	mem.lcdc_flags_to_flip() = 0;
	routines.clear_virtual_oam();
	if (event == EVENT_PROLOGUE) {
		mem.event_with_cutscene() = event;
		routines.in_bank(BANK__InitPrologue, ADDR__InitPrologue, [&] { overworld::Prologue(gb).load(); });
		return;
	}
	mem[rVBK] = 1;
	mem.temp_bank() = BANK_Cutscenes6Gfx;
	routines.in_bank(BANK_Cutscenes6Gfx, ADDR_Decompress, [&] { home::decompress(gb, ROM(gb, Cutscenes6Gfx), v1Tiles0); });
	mem[rVBK] = 0;
	mem.event_with_cutscene() = event;
	if (const Scene *scene = find_scene(event))
		scene->load(gb);
	else if (event < NUM_EVENTS) // NoInitCutscene
		mem.event_with_cutscene() = 0;
	else if (gb->test.active)
		gb->test.unrealistic = true;
}

void update(GB *gb)
{
	Memory mem(gb, BANK_DoCutsceneFunc);
	home::process_dpad_repeat(gb);
	++mem.scene_frames();
	const uint8_t event = mem.event_with_cutscene();
	if (event == EVENT_PROLOGUE)
		Routines(gb, BANK_DoCutsceneFunc).in_bank(BANK_Prologue, ADDR_Prologue, [&] { overworld::Prologue(gb).update(); });
	else if (const Scene *scene = find_scene(event))
		scene->play(gb);
	else if (gb->test.active) // the asm stops here (debug_nop)
		gb->test.unrealistic = true;
}

} // namespace wl3::cutscenes
