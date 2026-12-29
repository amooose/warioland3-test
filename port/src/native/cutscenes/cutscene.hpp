// One of the overworld's event cutscenes (bank27.asm): a list of steps and
// the scene objects they move. Each is a class of its own, in the file of its
// name; cutscenes.cpp picks the one of the event.
#pragma once

#include "../routines.hpp"
#include "../data/named.hpp"

#include <initializer_list>

namespace wl3::cutscenes {

class Cutscene {
public:
	explicit Cutscene(GB *gb) : gb_(gb), mem_(gb, rom::DO_CUTSCENE_FUNC_BANK), routines_(gb, rom::DO_CUTSCENE_FUNC_BANK) {}
	virtual ~Cutscene() = default;

	virtual void load() = 0; // its graphics, palettes and first objects
	virtual void play() = 0; // a frame of it

protected:

	// its objects, 1 to 15
	SceneObject object(int n) const { return scene_objects_.object(n); }

	// the steps' helpers
	uint8_t frame() { return map_.scene_frames(); } // [bc] in the asm
	void advance(); // AdvanceCutsceneFunc
	void wait(uint8_t frames); // WaitCutsceneFunc
	void end(uint8_t frames); // EndCutscene
	void finish(); // Func_9cd16: the cutscene's over
	void place(SceneObject obj, uint8_t y, uint8_t x, uint8_t state); // Func_9ccf9
	static void set_state(SceneObject obj, uint8_t state) { obj.start(state); } // SetSceneObjState
	void stop_sfx();
	// obj up a pixel (and dx across): the whoosh (Func_9ce1f) at y sound_at,
	// the next step at stop_at
	void rise(SceneObject obj, uint8_t sound_at, uint8_t stop_at, uint8_t dx = 0);
	void whiten(); // Func_9cd8d: to white, then the next step
	void fade(); // Func_84fff: to the palettes to load, then the next step
	// the palettes shown now (Func_9cd74), and pals to fade to; the next step
	void next_fade(uint8_t bank, uint16_t pals);
	void set_bg_pals_to_load(); // Func_9cd40: wTempPals1 to the BG palettes
	void set_ob_pals_to_load(); // Func_9cd5a: wTempPals2 to the OB palettes
	void copy_far(uint8_t bank, uint16_t src, Place dest, uint8_t count); // CopyFarBytes
	void shake_screen(); // Func_9cdcd: the screen shakes up and down, less and less
	// the init functions' loading
	void decompress(uint8_t bank, uint16_t src, Place dest, bool vram1 = false);
	void load_pals1(uint8_t bank, uint16_t pals); // LoadFarPalsToTempPals1
	void load_pals2(uint8_t bank, uint16_t pals); // LoadFarPalsToTempPals2

	// the scene objects' animation
	uint16_t frameset(uint16_t table, uint8_t state); // Func_9f0a5
	SceneObject animate(SceneObject obj, uint16_t frameset, uint8_t bank = ANIMATION_BANK); // Func_9f0ae
	bool next_state_when_done(SceneObject obj, uint8_t next); // Func_9f0d0
	void draw(SceneObject obj, uint16_t oam, uint8_t bank = ANIMATION_BANK); // Func_9f0bc
	// a second or third sprite with obj, kept in the current object's place
	enum Shadow { SHADOW_1, SHADOW_2 };
	void draw_shadow(SceneObject obj, Shadow shadow, uint8_t y_check, uint8_t frame); // Func_9fb53
	// a sound looping every period frames, counted in counter (an script_var)
	void loop_sound(uint8_t &counter, uint8_t period, uint16_t sfx);
	// the sound when counter reaches period, then from 0 again
	void periodic_sound(uint8_t &counter, uint8_t period, uint16_t sfx);
	// the plain animation routines: each object by its state's frameset
	void animate_all(std::initializer_list<SceneObject> objects, uint16_t framesets, uint16_t oam);
	// the same, with states that go on to the next when their animation ends
	struct Next {
		uint8_t from, to;
	};
	void animate_all(std::initializer_list<SceneObject> objects, uint16_t framesets, uint16_t oam,
		std::initializer_list<Next> next);

	static constexpr uint8_t ANIMATION_BANK = 0x2f;

	// shared by a few cutscenes
	// Cut Tree and Expel Tornado: palettes, graphics and BG maps
	void load_north(uint16_t pals2, uint8_t pals2_bank, void (*load_gfx)(GB *gb));
	void draw_with_shadows(); // Func_9f1f3: object 2 with its shadows
	void move_debris(); // Func_9ea9e, Func_9eab4: object 10 and 11 along their paths

	GB *gb_;
	Memory mem_;
	state::SceneObjects scene_objects_{gb_};
	state::Collection collection_{gb_};
	state::Game game_{gb_};
	state::Map map_{gb_};
	state::MapPals map_pals_{gb_};
	state::Screen screen_{gb_};
	state::Sound sound_{gb_};
	state::VBlank vblank_{gb_};
	Display display_{gb_};
	Routines routines_;
};

// How cutscenes.cpp runs a cutscene class: made anew each frame, as all its
// state is in RAM
struct Scene {
	void (*load)(GB *gb);
	void (*play)(GB *gb);
};

template <class T, auto... args>
constexpr Scene scene()
{
	return {[](GB *gb) { T(gb, args...).load(); }, [](GB *gb) { T(gb, args...).play(); }};
}

extern const Scene cut_tree, open_north_gate, expel_tornado, rainstorm, fix_elevator,
	yellow_music_box, blue_music_box, green_music_box, red_music_box, gold_music_box,
	plant_seeds, raise_tower, blow_mist, summon_snakes, freeze_sea,
	summon_lightning, foot_stone, purify_water, reveal_castle, summon_sun,
	explode_bombs, leaves_fall, treasure_map, open_tree_mouth, place_cart_wheels,
	make_wire, raise_ice_blocks, torch_forest, reveal_warped_void, raise_pipe,
	remove_warps, collect_demons_blood, open_paragoom_cage, place_propeller, feed_octohon,
	open_sky_door, extinguish_fire, place_brick, spray_iron_wall, mix_chemicals,
	cut_baloon, reveal_dark_room, summon_moon, open_crater_hole, drill_holes,
	volcano_eruption, open_blue_snake_door, open_golden_snake_door;

} // namespace wl3::cutscenes
