// Holding B on a level (bank20.asm): arrows along its paths.
#pragma once

#include "map_part.hpp"

namespace wl3::overworld {

class PathPreview : public MapPart {
public:
	explicit PathPreview(GB *gb) : MapPart(gb, BANK_Func_81477) {}

	void update(); // Func_81477
	void start_arrows(); // Func_814ec
	void move_arrows(); // Func_8150c

private:
	void next_step(); // Func_814bd
	void swap_arrow(uint8_t index, bool in); // Func_8150c.Func_81576, .Func_81595
	void step_arrow(); // Func_8150c.Func_81615
	uint8_t next_path_leg(); // Func_810fc
	void face_path(); // Func_8150c.Func_816f6
	void copy_trail(uint16_t dest); // Func_8150c.Func_815c1, .Func_815e5
	void hide_trail(uint16_t state); // Func_8150c.Func_81609
	void draw_arrows(); // Func_81714
	void set_wario_oam(uint8_t oam);
};

} // namespace wl3::overworld
