// bank2b's helpers shared by its scenes: the text box, scene Wario's
// walking, the scenes' RAM and palette configs. See overworld.hpp.
#include "scene_common.hpp"
#include "temple_rocks.hpp"
#include "palettes.hpp"
#include "events.hpp"
#include "overworld.hpp"
#include "../home/vblank_routines.hpp"

namespace wl3::overworld {

namespace {

constexpr uint8_t NO_CHAR = 0x7f; // '@'
constexpr uint8_t SPACE = 0x7e; // ' '
constexpr uint8_t ARROW = 0x5d; // '▼'
constexpr uint8_t TEXT_DONE = 0x80; // wCurTextLine once the page is printed
constexpr uint16_t SCENE_RAM_SIZE = 0x0800; // from wCollectionRow: WRAM2's second half
constexpr uint16_t SCENE_OBJS_SIZE = wSceneObjsEnd - wSceneWario;
constexpr uint16_t TEXT_INFO_SIZE = wTextPrintInfoEnd - wTextPrintInfo;

} // namespace

void SceneCommon::fill(uint8_t *dest, uint16_t size, uint8_t value)
{
	home::fill(gb_, dest, value, size);
}

// Func_aca6d
void SceneCommon::next_step()
{
	mem_.scene_frames() = 0;
	++mem_.scene_step();
}

// ApplySceneWarioMovementRight: 1 pixel, and another every other frame
// or while right is held. ApplySceneWarioMovementLeft: the same leftwards.
uint8_t SceneCommon::walk(bool right)
{
	uint8_t pad = static_cast<uint8_t>(mem_.joypad_down() << 4 | mem_.joypad_down() >> 4);
	if (!right)
		pad >>= 1; // d-left
	int8_t step = right ? 1 : -1;
	uint8_t &x = mem_.scene_wario_x_coord();
	x = static_cast<uint8_t>(x + step);
	if ((mem_.global_counter() | pad) & 1)
		x = static_cast<uint8_t>(x + step);
	return x & 0xfe;
}

void SceneCommon::clear_scene_ram() { fill(&mem_.collection_row(), SCENE_RAM_SIZE, 0); }
void SceneCommon::clear_scene_objs() { fill(&mem_.scene_wario().y(), SCENE_OBJS_SIZE, 0); }
void SceneCommon::set_vblank() { VBLANK_STORY.install(gb_); }

// Func_ac9e9 (wPalConfig1), Func_ac9e4 (wPalConfig2): the config from data
void SceneCommon::set_pal_config(const PalConfig &config, uint16_t data)
{
	const RomPtr from = routines_.rom(data);
	config.reg() = from[0];
	config.set(from[1], from[2], static_cast<uint16_t>(from[3] << 8 | from[4]));
}

void SceneCommon::copy_temp_pals()
{
	routines_.copy(mem_.ob_pals(), mem_.shown_ob_pals(), 8 * PAL_SIZE);
	routines_.copy(mem_.bg_pals(), mem_.shown_bg_pals(), 8 * PAL_SIZE);
}

void SceneCommon::white_pals(Place pals)
{
	for (uint32_t i = 0; i < 8 * PAL_SIZE; i += 2) {
		pals.write(gb_, i, 0x7fff & 0xff); // PALRGB_WHITE
		pals.write(gb_, i + 1, 0x7fff >> 8);
	}
}

void SceneCommon::fade()
{
	routines_.in_bank(BANK_Func_84e43, ADDR_Func_84e43, [&] { Palettes(gb_).fade(); });
	if (!mem_.pal_config1_total_steps())
		next_step();
}

void SceneCommon::prologue_fade() { routines_.in_bank(BANK__PrologueFade, ADDR__PrologueFade, [&] { Palettes(gb_).prologue_fade(); }); }

void SceneCommon::temple_shake()
{
	routines_.in_bank(BANK__HandleTempleShakeAndRocks, ADDR__HandleTempleShakeAndRocks, [&] { TempleRocks(gb_).update(); });
}

// The text

void SceneCommon::fill_cleared_text_buffer() { fill(mem_.blank_text(), 8 * TEXT_LINE_LENGTH, NO_CHAR); }

const uint8_t *SceneCommon::buffer_page(uint8_t page)
{
	uint8_t swapped = static_cast<uint8_t>(page << 4 | page >> 4); // as the asm, for any page
	return mem_.scene_text() + (swapped << 2);
}

// InitTextPrinting: the header line, and the arrow object
void SceneCommon::init_text()
{
	fill(mem_.text_box(), 4 * TEXT_LINE_LENGTH, NO_CHAR); // ClearText
	routines_.copy(mem_.scene_text(), mem_.text_box(0), TEXT_LINE_LENGTH);
	fill(&mem_.text_print_info(), TEXT_INFO_SIZE, 0);
	object(1).y() = 0x8e;
	object(1).x() = 0x98;
	set_state(object(1), 0);
	next_step();
}

// LoadCurTextPageBufferPage: the page's 3 lines below the header
void SceneCommon::load_page()
{
	routines_.copy(buffer_page(mem_.cur_text_buffer_page()), mem_.text_box(1), 3 * TEXT_LINE_LENGTH);
	mem_.cur_text_line() = 0;
	next_step();
}

// Func_acaf3: the next page; one starting with '▼' ends the text, else the
// arrow shows and the scene goes back 3 steps to print it
bool SceneCommon::next_page()
{
	uint8_t page = ++mem_.cur_text_buffer_page();
	if (*buffer_page(page) == ARROW) {
		next_step();
		return true;
	}
	set_state(object(1), 0x01);
	mem_.scene_step() = static_cast<uint8_t>(mem_.scene_step() - 3);
	mem_.scene_frames() = 0;
	return false;
}

void SceneCommon::print_page()
{
	print_with_header();
	if (mem_.cur_text_line() != TEXT_DONE)
		return;
	++mem_.cur_text_buffer_page();
	next_step();
}

void SceneCommon::print_page_without_header()
{
	print_without_header();
	if (mem_.cur_text_line() == TEXT_DONE)
		next_step();
}

// Func_acacd: past the first page, waits for A (and hides the arrow)
void SceneCommon::wait_for_a()
{
	if (mem_.cur_text_buffer_page() != 1) {
		if (!(mem_.joypad_pressed() & PAD_A))
			return;
		set_state(object(1), 0);
	}
	clear_textbox_except_header();
	next_step();
}

// PrintTextWithHeader (lines 1 to 4), PrintTextWithoutHeader (2 to 4):
// wCurTextLine 0 is a pause before the first line
void SceneCommon::print_lines(bool header)
{
	++mem_.text_delay_counter();
	uint8_t line = mem_.cur_text_line();
	if (!line) { // DelayTextThenGoToNextLine
		if (mem_.text_delay_counter() >= 10)
			next_line();
		return;
	}
	uint8_t lines = header ? 4 : 3;
	if (line > lines) {
		mem_.cur_text_line() = TEXT_DONE;
		return;
	}
	print(header ? line - 1 : line);
}

void SceneCommon::next_line()
{
	mem_.cur_text_line_pos() = 0;
	mem_.text_delay_counter() = 0;
	++mem_.cur_text_line();
}

// PrintText: the line's next character (skipping blanks) to
// wPendingCharDest, every 4 frames (2 with A or down held)
void SceneCommon::print(uint8_t line)
{
	if (mem_.pending_char_dest().lo())
		return;
	uint8_t delay = (mem_.joypad_down() & (PAD_A | PAD_DOWN)) ? 2 : 4;
	if (mem_.text_delay_counter() < delay)
		return;
	mem_.text_delay_counter() = 0;
	mem_.cur_text_buffer_line() = line;
	uint8_t row = static_cast<uint8_t>(line << 4 | line >> 4); // * TEXT_LINE_LENGTH
	for (;;) {
		uint8_t pos = mem_.cur_text_line_pos();
		uint8_t c = mem_.text_box()[pos + row];
		if (c != NO_CHAR) {
			mem_.pending_char_tile() = c;
			mem_.pending_char_attr() = 0x1 | BG_BANK1;
			uint16_t dest = mem_.bg_map_to_print_text() ? 0x9c00 + 14 * 0x20 + 2 : 0x9800 + 14 * 0x20 + 2;
			if (!line) // the header starts 1 tile to the left
				dest = static_cast<uint16_t>((dest & 0xff00) | static_cast<uint8_t>(dest - 1));
			dest = static_cast<uint16_t>(dest + pos + static_cast<uint8_t>(row << 1));
			mem_.pending_char_dest() = dest;
			if (c != SPACE)
				play_sfx(mem_, SFX_130);
			if (++mem_.cur_text_line_pos() == TEXT_LINE_LENGTH)
				next_line();
			return;
		}
		if (++mem_.cur_text_line_pos() == TEXT_LINE_LENGTH) {
			next_line();
			return;
		}
	}
}

// ClearTextboxAtCoord: an HDMA of wClearedTextBuffer to the BG map's
// tiles from dest (its low byte)
void SceneCommon::clear_textbox_at(uint8_t dest, uint8_t tiles)
{
	uint8_t dest_hi = mem_.bg_map_to_print_text() ? ((v0BGMap1 + 0x100) >> 8) - 0x80 : ((v0BGMap0 + 0x100) >> 8) - 0x80;
	mem_.scene_hdma().set(mem_.blank_text(), static_cast<uint16_t>(dest_hi << 8 | dest), tiles);
	mem_.hdma_bank() = BANK_ClearTextboxAtCoord;
	mem_.hdma_dest_vram_bank() = 0;
	mem_.pending_char_dest().lo() = 0;
}

// LoadNextObjectiveText: the header, and the next treasure's level's
// name and description (from the text in wTextBuffer, by side and level)
void SceneCommon::load_next_objective()
{
	routines_.copy(mem_.scene_text(), mem_.text_box(0), TEXT_LINE_LENGTH);
	mem_.is_next_objective_the_temple() = 0;
	Events::SideLevel at{};
	routines_.in_bank(BANK_GetMapSideAndLevelForNextTreasure, ADDR_GetMapSideAndLevelForNextTreasure,
		[&] { at = Events(gb_).next_treasure_side_level(); });
	uint8_t side = at.side, level = at.level;
	uint16_t offset;
	switch (side) {
	case 1: offset = 0x120; break; // west
	case 2: offset = 0x200; break; // south
	case 0: offset = 0x20; break; // north
	default: offset = 0x2e0; break; // east (anything else: debug_nop, then the temple's check)
	}
	if ((side == 0 || side > 3) && !level)
		mem_.is_next_objective_the_temple() = TRUE;
	uint8_t swapped = static_cast<uint8_t>(level << 4 | level >> 4);
	uint8_t row = static_cast<uint8_t>(swapped << 1 | swapped >> 7); // * $20
	const uint8_t *text = mem_.scene_text() + offset + row;
	if (mem_.language()) {
		routines_.copy(text, mem_.text_box(2), 2 * TEXT_LINE_LENGTH);
		routines_.copy(mem_.scene_text(1), mem_.text_box(1), TEXT_LINE_LENGTH);
		return;
	}
	routines_.copy(text, mem_.text_box(1), TEXT_LINE_LENGTH);
	routines_.copy(mem_.scene_text(1), mem_.text_box(2), TEXT_LINE_LENGTH);
	fill(mem_.text_box(3), TEXT_LINE_LENGTH, NO_CHAR);
}

} // namespace wl3::overworld
