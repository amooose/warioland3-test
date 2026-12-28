// The map's functions (bank2d.asm, _DoOWFunction's NOWFunc_* and the
// like): the events' scenes on each side, step by step (w2d062, its frames
// in wOWFuncCounter). Each is hooked at its own address, so they convert
// one at a time.
#pragma once

#include "map_part.hpp"

namespace wl3::overworld {

class MapFunctions : public MapPart {
public:
	explicit MapFunctions(GB *gb) : MapPart(gb, BANK_NOWFunc_CutTree) {}

	void run(); // _DoOWFunction

	// north
	void cut_tree(); // NOWFunc_CutTree
	void open_gate(); // NOWFunc_OpenGate
	void north_magic_seed(); // NOWFunc_MagicSeed
	void north_summon_snake(); // NOWFunc_SummonSnake
	void fall_leaves(); // NOWFunc_FallLeaves
	void play_music_box(); // NOWFunc_PlayMusicBox
	void crayon(); // NOWFunc_Crayon
	void north_bottom_bar(); // NOWFunc_BottomBar
	void day_night_spell(); // NOWFunc_DayNightSpell
	void prologue(); // NOWFunc_Prologue
	// west
	void rain(); // WOWFunc_Rain
	void clear_tornado(); // WOWFunc_ClearTornado
	void elevator_working(); // WOWFunc_ElevatorWorking
	void west_magic_seed(); // WOWFunc_MagicSeed
	void west_summon_snake(); // WOWFunc_SummonSnake
	void west_earthquake(); // WOWFunc_Earthquake
	void west_volcano(); // WOWFunc_VulcanoEruption
	void red_music_box(); // WOWFunc_RedMusicBox
	// south
	void south_magic_seed(); // SOWFunc_MagicSeed
	void yellow_music_box(); // SOWFunc_YellowMusicBox
	void south_summon_snake(); // SOWFunc_SummonSnake
	void canyon_thunder(); // SOWFunc_CanyonThunder
	void raise_tower(); // SOWFunc_RaiseTower
	void fan(); // SOWFunc_Fan
	void south_earthquake(); // SOWFunc_Earthquake
	void green_music_box(); // SOWFunc_GreenMusicBox
	void explosives(); // SOWFunc_Explosives, EOWFunc_Explosives
	void full_moon(); // SOWFunc_FullMoon
	void send_seeds(); // SOWFunc_SendSeeds
	// east
	void freeze_sea(); // EOWFunc_FreezeSea
	void east_earthquake(); // EOWFunc_Earthquake
	void burn_vines(); // EOWFunc_BurnVines
	void show_warped_void(); // EOWFunc_ShowWarpedVoid
	void raise_pipe(); // EOWFunc_RaisePipe
	void daytime(); // EOWFunc_Daytime
	void form_castle(); // EOWFunc_FormCastle
	void east_volcano(); // EOWFunc_VulcanoEruption
	void finish(); // EndOWFunc
	void shake(); // Func_b71fc
	void rumble(); // Func_b6055
	void update_tornado(); // UpdateOWTornado

private:
	uint8_t step() { return wram_.map_function_step(); }
	void next_step(); // AdvanceOWFunc
	void wait(uint8_t frames); // WaitOWFunc
	void wait_state(uint16_t state, uint8_t value); // WaitOWObjState
	void load_level_name(); // LoadOWSceneLevelName
	void wait_level_name(); // WaitOWSceneLevelNameFadeIn
	uint8_t falling_offset(uint16_t counter); // GetSceneFallingYOffset
	bool move(uint16_t obj, uint16_t data); // ApplyOWMovement; whether still moving

	struct Seed {
		uint8_t land_y, land, landed, grow, grown; // y, then scene object 4's states
	};
	void magic_seed(const Seed &seed);
	struct Snake {
		uint8_t wait; // before the level name
		uint16_t flag; // the notes moving
		uint8_t notes_x; // where the snake comes out
		uint16_t obj; // the snake
		uint8_t state, out_frame;
		int in_frame; // the frame it's back in at (north), or -1
	};
	void summon_snake(const Snake &snake);
	void tile_update(uint16_t data); // Func_b5868
	void rain_pals(); // WOWFunc_Rain.UpdatePals
	void pal_config(uint16_t config, uint8_t reg, uint16_t src);
	void flash(uint16_t colours, uint8_t count); // Func_b69a6
	void load_one_pal(uint8_t bank, uint16_t pals, uint8_t pal);
	void show_button(uint16_t block);
	void shake_steps();
	void start_shaking(uint8_t script);
	void stop_shaking();
	void quake(bool on);
	uint8_t seed_x_offset(uint16_t counter);
	void castle_pals();
	struct Fountain {
		uint16_t flag, state; // the phase (and its frames after), the object's state
		uint8_t start;
		int done; // the object's state when it's up, or -1
	};
	void lava_fountain(const Fountain &fountain);
	void freeze_tiles(uint16_t base, uint16_t offset, uint16_t update, uint16_t attributes);
	void crumble_cliffs();
	void load_pals(uint8_t bank, uint16_t src, uint16_t dest);
	void canyon_flash();
	void bolt_flash();
	void canyon_pals(uint16_t pals);
	void canyon_white();
	void canyon_bolts();
	struct Bob {
		bool zero;
		uint8_t a;
	};
	Bob bob_tower(uint8_t period, uint8_t step_mask);
	bool blow_gusts(uint16_t flag, uint16_t obj);
	struct Place {
		uint8_t y, x, state;
	};
	struct Rock {
		uint16_t flag, obj; // the phase (and a byte after it), the object
		int8_t dx;
		uint8_t phases; // 8, or 2 for a single place
		Place places[4];
	};
	void fly_rock(const Rock &rock);

	void move_leaf(uint16_t flag, uint16_t leaf, uint16_t twin, uint16_t twin_flag, bool sfx);
	void move_twin(uint16_t flag, uint16_t leaf);
};

} // namespace wl3::overworld
