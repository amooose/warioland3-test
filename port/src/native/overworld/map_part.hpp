// What the parts of the overworld share: the map's memory and routines (its
// variables are in WRAM bank 2), and its scene objects.
#pragma once

#include "../menu_object.hpp"
#include "../home/ow.hpp"
#include "../routines.hpp"

#include <initializer_list>

namespace wl3::overworld {

class MapPart {
protected:
	// bank: where the part's code is, and its ROM data
	MapPart(GB *gb, uint8_t bank) : gb_(gb), mem_(gb, bank), routines_(gb, bank) {}

	// Starts a scene object's state (its animation from the beginning)
	static void set_state(SceneObject obj, uint8_t state) { obj.start(state); }
	// The scene objects, 1 to 15; 0 is the "current" one's place, used as
	// one more
	SceneObject object(int n) const { return scene_objects_.object(n); }
	SceneObject cur_object() const { return object(0); }
	// ApplyOWMovement(_Mirrored): obj's next step along the ROM's movement
	// data; whether still moving
	bool move(SceneObject obj, uint16_t data, bool mirrored = false)
	{
		return !home::apply_ow_movement(gb_, obj, data, mirrored, mem_.code_bank()).finished;
	}
	void set_wario_state(uint8_t state); // scene Wario's

	template <class F>
	void without_interrupts(F fn)
	{
		const home::WithoutInterrupts critical(gb_);
		fn();
	}

	void set_vram1(bool on) { display_.use_vram(on ? 1 : 0); }
	void decompress(uint8_t bank, uint16_t src, wl3::Place dest, bool vram1 = false)
	{
		if (vram1)
			set_vram1(true);
		game_.temp_bank() = bank;
		home::decompress(gb_, RomPtr(gb_, bank, src), dest);
		if (vram1)
			set_vram1(false);
	}

	GB *gb_;
	Memory mem_;
	state::Animation animation_{gb_};
	state::Collection collection_{gb_};
	state::Game game_{gb_};
	state::Input input_{gb_};
	state::Map map_{gb_};
	state::MapBars map_bars_{gb_};
	state::MapPals map_pals_{gb_};
	state::MapPath map_path_{gb_};
	state::MapWario map_wario_{gb_};
	state::Progress progress_{gb_};
	state::SceneObjects scene_objects_{gb_};
	state::SceneWario scene_wario_{gb_};
	state::Screen screen_{gb_};
	state::Sound sound_{gb_};
	state::Sprites sprites_state_{gb_};
	state::Temple temple_{gb_};
	state::Text text_{gb_};
	state::VBlank vblank_{gb_};
	Display display_{gb_};
	Routines routines_;
};

} // namespace wl3::overworld
