// Holding B on a level (bank20.asm): arrows along its paths.
#pragma once

#include "map_part.hpp"
#include "../data/overworld/path_preview.hpp"

namespace wl3::overworld {

class PathPreview : public MapPart {
public:
	explicit PathPreview(GB *gb) : MapPart(gb, code::PATH_PREVIEW) {}

	void update(); // Func_81477
	void start_arrows(); // Func_814ec
	void move_arrows(); // Func_8150c

private:
	void next_step(); // Func_814bd
	void swap_arrow(uint8_t index, bool in); // Func_8150c.Func_81576, .Func_81595
	void step_arrow(); // Func_8150c.Func_81615
	uint8_t next_path_leg(); // Func_810fc
	void face_path(); // Func_8150c.Func_816f6
	void copy_trail(int first); // Func_8150c.Func_815c1, .Func_815e5
	void hide_trail(int first); // Func_8150c.Func_81609
	void draw_arrows(); // Func_81714
	void draw_arrow(SceneObject obj);
	SceneObject arrow() const; // the one being moved; its script_var is its step
	SceneObject arrow(int n) const; // in its slot, 0 to 3
	Little16 &level_paths() const { return map_path_.preview_level_paths(); } // Func_82111
	void set_wario_oam(uint8_t oam);
	state::MapPath map_path_{gb_};
};

} // namespace wl3::overworld
