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

// Only farcalled, by UpdateCutscene, which then calls ClearUnusedVirtualOAM.
PORT_EX(DoCutsceneFunc, 0, ALL_REGISTERS) { wl3::cutscenes::update(gb); }
// _InitCutscene calls it, and loads every register it uses after.
PORT_EX(InitEventCutscene, 0, ALL_REGISTERS) { wl3::cutscenes::load(gb); }

// The cutscenes' own routines and shared helpers, all in their classes.
PORT_COVERED(AdvanceCutsceneFunc);
PORT_COVERED(NoInitCutscene);
PORT_COVERED(Cutscene02Func);
PORT_COVERED(Cutscene03Func);
PORT_COVERED(Cutscene04Func);
PORT_COVERED(Cutscene06Func);
PORT_COVERED(Cutscene07Func);
PORT_COVERED(Cutscene08Func);
PORT_COVERED(Cutscene09Func);
PORT_COVERED(Cutscene0aFunc);
PORT_COVERED(Cutscene0cFunc);
PORT_COVERED(Cutscene0dFunc);
PORT_COVERED(Cutscene0eFunc);
PORT_COVERED(Cutscene10Func);
PORT_COVERED(Cutscene11Func);
PORT_COVERED(Cutscene13Func);
PORT_COVERED(Cutscene14Func);
PORT_COVERED(Cutscene15Func);
PORT_COVERED(Cutscene17Func);
PORT_COVERED(Cutscene18Func);
PORT_COVERED(Cutscene19Func);
PORT_COVERED(Cutscene1bFunc);
PORT_COVERED(Cutscene1dFunc);
PORT_COVERED(Cutscene1eFunc);
PORT_COVERED(Cutscene1fFunc);
PORT_COVERED(Cutscene21Func);
PORT_COVERED(Cutscene22Func);
PORT_COVERED(Cutscene24Func);
PORT_COVERED(Cutscene25Func);
PORT_COVERED(Cutscene27Func);
PORT_COVERED(Cutscene30Func);
PORT_COVERED(Cutscene37Func);
PORT_COVERED(Cutscene38Func);
PORT_COVERED(Cutscene39Func);
PORT_COVERED(Cutscene3aFunc);
PORT_COVERED(Cutscene3cFunc);
PORT_COVERED(Cutscene3dFunc);
PORT_COVERED(Cutscene43Func);
PORT_COVERED(Cutscene44Func);
PORT_COVERED(Cutscene49Func);
PORT_COVERED(Cutscene4aFunc);
PORT_COVERED(Cutscene4cFunc);
PORT_COVERED(Cutscene4eFunc);
PORT_COVERED(Cutscene4fFunc);
PORT_COVERED(Cutscene51Func);
PORT_COVERED(Cutscene54Func);
PORT_COVERED(Cutscene55Func);
PORT_COVERED(Cutscene56Func);
PORT_COVERED(Cutscene57Func);
PORT_COVERED(Cutscene58Func);
PORT_COVERED(EndCutscene);
PORT_COVERED(EndCutsceneDelay_100Frames);
PORT_COVERED(EndCutsceneDelay_120Frames);
PORT_COVERED(EndCutsceneDelay_20Frames);
PORT_COVERED(EndCutsceneDelay_40Frames);
PORT_COVERED(EndCutsceneDelay_60Frames);
PORT_COVERED(EndCutsceneDelay_80Frames);
PORT_COVERED(Func_9c25f);
PORT_COVERED(Func_9ccf9);
PORT_COVERED(Func_9cd16);
PORT_COVERED(Func_9cd40);
PORT_COVERED(Func_9cd5a);
PORT_COVERED(Func_9cd8d);
PORT_COVERED(Func_9cd9d);
PORT_COVERED(Func_9cdad);
PORT_COVERED(Func_9cdbd);
PORT_COVERED(Func_9cdcd);
PORT_COVERED(Func_9ce1f);
PORT_COVERED(Func_9d01a);
PORT_COVERED(Func_9d0e6);
PORT_COVERED(Func_9d158);
PORT_COVERED(Func_9d536);
PORT_COVERED(Func_9d64b);
PORT_COVERED(Func_9d6f0);
PORT_COVERED(Func_9da0e);
PORT_COVERED(Func_9db85);
PORT_COVERED(Func_9dc6a);
PORT_COVERED(Func_9ded4);
PORT_COVERED(Func_9e018);
PORT_COVERED(Func_9e2b8);
PORT_COVERED(Func_9e438);
PORT_COVERED(Func_9e4ae);
PORT_COVERED(Func_9e5a1);
PORT_COVERED(Func_9e655);
PORT_COVERED(Func_9e6ef);
PORT_COVERED(Func_9e79a);
PORT_COVERED(Func_9e855);
PORT_COVERED(Func_9e91a);
PORT_COVERED(Func_9ea9e);
PORT_COVERED(Func_9eab4);
PORT_COVERED(Func_9f0a5);
PORT_COVERED(Func_9f0ae);
PORT_COVERED(Func_9f0b5);
PORT_COVERED(Func_9f0bc);
PORT_COVERED(Func_9f0c1);
PORT_COVERED(Func_9f0c6);
PORT_COVERED(Func_9f0cb);
PORT_COVERED(Func_9f0d0);
PORT_COVERED(Func_9f0e0);
PORT_COVERED(Func_9f11e);
PORT_COVERED(Func_9f146);
PORT_COVERED(Func_9f174);
PORT_COVERED(Func_9f1d8);
PORT_COVERED(Func_9f1f3);
PORT_COVERED(Func_9f225);
PORT_COVERED(Func_9f244);
PORT_COVERED(Func_9f2a2);
PORT_COVERED(Func_9f2cd);
PORT_COVERED(Func_9f2f3);
PORT_COVERED(Func_9f323);
PORT_COVERED(Func_9f340);
PORT_COVERED(Func_9f367);
PORT_COVERED(Func_9f38d);
PORT_COVERED(Func_9f3cd);
PORT_COVERED(Func_9f3ee);
PORT_COVERED(Func_9f423);
PORT_COVERED(Func_9f49c);
PORT_COVERED(Func_9f508);
PORT_COVERED(Func_9f547);
PORT_COVERED(Func_9f5a0);
PORT_COVERED(Func_9f607);
PORT_COVERED(Func_9f638);
PORT_COVERED(Func_9f6a2);
PORT_COVERED(Func_9f6f8);
PORT_COVERED(Func_9f73b);
PORT_COVERED(Func_9f75c);
PORT_COVERED(Func_9f7a2);
PORT_COVERED(Func_9f7bb);
PORT_COVERED(Func_9f7dc);
PORT_COVERED(Func_9f821);
PORT_COVERED(Func_9f857);
PORT_COVERED(Func_9f86a);
PORT_COVERED(Func_9f8da);
PORT_COVERED(Func_9f91f);
PORT_COVERED(Func_9f991);
PORT_COVERED(Func_9f9c1);
PORT_COVERED(Func_9f9f5);
PORT_COVERED(Func_9fa48);
PORT_COVERED(Func_9fab4);
PORT_COVERED(Func_9faea);
PORT_COVERED(Func_9fb4c);
PORT_COVERED(Func_9fb53);
PORT_COVERED(Func_9fb61);
PORT_COVERED(Func_9fb6c);
PORT_COVERED(Func_9fb75);
PORT_COVERED(Func_9fb7e);
PORT_COVERED(Func_9fb87);
PORT_COVERED(Func_9fb97);
PORT_COVERED(Func_9fba0);
PORT_COVERED(Func_9fba9);
PORT_COVERED(Func_9fbfa);
PORT_COVERED(Func_9fc1d);
PORT_COVERED(InitCutscene02);
PORT_COVERED(InitCutscene03);
PORT_COVERED(InitCutscene04);
PORT_COVERED(InitCutscene06);
PORT_COVERED(InitCutscene07);
PORT_COVERED(InitCutscene08);
PORT_COVERED(InitCutscene09);
PORT_COVERED(InitCutscene0a);
PORT_COVERED(InitCutscene0c);
PORT_COVERED(InitCutscene0d);
PORT_COVERED(InitCutscene0e);
PORT_COVERED(InitCutscene10);
PORT_COVERED(InitCutscene11);
PORT_COVERED(InitCutscene13);
PORT_COVERED(InitCutscene14);
PORT_COVERED(InitCutscene15);
PORT_COVERED(InitCutscene17);
PORT_COVERED(InitCutscene18);
PORT_COVERED(InitCutscene19);
PORT_COVERED(InitCutscene1b);
PORT_COVERED(InitCutscene1d);
PORT_COVERED(InitCutscene1e);
PORT_COVERED(InitCutscene1f);
PORT_COVERED(InitCutscene21);
PORT_COVERED(InitCutscene22);
PORT_COVERED(InitCutscene24);
PORT_COVERED(InitCutscene25);
PORT_COVERED(InitCutscene27);
PORT_COVERED(InitCutscene30);
PORT_COVERED(InitCutscene37);
PORT_COVERED(InitCutscene38);
PORT_COVERED(InitCutscene39);
PORT_COVERED(InitCutscene3a);
PORT_COVERED(InitCutscene3c);
PORT_COVERED(InitCutscene3d);
PORT_COVERED(InitCutscene43);
PORT_COVERED(InitCutscene44);
PORT_COVERED(InitCutscene49);
PORT_COVERED(InitCutscene4a);
PORT_COVERED(InitCutscene4c);
PORT_COVERED(InitCutscene4e);
PORT_COVERED(InitCutscene4f);
PORT_COVERED(InitCutscene51);
PORT_COVERED(InitCutscene54);
PORT_COVERED(InitCutscene55);
PORT_COVERED(InitCutscene56);
PORT_COVERED(InitCutscene57);
PORT_COVERED(InitCutscene58);
PORT_COVERED(OWCutTree);
PORT_COVERED(StartCutsceneDelay);
PORT_COVERED(WaitCutsceneFunc);
