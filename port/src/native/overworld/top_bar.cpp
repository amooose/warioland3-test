// The map's top bar (bank20.asm): opened with Select, its buttons pick the
// day/night spell, the cutscene, the treasure collection or the next map
// side. Two UI objects draw it: the selected button, and the NEXT MAP
// indicator. See overworld.hpp.
#include "top_bar.hpp"
#include "bottom_bar.hpp"
#include "palettes.hpp"
#include "overworld.hpp"
#include "../data/overworld/top_bar.hpp"

#include <initializer_list>

namespace wl3::overworld {

namespace {

static_assert(TOPBAR_DAY_NIGHT_F == 0 && TOPBAR_PREV_MAP_F == 4);
static_assert(OWBARS_INPUT_TOP == 4 && OWBARS_DAY_NIGHT_TRANSITION == 11);

// the buttons' columns in the window
constexpr int DAY_NIGHT_COLUMN = 11;
constexpr int CUTSCENE_COLUMN = 9;
constexpr int COLLECTION_COLUMN = 7;

// a button's 2x2 tiles' attributes: the top row and the bottom row
using ButtonAttrs = uint8_t[8];
constexpr ButtonAttrs NOT_SELECTABLE = {0x3c, 0x3c, 0x3d, 0x3d, 0x0f, 0x2f, 0x0f, 0x2f}; // Data_826be
constexpr ButtonAttrs DAY_NIGHT = {0x3e, 0x3e, 0x3f, 0x3f, 0x0f, 0x2f, 0x0f, 0x2f}; // Data_826c6
constexpr ButtonAttrs CUTSCENE = {0x3a, 0x3a, 0x3b, 0x3b, 0x0f, 0x2f, 0x0f, 0x2f}; // Data_826ce
constexpr ButtonAttrs COLLECTION = {0x38, 0x38, 0x39, 0x39, 0x0f, 0x2f, 0x0f, 0x2f}; // Data_826d6
constexpr ButtonAttrs SELECTED = {0x34, 0x35, 0x36, 0x37, 0x0f, 0x0f, 0x0f, 0x0f}; // Data_826de
constexpr ButtonAttrs COLLECTION_SELECTED = {0x30, 0x31, 0x32, 0x33, 0x0f, 0x0f, 0x0f, 0x0f}; // Data_826e6
constexpr ButtonAttrs PRESSED = {0x48, 0x49, 0x4a, 0x4b, 0x0f, 0x0f, 0x0f, 0x0f}; // Data_826ee

// ShowTopBarSelectedButton.button_data: the selected button's x and state
struct Button {
	uint8_t x, state;
};
constexpr Button BUTTONS[6] = {
	{0x60, 0x07}, // Day Spell
	{0x50, 0x03}, // Cutscene
	{0x40, 0x01}, // Collection
	{0x2c, 0x0d}, // Next Map
	{0x0c, 0x09}, // Prev Map
	{0x60, 0x05}, // Night Spell
};
constexpr uint8_t NEXT_MAP_INDICATOR = 0x0b;
constexpr uint8_t PREV_MAP_PRESSED = 0x0a;

// UpdateTopBar.Indices: the level on a map side to start at, coming from
// its left (next map) or its right (previous map)
constexpr uint8_t MAP_SIDE_ENTRIES[4][2] = {
	{OWNORTH_THE_PEACEFUL_VILLAGE, OWNORTH_THE_VAST_PLAIN},
	{OWWEST_DESERT_RUINS, OWWEST_A_TOWN_IN_CHAOS},
	{OWSOUTH_THE_GRASSLANDS, OWSOUTH_TOWER_OF_REVIVAL},
	{OWEAST_THE_STAGNANT_SWAMP, OWEAST_FOREST_OF_FEAR},
};

// Func_82521: the UI objects' framesets, by state (0 for none); states 6
// and 8 then go on to state 7 and 5 when their animation ends
constexpr uint16_t FRAMESETS[15] = {
	0, ADDR_Frameset_aa091, ADDR_Frameset_aa094, ADDR_Frameset_aa097,
	ADDR_Frameset_aa09a, ADDR_Frameset_aa09d, ADDR_Frameset_aa0bc, ADDR_Frameset_aa0a3,
	ADDR_Frameset_aa0c1, ADDR_Frameset_aa0a9, ADDR_Frameset_aa0ae, ADDR_Frameset_aa0b1,
	ADDR_Frameset_aa0c6, ADDR_Frameset_aa0b4, ADDR_Frameset_aa0b9,
};
constexpr uint8_t OW_ANIMATION_BANK = 0x2a;

} // namespace

void TopBar::update()
{
	++map_bars_.ow_bars_state_counter();
	switch (map_bars_.ow_bars_state()) {
	case OWBARS_NONE: return;
	case OWBARS_START_CLOSE_BOT: start_close_bottom_bar(); return;
	case OWBARS_HANDLE_CLOSE_BOT: handle_bottom_bar_close(); return;
	case OWBARS_OPEN_TOP: open(); return;
	case OWBARS_INPUT_TOP: handle_input(); return;
	case OWBARS_CLOSE_TOP: close(); return;
	case OWBARS_EVENT: cutscene(); return;
	case OWBARS_COLLECTION: collection(); return;
	case OWBARS_NEXT_MAP: next_map(); return;
	case OWBARS_DAY_NIGHT: day_night(); return;
	case OWBARS_DAY_NIGHT_DELAY: delay_day_night_transition(); return;
	case OWBARS_DAY_NIGHT_TRANSITION: do_day_night_transition(); return;
	default: impossible(gb_); return;
	}
}

// ---------------------------------------------------------------------------
// The states

void TopBar::start_close_bottom_bar()
{
	BottomBar(gb_).draw();
	map_bars_.bottom_bar_action() = BOTBAR_CLOSING;
	map_bars_.bottom_bar_state() = 0;
	map_bars_.magnifying_glass_counter() = 0;
	++map_bars_.ow_bars_state();
}

void TopBar::handle_bottom_bar_close()
{
	BottomBar(gb_).handle();
	BottomBar(gb_).draw();
	if (map_bars_.bottom_bar_action())
		return;
	play_sfx(gb_, SFX_0E9);
	map_bars_.top_bar_selection() = TOPBAR_COLLECTION;
	init_buttons();
	apply_button_attributes();
	set_obj_pals_to_load();
	++map_bars_.ow_bars_state();
}

// UpdateTopBar.InitTopBarButtons
void TopBar::init_buttons()
{
	show_selected_button();
	load_button_attributes();
	scene_objects_.owui_obj1_y_coord() = 0;
	scene_objects_.owui_obj2_y_coord() = 0;
	scene_objects_.owui_obj2_x_coord() = 0x1c;
	draw();
	copy_far_bytes(pals::BUTTONS.bank, pals::BUTTONS.addr, screen_.ob_pals(4), 4 * PAL_SIZE);
}

void TopBar::open()
{
	uint8_t &scy = screen_.scy();
	scy -= 2;
	if (scy == 0xec) {
		map_bars_.bar_transition_param() = game_.transition_param();
		++map_bars_.ow_bars_state();
	}
	draw();
}

void TopBar::handle_input()
{
	if (!handle_selection() && !handle_dpad()
		&& (input_.pressed() & (PAD_B | PAD_SELECT))) {
		play_sfx(gb_, SFX_0EA);
		++map_bars_.ow_bars_state();
	}
	draw();
}

void TopBar::close()
{
	uint8_t &scy = screen_.scy();
	scy += 2;
	if (scy == 0x04) {
		map_.scene_step() = 0;
		map_bars_.ow_bars_state() = OWBARS_NONE;
		// the map side's object palettes, back from the top bar's
		uint16_t pals = static_cast<uint16_t>(pals::CLOSE.addr + 4 * PAL_SIZE + map_path_.cur_map_side() * 8 * PAL_SIZE);
		copy_far_bytes(pals::CLOSE.bank, pals, screen_.ob_pals(4), 4 * PAL_SIZE);
		set_obj_pals_to_load();
	}
	draw();
}

// The cutscene, collection and next map buttons wait 30 frames, or for A,
// before doing their thing; the bar is then back to taking input.
bool TopBar::wait_for_selection()
{
	if (!has_bit(input_.pressed(), B_PAD_A) && map_bars_.ow_bars_state_counter() < 30)
		return false;
	map_bars_.ow_bars_state_counter() = 0;
	map_bars_.ow_bars_state() = OWBARS_INPUT_TOP;
	return true;
}

void TopBar::cutscene()
{
	if (wait_for_selection()) {
		game_.transition_param() = map_.stored_transition_param();
		game_.sub_state() = 0;
	}
	draw();
}

void TopBar::collection()
{
	if (wait_for_selection())
		game_.sub_state() = SST_OVERWORLD_COLLECTION;
	draw();
}

void TopBar::next_map()
{
	if (wait_for_selection()) {
		bool prev = scene_objects_.owui_obj1_state() == PREV_MAP_PRESSED;
		uint8_t &side = map_path_.next_map_side();
		side = (side + (prev ? 0xff : 1)) & 0x03;
		uint8_t level = MAP_SIDE_ENTRIES[side][prev ? 1 : 0];
		map_path_.map_side_level_id() = level;
		map_wario_.map_level() = level;
		stop_music2(gb_);
		map_.scene_step() = 0;
		map_.scene_frames() = 0;
		game_.sub_state() = SST_OVERWORLD_08;
	}
	draw();
}

// The spell button's animation casts the spell at its frame 4 or 6.
void TopBar::day_night()
{
	draw();
	uint8_t frame = scene_objects_.owui_obj1_frame();
	if (frame != 4 && frame != 6)
		return;
	do_day_night_spell(gb_);
	load_button_attributes();
	apply_button_attributes();
	++map_bars_.ow_bars_state();
}

void TopBar::delay_day_night_transition()
{
	uint8_t state = scene_objects_.owui_obj1_state();
	if (state == 0x05 || state == 0x07)
		++map_bars_.ow_bars_state();
	draw();
}

void TopBar::do_day_night_transition()
{
	Palettes(gb_).day_night();
	if (!map_pals_.transition_state()) {
		without_interrupts([&] { set_vblank_overworld(gb_); });
		map_bars_.ow_bars_state() = OWBARS_INPUT_TOP;
	}
	draw();
}

// ---------------------------------------------------------------------------
// Input

// HandleTopBarSelection: A does the selected button's thing; whether it did
bool TopBar::handle_selection()
{
	if (!has_bit(input_.pressed(), B_PAD_A))
		return false;
	uint8_t &selection = map_bars_.top_bar_selection();
	if (has_bit(selection, TOPBAR_DAY_NIGHT_F)) {
		press_button(DAY_NIGHT_COLUMN);
		map_bars_.ow_bars_state() = OWBARS_DAY_NIGHT;
	} else if (has_bit(selection, TOPBAR_CUTSCENE_F)) {
		if (!map_.stored_transition_param())
			return false;
		press_button(CUTSCENE_COLUMN);
		map_bars_.ow_bars_state() = OWBARS_EVENT;
		map_bars_.ow_bars_state_counter() = 0;
	} else if (has_bit(selection, TOPBAR_COLLECTION_F)) {
		press_button(COLLECTION_COLUMN);
		map_bars_.ow_bars_state() = OWBARS_COLLECTION;
		map_bars_.ow_bars_state_counter() = 0;
		collection_.is_collection_open() = FALSE;
	} else if (has_bit(selection, TOPBAR_NEXT_MAP_F) || has_bit(selection, TOPBAR_PREV_MAP_F)) {
		advance_obj_state(scene_objects_.ui(1));
		advance_obj_state(scene_objects_.ui(2)); // the NEXT MAP indicator flashes
		map_bars_.ow_bars_state() = OWBARS_NEXT_MAP;
		map_bars_.ow_bars_state_counter() = 0;
	} else {
		return false;
	}
	play_sfx(gb_, SFX_SELECTION);
	return true;
}

// HandleTopBarSelection.ShowPressedButton and .ApplyPressedButtonAttrs
void TopBar::press_button(int column)
{
	advance_obj_state(scene_objects_.ui(1));
	write_button_attrs(column, PRESSED);
	apply_button_attributes();
}

// A UI object's next state (the pressed button's animation), from its start.
void TopBar::advance_obj_state(SceneObject obj)
{
	obj.start(static_cast<uint8_t>(obj.state() + 1));
}

// HandleTopBarDPad: right and left move the selection to the next button
// that can be selected; whether it moved
bool TopBar::handle_dpad()
{
	uint8_t &pressed = input_.pressed();
	uint8_t selectable = map_bars_.top_bar_selectable_buttons();
	uint8_t selection = map_bars_.top_bar_selection();
	if (!selection && (has_bit(pressed, B_PAD_RIGHT) || has_bit(pressed, B_PAD_LEFT))) {
		impossible(gb_); // the asm looks for a button forever
		return false;
	}
	if (has_bit(pressed, B_PAD_RIGHT)) {
		// rrc b, stopping when the bit falls off the right
		do {
			bool out = selection & 1;
			selection = static_cast<uint8_t>(selection >> 1 | selection << 7);
			if (out)
				return false;
		} while (!(selectable & selection));
	} else if (has_bit(pressed, B_PAD_LEFT)) {
		do {
			selection = static_cast<uint8_t>(selection << 1);
			if (selection & (1 << (TOPBAR_PREV_MAP_F + 1)))
				return false;
			if (!selection) {
				impossible(gb_); // only bits above the buttons': forever
				return false;
			}
		} while (!(selectable & selection));
	} else {
		return false;
	}
	map_bars_.top_bar_selection() = selection;
	show_selected_button();
	load_button_attributes();
	apply_button_attributes();
	play_sfx(gb_, SFX_0E2);
	return true;
}

// ---------------------------------------------------------------------------
// Drawing

// ShowTopBarSelectedButton: the selected button, and with the next or
// previous map selected, the NEXT MAP indicator
void TopBar::show_selected_button()
{
	uint8_t &selection = map_bars_.top_bar_selection();
	int button;
	if (has_bit(selection, TOPBAR_DAY_NIGHT_F))
		button = progress_.is_night() ? 5 : 0; // the night spell
	else if (has_bit(selection, TOPBAR_CUTSCENE_F))
		button = 1;
	else if (has_bit(selection, TOPBAR_COLLECTION_F))
		button = 2;
	else if (has_bit(selection, TOPBAR_NEXT_MAP_F))
		button = 3;
	else
		button = 4;
	scene_objects_.owui_obj1_x_coord() = BUTTONS[button].x;
	scene_objects_.owui_obj1_state() = BUTTONS[button].state;
	scene_objects_.owui_obj1_frameset_offset() = 0;
	scene_objects_.owui_obj1_duration() = 0;

	bool map = selection & (TOPBAR_NEXT_MAP | TOPBAR_PREV_MAP);
	scene_objects_.owui_obj2_state() = map ? NEXT_MAP_INDICATOR : 0;
	scene_objects_.owui_obj2_frameset_offset() = 0;
	scene_objects_.owui_obj2_duration() = 0;
}

// LoadTopBarButtonAttributes: the day/night, cutscene and collection
// buttons, greyed out when they can't be selected, lit when selected
void TopBar::load_button_attributes()
{
	uint8_t &selectable = map_bars_.top_bar_selectable_buttons();
	write_button_attrs(DAY_NIGHT_COLUMN, has_bit(selectable, TOPBAR_DAY_NIGHT_F) ? DAY_NIGHT : NOT_SELECTABLE);
	write_button_attrs(CUTSCENE_COLUMN, has_bit(selectable, TOPBAR_CUTSCENE_F) ? CUTSCENE : NOT_SELECTABLE);
	write_button_attrs(COLLECTION_COLUMN, has_bit(selectable, TOPBAR_COLLECTION_F) ? COLLECTION : NOT_SELECTABLE);

	uint8_t &selection = map_bars_.top_bar_selection();
	if (has_bit(selection, TOPBAR_DAY_NIGHT_F))
		write_button_attrs(DAY_NIGHT_COLUMN, SELECTED);
	if (has_bit(selection, TOPBAR_CUTSCENE_F))
		write_button_attrs(CUTSCENE_COLUMN, SELECTED);
	if (has_bit(selection, TOPBAR_COLLECTION_F))
		write_button_attrs(COLLECTION_COLUMN, COLLECTION_SELECTED);
}

// Func_8269f: a button's 2x2 tiles from column on, then their attributes
// two rows up (rows 21 and 19 of wAttrmap, which keep the window's)
void TopBar::write_button_attrs(int column, const uint8_t *attrs)
{
	for (int row : {21, 19}) {
		uint8_t *button = map_.attributes(row, column);
		button[0] = attrs[0];
		button[1] = attrs[1];
		button[TILEMAP_WIDTH] = attrs[2];
		button[TILEMAP_WIDTH + 1] = attrs[3];
		attrs += 4;
	}
}

// ApplyTopBarButtonAttributes: the buttons' attributes to the window, by
// the HDMA (both rows: the two DMA channels)
void TopBar::apply_button_attributes()
{
	vblank_.scene_tiles().set(map_.attribute_gfx(0x2a), 0x1bc0, 4 - 1); // 4 tiles
	vblank_.name_tiles().set(map_.attribute_gfx(0x26), 0x1bc0, 4 - 1);
}

// DrawTopBar: the selected button, and the NEXT MAP indicator if shown
void TopBar::draw()
{
	map_.animation_finished() = 0;
	draw_obj(scene_objects_.ui(1)); // Func_824f1
	if (scene_objects_.ui(2).state()) // Func_8250a
		draw_obj(scene_objects_.ui(2));
}

void TopBar::draw_obj(SceneObject obj)
{
	animate(obj);
	home::load_ow_sprite_with_scroll(gb_, sprites::DRAW_OBJ.bank, sprites::DRAW_OBJ.addr, obj.oam());
}

// Func_82521: the object's animation in its state. States 6 and 8 end in
// state 7 and 5: when their animation ends, the next state's starts.
void TopBar::animate(SceneObject obj)
{
	for (;;) {
		uint8_t state = obj.state();
		if (state >= 15) {
			impossible(gb_);
			return;
		}
		if (!state)
			return;
		home::update_ow_animation(gb_, OW_ANIMATION_BANK, obj, FRAMESETS[state]);
		uint8_t next = state == 6 ? 0x07 : state == 8 ? 0x05 : 0;
		if (!next || map_.animation_finished() != 0xff)
			return;
		obj.start(next);
	}
}

// ---------------------------------------------------------------------------
// Palettes

// CopyFarBytes: count bytes from bank:src to dest
void TopBar::copy_far_bytes(uint8_t bank, uint16_t src, Place dest, uint8_t count)
{
	home::copy_far_bytes(gb_, bank, src, dest, count);
}

// The four object palettes from wTempPals2 palette 4, for the V-Blank.
void TopBar::set_obj_pals_to_load()
{
	map_pals_.bg().which() = PalConfig::SPRITES;
	map_pals_.bg().set(OBPI_AUTOINC | 4 * PAL_SIZE, 4, screen_.ob_pals(4));
}

} // namespace wl3::overworld
