// The epilogue (bank2b.asm, _InitEpilogue and Func_af13c). See
// overworld.hpp.
#include "epilogue.hpp"
#include "../title/title.hpp"
#include "temple_notes.hpp"
#include "scene_wario.hpp"
#include "scene_sprites.hpp"
#include "palettes.hpp"
#include "prologue.hpp"
#include "scene_common.hpp"
#include "overworld.hpp"
#include "../engine/states.hpp"
#include "../data/overworld/epilogue.hpp"

namespace wl3::overworld {

void Epilogue::far_pals(uint8_t bank, uint16_t src, uint8_t *dest)
{
	home::copy_far_bytes(gb_, bank, src, dest, 8 * PAL_SIZE);
}

// _InitEpilogue: the epilogue's graphics (the crowd, the old man and the
// enemies Wario turned back) and the old man's thanks
void Epilogue::init()
{
	routines_.disable_lcd();
	home::fill_bg_map0(gb_, 0x7f);
	routines_.clear_virtual_oam();
	stop_music2(gb_);
	display_.scroll_to(0, 0);
	SceneCommon(gb_).set_vblank();
	SceneCommon(gb_).clear_scene_ram();
	SceneCommon(gb_).clear_scene_objs();
	for (uint8_t *pals : {screen_.bg_pals(), screen_.ob_pals()}) {
		home::fill(gb_, pals, 0, 8 * PAL_SIZE);
	}
	decompress(rom::EPILOGUE_GFX.bank, rom::EPILOGUE_GFX.addr, v0Tiles0, false);
	decompress(rom::FONT_GFX.bank, rom::FONT_GFX.addr, v1Tiles0, true);
	display_.use_vram(1);
	routines_.copy_bc(v0Tiles1, map_.attributes(), 0x50 * TILE_SIZE);
	home::copy_far_bytes(gb_, rom::EPILOGUE_STAR_GFX.bank, rom::EPILOGUE_STAR_GFX.addr, v1Tiles1 + 0x40 * TILE_SIZE, 0x00);
	display_.use_vram(0);
	decompress(rom::SPEARHEAD_GFX.bank, rom::SPEARHEAD_GFX.addr, v1Tiles0, true);
	decompress(rom::HAMMER_BOT_GFX.bank, rom::HAMMER_BOT_GFX.addr, v1Tiles0 + 0x40 * TILE_SIZE, true);
	decompress(rom::DOUGHNUTEER_GFX.bank, rom::DOUGHNUTEER_GFX.addr, v1Tiles1, true);
	decompress(rom::EPILOGUE_TRANSFORMATION_ATTRMAP.bank, rom::EPILOGUE_TRANSFORMATION_ATTRMAP.addr, v1BGMap0, true);
	decompress(rom::EPILOGUE_TRANSFORMATION_TILEMAP.bank, rom::EPILOGUE_TRANSFORMATION_TILEMAP.addr, v0BGMap0, false);
	decompress(rom::PROLOGUE_ATTRMAP.bank, rom::PROLOGUE_ATTRMAP.addr, v1BGMap1, true);
	decompress(rom::PROLOGUE_TILEMAP.bank, rom::PROLOGUE_TILEMAP.addr, v0BGMap1, false);
	SceneCommon(gb_).fill_cleared_text_buffer();
	decompress(rom::TEXT_JP_OLD_MAN_THANK_YOU.bank,
		progress_.language() ? rom::TEXT_EN_OLD_MAN_THANK_YOU : rom::TEXT_JP_OLD_MAN_THANK_YOU.addr, text_.scene_text(), false);
	scene_step() = 0;
	scene_frames() = 0;
	map_pals_.config1_total_steps() = 0;
	map_pals_.config2_total_steps() = 0;
	uint8_t lcdc = LCDC_BG_ON | LCDC_OBJ_ON | LCDC_OBJ_16 | LCDC_WIN_9C00 | LCDC_ON;
	display_.show(static_cast<uint8_t>(lcdc ^ collection_.row()));
	collection_.row() = 0;
	++game_.sub_state();
}

// Func_af13c: a frame of the epilogue
void Epilogue::update()
{
	step();
	SceneSprites(gb_).epilogue_front_objs();
	SceneWario(gb_).update();
	SceneSprites(gb_).epilogue_back_objs();
	routines_.clear_unused_virtual_oam();
}

// .Func_af41c: the fade (Func_84e43) done
void Epilogue::wait_fade()
{
	Palettes(gb_).fade();
	if (!map_pals_.config1_total_steps())
		next_sub();
}

// The HDMA of a block (.asm_af1f2): in OldMan1Gfx's bank
void Epilogue::hdma(uint8_t bank, uint8_t vram_bank, uint16_t src, uint8_t dest_hi, uint8_t mode)
{
	vblank_.hdma_dest_vram_bank() = vram_bank;
	vblank_.hdma_bank() = bank;
	vblank_.scene_tiles().set(src, static_cast<uint16_t>(dest_hi << 8), mode);
	next_step();
}

// .Func_af1bd: the epilogue's palettes, from the current ones
void Epilogue::load_pals()
{
	SceneCommon(gb_).copy_temp_pals();
	far_pals(pals::LOAD.bank, pals::LOAD.addr, screen_.bg_pals());
	far_pals(pals::LOAD_2.bank, pals::LOAD_2.addr, screen_.ob_pals());
}

// .Func_af1db: the gifts' palettes
void Epilogue::load_gift_pals()
{
	routines_.copy(PALS_AF35E, screen_.ob_pals(4), 3 * PAL_SIZE);
}

// Func_af13c.Func_af14c: the epilogue's steps
void Epilogue::step()
{
	crowd();
	++scene_frames();
	switch (scene_step()) {
	case 0: next_step(); return;
	case 1: wait(0x3c); return; // .Func_af197
	case 2: // .Func_af19c: the old man
		object(9).y() = 0x60;
		object(9).x() = 0x50;
		set_state(object(9), 0x18);
		load_pals();
		load_gift_pals();
		map_pals_.config1_total_steps() = 0;
		map_pals_.config2_total_steps() = 0;
		next_step();
		return;
	case 3: case 13: case 27: SceneCommon(gb_).fade(); return;
	case 4: music_boxes(); return; // .Func_af7af
	case 5: case 23: case 29: // .Func_af2d0: to black
		temple_.prologue_fade() = 0;
		map_pals_.config1_total_steps() = 0;
		map_pals_.config2_total_steps() = 0;
		next_step();
		return;
	case 6: case 24: SceneCommon(gb_).prologue_fade(); return;
	// the crowd's graphics, by HDMA
	case 7: hdma(rom::OLD_MAN1_GFX.bank, 0, rom::OLD_MAN1_GFX.addr, (v0Tiles1 >> 8) - 0x80, 0x40 - 1); return;
	case 8: hdma(rom::OLD_MAN1_GFX.bank, 1, rom::OLD_MAN2_GFX, (v1Tiles0 >> 8) - 0x80, 0x80 - 1); return;
	case 9: hdma(rom::OLD_MAN1_GFX.bank, 0, rom::EPILOGUE_CROWD_TILEMAP, (v0BGMap0 >> 8) - 0x80, 18 * 2 - 1); return;
	case 10: hdma(rom::OLD_MAN1_GFX.bank, 1, rom::EPILOGUE_CROWD_ATTRMAP, (v1BGMap0 >> 8) - 0x80, 18 * 2 - 1); return;
	case 11: hdma(rom::OLD_MAN1_GFX.bank, 1, mem_.address(map_.attributes()), (v1Tiles1 >> 8) - 0x80, 0x50 - 1); return;
	case 12: crowd_start(); return; // .Func_af23e
	case 14: transformation(); return; // .Func_af741
	case 15: SceneCommon(gb_).init_text(); return;
	case 16: SceneCommon(gb_).print_page(); return;
	case 17: wait(0x1e); return; // .Func_af2bc
	case 18: SceneCommon(gb_).load_page(); return;
	case 19: SceneCommon(gb_).wait_for_a(); return;
	case 20: // .Func_af2c1: the old man's thanks
		SceneCommon(gb_).print_without_header();
		old_man_talks();
		if (text_.line() == 0x80)
			next_step();
		return;
	case 21: SceneCommon(gb_).next_page(); return;
	case 22: leave_on_gift(); return; // .Func_af670
	case 25: // .Func_af2df
		hdma(rom::PROLOGUE_BACKGROUND_GFX.bank, 0, rom::PROLOGUE_BACKGROUND_GFX.addr, (v0Tiles2 >> 8) - 0x80, 0x80 - 1);
		return;
	case 26: // .Func_af2f2: the castle
		object(9).y() = 0x3c;
		object(9).x() = 0xb2;
		set_state(object(9), 0x13);
		scene_objects_.owui_obj1_y_coord() = 0x3c;
		scene_objects_.owui_obj1_x_coord() = 0xc8;
		set_wario_state(0x1c);
		for (int n = 10; n <= 13; n++)
			object(n).state() = 0;
		collection_.row() = 0x08;
		SceneCommon(gb_).copy_temp_pals();
		far_pals(pals::STEP.bank, pals::STEP.addr, screen_.bg_pals());
		far_pals(pals::LOAD_2.bank, pals::LOAD_2.addr, screen_.ob_pals());
		map_pals_.config1_total_steps() = 0;
		map_pals_.config2_total_steps() = 0;
		next_step();
		return;
	case 28: thrown_out(); return; // .Func_af436
	case 30: // .Func_af34a: a fade step every 4 frames
		if (!(scene_frames() & 0x03))
			SceneCommon(gb_).prologue_fade();
		return;
	case 31: // .Func_af353
		if (scene_frames() >= 0x3c)
			++game_.sub_state();
		return;
	default:
		impossible(gb_);
		return;
	}
}

// .Func_af8bc: the crowd's enemies walking right, while the first walks
void Epilogue::crowd()
{
	if (object(10).state() != 0x1b)
		return;
	static constexpr struct {
		int obj;
		uint8_t state, mask;
	} WALKERS[] = {
		{10, 0x1b, 0x03}, // .Func_af8d0
		{11, 0x1c, 0x07}, // .Func_af8dc
		{12, 0x1b, 0x03}, // .Func_af8ef
		{13, 0x1c, 0x07}, // .Func_af902
	};
	for (const auto &w : WALKERS) {
		if (object(w.obj).state() != w.state || (game_.global_counter() & w.mask))
			continue;
		++object(w.obj).x();
	}
}

// .Func_af23e: the crowd scene: Wario and four enemies
void Epilogue::crowd_start()
{
	display_.scroll_to(SCREEN_WIDTH_PX, 0);
	scene_objects_.owui_obj1_y_coord() = 0x60;
	scene_objects_.owui_obj1_x_coord() = 0x5c;
	scene_objects_.owui_obj2_y_coord() = 0xff;
	set_wario_state(0x0c);
	static constexpr struct {
		int obj;
		uint8_t y, x, state;
	} ENEMIES[] = {
		{10, 0x30, 0x00, 0x1b}, {11, 0x35, 0x20, 0x1c},
		{12, 0x32, 0x70, 0x1b}, {13, 0x38, 0xc0, 0x1c},
	};
	for (const auto &e : ENEMIES) { // .Func_af2ab
		object(e.obj).y() = e.y;
		object(e.obj).x() = e.x;
		set_state(object(e.obj), e.state);
	}
	far_pals(pals::LOAD.bank, pals::LOAD.addr, screen_.bg_pals());
	far_pals(pals::LOAD.bank, pals::LOAD_2.addr, screen_.ob_pals());
	map_pals_.config1_total_steps() = 0;
	map_pals_.config2_total_steps() = 0;
	sub_step() = 0;
	sub_frames() = 0;
	next_step();
}

// .Func_af376: the old man's mouth and gestures by the text's page and
// line (by language), at each line's first character
void Epilogue::old_man_talks()
{
	if (!text_.pending_char_dest().lo() || text_.line_pos() != 1)
		return;
	uint8_t page = temple_.pal_fade7_colour3_red_unk1();
	uint8_t line = temple_.pal_fade7_colour3_red_sign();
	auto talk = [&] { // .asm_af3bf
		if (line == 1)
			set_state(object(9), 0x0b);
	};
	auto gesture = [&](uint8_t state, uint8_t at_line) { // .asm_af3d0 / .asm_af3ea
		if (line == at_line)
			set_state(object(9), state);
		else if (at_line != 1) // (on line 1's, only then)
			talk();
	};
	if (!progress_.language()) { // japanese
		switch (page) {
		case 0x01: gesture(0x10, 1); return;
		case 0x04: gesture(0x0c, 1); return;
		case 0x05: gesture(0x0d, 2); return;
		case 0x07: gesture(0x0e, 2); return;
		case 0x0a: gesture(0x10, 2); return;
		case 0x0b: gesture(0x0c, 3); return;
		}
	} else {
		switch (page) {
		case 0x01: gesture(0x10, 1); return;
		case 0x04: gesture(0x0c, 1); return;
		case 0x05: gesture(0x0d, 1); return;
		case 0x08: gesture(0x0e, 2); return;
		case 0x0b: gesture(0x10, 1); return;
		case 0x0c: gesture(0x0c, 1); return;
		}
	}
	talk();
}

// .Func_af7af: the music boxes' tune, each box's light (the attributes'
// palette) and the old man's gestures between
void Epilogue::music_boxes()
{
	auto boxes = [this](uint8_t attributes, bool started) { // .asm_af7ff
		for (int n : {5, 6, 7, 8, 1})
			object(n).attributes() = attributes;
		if (started) {
			temple_.music_boxes_step() = 0x01;
			next_sub();
		}
	};
	auto turn = [this](uint8_t state, uint8_t dx) { // .Func_af82d and the like
		set_state(object(9), state);
		object(9).x() -= dx;
		object(1).state() = 0; // .asm_af839
		load_pals();
		next_sub();
	};
	auto face = [this](uint8_t state, uint8_t x) { // .Func_af843 / .Func_af871
		if (sub_frames() < 0x50)
			return;
		set_state(object(9), state);
		object(9).x() = x;
		load_gift_pals();
		SceneCommon(gb_).set_pal_config(map_pals_.objects(), tables::MUSIC_BOXES);
		next_sub();
	};

	TempleNotes(gb_).update_notes();
	uint8_t s = sub_step();
	++sub_frames();
	switch (s) {
	case 0: // .Func_af7ee
		play_music2(gb_, MUSIC_EPILOGUE);
		next_sub();
		return;
	case 1: boxes(0x04, true); return; // .Func_af7fd
	case 2: case 8: case 14: // .Func_af816: once the light's down
		if (object(1).y() < 0x50)
			return;
		play_sfx(gb_, SFX_0EB);
		SceneCommon(gb_).copy_temp_pals();
		SceneCommon(gb_).white_pals(screen_.ob_pals());
		next_sub();
		return;
	case 3: case 5: case 9: case 11: case 15: case 17: wait_fade(); return;
	case 4: turn(0x02, 1); return;
	case 6: face(0x19, 0x48); return;
	case 7: boxes(0x00, true); return; // .Func_af860
	case 10: turn(0x03, 1); return; // .Func_af863
	case 12: face(0x1a, 0x58); return;
	case 13: boxes(0x03, true); return; // .Func_af88e
	case 16: turn(0x04, 2); return; // .Func_af893
	case 18: // .Func_af8a2
		if (sub_frames() >= 0x50)
			next_sub();
		return;
	case 19: // .Func_af8a9
		boxes(0x00, false);
		end_sub();
		return;
	default:
		impossible(gb_);
		return;
	}
}

// .Func_af741: the transformation: the old man walks off right, the
// screen scrolls after him, and he turns back
void Epilogue::transformation()
{
	auto walk = [this] { // .Func_af7a7
		uint8_t &x = object(9).x();
		++x;
		return static_cast<uint8_t>(x & 0xfe);
	};
	uint8_t s = sub_step();
	uint8_t frames = ++sub_frames();
	switch (s) {
	case 0: // .Func_af755
		if (frames < 0x3c)
			return;
		set_state(object(9), 0x08);
		object(9).y() = 0x60;
		object(9).x() = 0x80;
		next_sub();
		return;
	case 1: // .Func_af76c
		if (walk() == 0xe0)
			next_sub();
		return;
	case 2: { // .Func_af775
		walk();
		uint8_t &scx = screen_.scx();
		++scx;
		if (scx)
			return;
		set_state(object(9), 0x09);
		next_sub();
		return;
	}
	case 3: // .Func_af788
		if (frames < 0x1e)
			return;
		set_state(object(9), 0x06);
		next_sub();
		return;
	case 4: // .Func_af797
		if (object(9).state() == 0x0a)
			next_sub();
		return;
	case 5: // .Func_af7a0
		if (frames >= 0x3c)
			end_sub();
		return;
	default:
		impossible(gb_);
		return;
	}
}

// .Func_af670: Wario takes his gift (A) and the old man flies off
void Epilogue::leave_on_gift()
{
	Prologue(gb_).wario_flicker(); // Func_ae523
	uint8_t s = sub_step();
	uint8_t frames = ++sub_frames();
	switch (s) {
	case 0: // .Func_af68b: the text arrow
		if (frames < 0x1e)
			return;
		set_state(object(1), 0x01);
		next_sub();
		return;
	case 1: // .Func_af69a
		if (!(input_.pressed() & (1 << B_PAD_A)))
			return;
		set_state(object(1), 0x00);
		stop_music2(gb_);
		SceneCommon(gb_).clear_textbox();
		set_state(object(9), 0x0f);
		next_sub();
		return;
	case 2: // .Func_af6c1
		if (frames < 0x3c)
			return;
		scene_wario_.flicker_step() = 0x01;
		next_sub();
		return;
	case 3: // .Func_af6cd: the gift, over Wario
		if (frames < 0x28)
			return;
		scene_wario_.flicker_step() = 0x80;
		cur_object().y() = static_cast<uint8_t>(scene_objects_.owui_obj1_y_coord() - 4);
		cur_object().x() = scene_objects_.owui_obj1_x_coord();
		set_state(cur_object(), 0x11);
		next_sub();
		return;
	case 4: // .Func_af6ee
		if (frames < 0x14)
			return;
		set_wario_state(0);
		next_sub();
		return;
	case 5: // .Func_af6f9
		if (frames >= 0x5a)
			next_sub();
		return;
	case 6: { // .Func_af700: the gift rises, slowly then fast
		uint8_t &y = cur_object().y();
		if (y >= 0x50) {
			if (!(frames & 0x03))
				--y;
			return;
		}
		y -= 3;
		if (y < 0x18) {
			cur_object().state() = 0;
			sub_frames() = 0; // Func_ae1ce: the next step
			++sub_step();
			return;
		}
		if (y >= 0x40 || cur_object().state() == 0x12)
			return;
		set_state(cur_object(), 0x12);
		set_state(object(9), 0x0a);
		return;
	}
	case 7: // .Func_af73a
		if (frames >= 0x2d)
			end_sub();
		return;
	default:
		impossible(gb_);
		return;
	}
}

// .Func_af436: Wario is thrown out of the castle (twice, bouncing), takes
// the treasure and walks off
void Epilogue::thrown_out()
{
	bounce_treasure(); // .Func_af60d
	bounce_wario(); // .Func_af57b
	uint8_t s = sub_step();
	uint8_t frames = ++sub_frames();
	auto after = [&](uint8_t wait, uint8_t state) {
		if (frames < wait)
			return;
		set_wario_state(state);
		next_sub();
	};
	auto treasure_at = [this](uint8_t dy, uint8_t dx) { // .asm_af50a
		object(9).y() = static_cast<uint8_t>(scene_objects_.owui_obj1_y_coord() + dy);
		object(9).x() = static_cast<uint8_t>(scene_objects_.owui_obj1_x_coord() + dx);
	};
	switch (s) {
	case 0: // .Func_af466
		temple_.pal_fade2_colour2_green_unk1() = 0;
		scene_wario_.bounce_step() = 0;
		temple_.rock5_action() = 0;
		temple_.pal_fade2_colour4_green_sign() = 0;
		next_sub();
		return;
	case 1: // .Func_af476: Wario thrown
		if (frames < 0x40)
			return;
		scene_wario_.bounce_step() = 0x01;
		play_sfx(gb_, SFX_THROW);
		next_sub();
		return;
	case 2: // .Func_af48a: and the treasure
		if (frames < 0x56)
			return;
		temple_.rock5_action() = 0x01;
		play_sfx(gb_, SFX_THROW);
		next_sub();
		return;
	case 3: // .Func_af49e
		if (scene_wario_.bounce_step() == 0x80 && temple_.rock5_action() == 0x80)
			next_sub();
		return;
	case 4: after(0x3c, 0x05); return; // .Func_af4ad
	case 5: wait_wario(0x02); return; // .Func_af4b9
	case 6: after(0x28, 0x14); return; // .Func_af4be
	case 7: wait_wario(0x0c); return; // .Func_af4ca
	case 8: // .Func_af4cf: he grabs it
		if (frames < 0x2d)
			return;
		set_wario_state(0x0b);
		object(9).script_var() = 0;
		play_sfx(gb_, SFX_GRAB);
		next_sub();
		return;
	case 9: // .Func_af4e7
		if (object(9).script_var() == 0x80 && scene_objects_.owui_obj1_state() == 0x0a)
			next_sub();
		return;
	case 10: // .Func_af4f6: lifting it
		if (frames == 0x04) {
			treasure_at(0xdf, 0xfa);
		} else if (frames == 0x06) {
			treasure_at(0xe0, 0xfb);
		} else if (frames == 0x07) {
			treasure_at(0xe2, 0xfc);
			next_sub();
		}
		return;
	case 11: after(0x32, 0x21); return; // .Func_af528
	case 12: // .Func_af534
		if (scene_objects_.owui_obj1_frame() != 0x0b)
			return;
		play_sfx(gb_, SFX_106);
		next_sub();
		return;
	case 13: wait_wario(0x0a); return; // .Func_af545
	case 14: // .Func_af54a
		if (frames < 0x32)
			return;
		set_wario_state(0x09);
		object(9).script_var() = 0;
		next_sub();
		return;
	case 15: { // .Func_af55a: off left, carrying it
		--scene_objects_.owui_obj1_x_coord(); // Func_aca63
		uint8_t x = scene_objects_.owui_obj1_x_coord();
		object(9).x() = static_cast<uint8_t>(x - 4);
		if (x != 0xf0)
			return;
		scene_objects_.owui_obj1_state() = 0;
		object(9).state() = 0;
		next_sub();
		return;
	}
	case 16: // .Func_af574
		if (frames >= 0x3c)
			end_sub();
		return;
	default:
		impossible(gb_);
		return;
	}
}

// .Func_af57b: Wario's flight (Data_aed06, every frame of 4 but the first)
// and his bounces (wario_bounce_step's steps)
void Epilogue::bounce_wario()
{
	if (temple_.pal_fade2_colour2_green_unk1() && (sub_frames() & 0x03)) {
		if (!move(scene_objects_.ui(1), tables::BOUNCE_WARIO, true))
			temple_.pal_fade2_colour2_green_unk1() = 0;
	}
	uint8_t &action = scene_wario_.bounce_step();
	if (action == 0x80)
		return;
	auto next = [&] { // .asm_af5bc
		++action;
		scene_wario_.bounce_frames() = 0;
	};
	switch (action) {
	case 0: return;
	case 1: // .Func_af5b3
		temple_.pal_fade2_colour2_green_unk1() = 0x01;
		scene_wario_.script_var() = 0;
		next();
		return;
	case 2: case 4: case 6: // .Func_af5c5: landing
		if (scene_objects_.owui_obj1_y_coord() != 0x60)
			return;
		set_wario_state(0x1b);
		play_sfx(gb_, SFX_BUMP);
		next();
		return;
	case 3: case 5: // .Func_af5d5
		if (++scene_wario_.bounce_frames() >= 4)
			next();
		return;
	case 7: // .Func_af5df
		if (scene_objects_.owui_obj1_state() == 0x1c)
			next();
		return;
	case 8: // .Func_af5e7
		if (++scene_wario_.bounce_frames() < 0x42)
			return;
		set_wario_state(0x0c);
		play_sfx(gb_, SFX_12A);
		next();
		return;
	case 9: action = 0x80; return; // .Func_af5fe
	default: impossible(gb_); return;
	}
}

// .Func_af60d: the treasure's flight and bounces
void Epilogue::bounce_treasure()
{
	if (temple_.pal_fade2_colour4_green_sign()) {
		if (!move(object(9), tables::BOUNCE_WARIO, true))
			temple_.pal_fade2_colour4_green_sign() = 0;
	}
	uint8_t &action = temple_.rock5_action();
	if (action == 0x80)
		return;
	auto next = [&] { // .asm_af643
		++action;
		temple_.rock5_counter() = 0;
	};
	switch (action) {
	case 0: return;
	case 1: // .Func_af63a
		temple_.pal_fade2_colour4_green_sign() = 0x01;
		object(9).script_var() = 0;
		next();
		return;
	case 2: case 4: case 6: // .Func_af64c
		if (object(9).y() != 0x60)
			return;
		play_sfx(gb_, SFX_BUMP);
		next();
		return;
	case 3: case 5: // .Func_af657
		if (++temple_.rock5_counter() >= 4)
			next();
		return;
	case 7: action = 0x80; return; // .Func_af661
	default: impossible(gb_); return;
	}
}

// The state after the epilogue: a fade to white every fourth frame, then the
// title
void run_epilogue(GB *gb)
{
	const state::Game game(gb);
	switch (game.sub_state()) {
	case 0: // .FadeToWhite
		if (!(game.global_counter() & 0b11))
			home::fade_bg_to_white(gb, FADE_SPEED_SLOW); // FastFadeToWhite
		return;
	case 1: // .Func_473c
		title::Title(gb).return_from_action_help();
		return;
	default: // past the table: the asm jumps through whatever follows
		impossible(gb);
		return;
	}
}

} // namespace wl3::overworld
