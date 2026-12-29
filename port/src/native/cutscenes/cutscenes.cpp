// Runs the overworld's event cutscenes (bank27.asm). See cutscenes.hpp.
#include "cutscenes.hpp"

#include "../home/ow.hpp"
#include "../home/system.hpp"
#include "../overworld/prologue.hpp"
#include "cutscene.hpp"
#include "../data/named.hpp"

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
	const state::Progress progress(gb);
	const state::VBlank vblank(gb);
	const state::Game game(gb);
	Routines routines(gb, rom::DO_CUTSCENE_FUNC_BANK);
	const uint8_t event = progress.cur_event();
	vblank.lcdc_flags_to_flip() = 0;
	routines.clear_virtual_oam();
	if (event == EVENT_PROLOGUE) {
		progress.event_with_cutscene() = event;
		overworld::Prologue(gb).load();
		return;
	}
	Display(gb).use_vram(1);
	game.temp_bank() = rom::CUTSCENES6_GFX.bank;
	home::decompress(gb, rom::CUTSCENES6_GFX.at(gb), v1Tiles0);
	Display(gb).use_vram(0);
	progress.event_with_cutscene() = event;
	if (const Scene *scene = find_scene(event))
		scene->load(gb);
	else if (event < NUM_EVENTS) // NoInitCutscene
		progress.event_with_cutscene() = 0;
	else
		impossible(gb);
}

void update(GB *gb)
{
	const state::Map map(gb);
	const state::Progress progress(gb);
	home::process_dpad_repeat(gb);
	++map.scene_frames();
	const uint8_t event = progress.event_with_cutscene();
	if (event == EVENT_PROLOGUE)
		overworld::Prologue(gb).update();
	else if (const Scene *scene = find_scene(event))
		scene->play(gb);
	else // the asm stops here (debug_nop)
		impossible(gb);
}

} // namespace wl3::cutscenes
