// Action Help; see action_help.hpp.
#include "action_help.hpp"
#include "../home/system.hpp"
#include "../pause/pause.hpp"
#include "demo.hpp"
#include "../home/vblank_routines.hpp"
#include "../engine/states.hpp"
#include "../data/action_help/action_help.hpp"

namespace wl3::action_help {

namespace {

constexpr uint8_t OBJECTS_BANK = 0x79; // the input prompts' framesets
constexpr uint8_t SLOT_SIZE = 2; // tiles wide and high
// the power-up bar, along the bottom of the screen
constexpr uint16_t BAR_ATTRS = v1BGMap1 + 16 * TILEMAP_WIDTH;
constexpr uint16_t BAR_TILES = v0BGMap1 + 16 * TILEMAP_WIDTH;
constexpr uint8_t NUM_BAR_SLOTS = 10;

// writes a 2x2 tile block at addr, in the VRAM bank mapped
void fill_2x2(GB *gb, uint16_t addr, uint8_t value)
{
	Memory mem(gb);
	mem[addr] = value;
	mem[addr + 1] = value;
	mem[addr + TILEMAP_WIDTH] = value;
	mem[addr + TILEMAP_WIDTH + 1] = value;
}

} // namespace

// ---------------------------------------------------------------------------
// The state table

void ActionHelp::run_state()
{
	switch (game_.sub_state()) {
	case 0: home::fade_bg_to_white(gb_, FADE_SPEED_FAST); break;
	case 1: init(); break;
	case 2: home::darken_bg_to_pal(gb_, FADE_SPEED_FAST); break;
	case 3: update(); break;
	case 4: home::fade_bg_to_white(gb_, FADE_SPEED_FAST); break;
	case 5: pause::return_from_action_help(gb_); break;
	case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14:
		home::debug_reset(gb_);
		break;
	default: impossible(gb_); break;
	}
}

bool ActionHelp::main_power_up() const
{
	return (action_help_.power_up() & POWER_UP_MASK) < NUM_MAIN_POWER_UPS;
}

// ---------------------------------------------------------------------------
// core.asm

void ActionHelp::init()
{
	routines_.disable_lcd();
	play_music(gb_, MUSIC_ACTION_HELP);
	action_help_.state() = 0;
	game_.timer() = 0;

	action_help_.power_up() = pick_power_up();

	animation_.tiles_frame_duration() = 0;
	animation_.tiles_gfx() = 0;
	animation_.tiles_frame_count() = 0;
	animation_.tiles_frame() = 0;
	animation_.animated_tiles_enabled() = 0;

	home::fill_bg_map0(gb_, 0xff);
	routines_.clear_virtual_oam();
	load_common_pals();
	load_power_up_pals();
	load_gfx();
	load_bg_maps();
	set_vblank();

	display_.scroll_to(0, 0x04);

	// the cursor under the power-up shown, and the input prompts
	uint8_t power_up = action_help_.power_up();
	uint8_t cursor_x = static_cast<uint8_t>((power_up << 4 | power_up >> 4) + 8);
	object(1).init(SCREEN_HEIGHT_PX, cursor_x, frames::INIT);
	object(2).init(0x77, 0x3f, frames::INIT_2);
	MenuObject buttons = object(3);
	buttons.init(0x7d, 0x67, frames::INIT_3);
	buttons.animate(OBJECTS_BANK);
	load_sprite(buttons);

	// in the title screen's demo, the power-ups Wario has are coloured
	if ((progress_.power_up_level() & ACTION_HELP_TITLE_SCREEN) && power_up < NUM_MAIN_POWER_UPS) {
		display_.use_vram(VRAM1);
		uint8_t level = progress_.power_up_level() & POWER_UP_MASK;
		colour_slot(level, 0x03);
		if (level >= power_up)
			colour_slot(power_up, rom::POWER_UP_OB_PALS.at(gb_)[power_up]);
	}

	display_.use_vram(0);
	routines_.clear_unused_virtual_oam();
	display_.show(LCDC_ON | LCDC_BG_9C00 | LCDC_OBJ_16 | LCDC_OBJ_ON | LCDC_BG_ON);
	++game_.sub_state();
}

// Wario's power-up or transformation; in the title screen's demo, the next
// one each time.
uint8_t ActionHelp::pick_power_up()
{
	uint8_t demo = NO_POWER_UP;
	if (progress_.power_up_level() & ACTION_HELP_TITLE_SCREEN)
		demo = action_help_.demo_power_up();

	uint8_t power_up;
	switch (wario_.transformation()) {
	case TRANSFORMATION_OWL_WARIO: power_up = POWER_UP_OWL; break;
	case TRANSFORMATION_RAIL: power_up = POWER_UP_RAIL; break;
	case TRANSFORMATION_VAMPIRE_WARIO: power_up = POWER_UP_VAMPIRE; break;
	default: power_up = progress_.power_up_level() & POWER_UP_MASK; break;
	}
	power_up = static_cast<uint8_t>(power_up + demo);
	if (power_up >= NUM_TOTAL_POWER_UPS)
		power_up = static_cast<uint8_t>(power_up - NUM_TOTAL_POWER_UPS);

	uint8_t next_demo = static_cast<uint8_t>(action_help_.demo_power_up() + 1);
	action_help_.demo_power_up() = next_demo >= NUM_TOTAL_POWER_UPS ? 0 : next_demo;
	return power_up;
}

void ActionHelp::update()
{
	// lower the overall volume
	routines_.execute_audio_mod(AUDIOMOD_VOLUME, 0x20, SFX_CHANNELS, MUSIC_CHANNELS >> 4);

	if (!(progress_.power_up_level() & 0x80) && (input_.pressed() & (PAD_A | PAD_B | PAD_START))) {
		close();
		return;
	}
	++action_help_.counter();

	if (!main_power_up()) {
		run_special_power_up();
	} else {
		home::process_dpad_repeat(gb_);
		if (!(progress_.power_up_level() & (ACTION_HELP_TITLE_SCREEN | ACTION_HELP_LEVEL_CLEAR)))
			select_power_up();
		run_main_power_up();
		update_menu_object(object(1)); // the cursor
	}
	update_menu_object(object(2)); // the d-pad
	update_menu_object(object(3)); // the buttons
	routines_.clear_unused_virtual_oam();
}

void ActionHelp::close()
{
	if (progress_.power_up_level() & ACTION_HELP_TITLE_SCREEN) {
		home::reset_after_demo(gb_); // back to the title
		return;
	}
	// back to the pause menu
	animation_.tiles_frame_duration() = 0;
	animation_.tiles_gfx() = 0;
	animation_.tiles_frame_count() = 0;
	animation_.tiles_frame() = 0;
	action_help_.unused_3d50d() = 0;
	home::resume_normal_volume(gb_);
	++game_.sub_state();
}

void ActionHelp::update_menu_object(MenuObject obj)
{
	obj.animate(OBJECTS_BANK);
	load_sprite(obj);
}

void ActionHelp::run_main_power_up()
{
	uint8_t power_up = action_help_.power_up();
	if (power_up >= NUM_MAIN_POWER_UPS) {
		impossible(gb_);
		return;
	}
	switch (power_up) {
	case NO_POWER_UP: NoPowerUpDemo(gb_).run(); break;
	case LEAD_OVERALLS: LeadOverallsDemo(gb_).run(); break;
	case SWIMMING_FLIPPERS: SwimmingFlippersDemo(gb_).run(); break;
	case HEAD_SMASH_HELMET: HeadSmashHelmetDemo(gb_).run(); break;
	case GRAB_GLOVE: GrabGlovesDemo(gb_).run(); break;
	case GARLIC: GarlicDemo(gb_).run(); break;
	case SUPER_JUMP_SLAM_OVERALLS: SuperJumpSlamOverallsDemo(gb_).run(); break;
	case HIGH_JUMP_BOOTS: HighJumpBootsDemo(gb_).run(); break;
	case PRINCE_FROGS_GLOVES: PrinceFrogsGlovesDemo(gb_).run(); break;
	case SUPER_GRAB_GLOVES: SuperGrabGlovesDemo(gb_).run(); break;
	default: impossible(gb_); break; // checked above
	}
}

void ActionHelp::run_special_power_up()
{
	uint8_t index = static_cast<uint8_t>(action_help_.power_up() - POWER_UP_OWL);
	if (index >= NUM_SPECIAL_POWER_UPS) {
		impossible(gb_);
		return;
	}
	switch (index) {
	case POWER_UP_OWL - POWER_UP_OWL: OwlDemo(gb_).run(); break;
	case POWER_UP_RAIL - POWER_UP_OWL: RailDemo(gb_).run(); break;
	case POWER_UP_VAMPIRE - POWER_UP_OWL: VampireDemo(gb_).run(); break;
	}
}

// ---------------------------------------------------------------------------
// The power-up bar

void ActionHelp::set_vblank()
{
	VBLANK_ACTION_HELP.install(gb_);
}

// Left and right move between the power-ups Wario can see: the one left
// goes back to its colour, the one picked shows its own palette.
void ActionHelp::select_power_up()
{
	uint8_t &power_up = action_help_.power_up();
	uint8_t pressed = input_.pressed();
	uint8_t previous = power_up;
	if (pressed & PAD_RIGHT) {
		if (power_up == NUM_MAIN_POWER_UPS - 1)
			return;
		++power_up;
		action_help_.state() = 0;
		object(1).x() += 0x10;
	} else if (pressed & PAD_LEFT) {
		if (!power_up)
			return;
		--power_up;
		action_help_.state() = 0;
		object(1).x() -= 0x10;
	} else {
		return;
	}

	action_help_.blacked_out() = TRUE;
	display_.use_vram(VRAM1);
	uint8_t level = progress_.power_up_level() & POWER_UP_MASK;
	if (level >= previous) {
		home::wait_next_hblank(gb_);
		colour_slot(previous, 0x03);
	}
	uint8_t picked = power_up;
	if (level >= picked) {
		uint8_t pals = rom::POWER_UP_OB_PALS.at(gb_)[picked];
		home::wait_next_hblank(gb_);
		colour_slot(picked, pals);
	}
	display_.use_vram(0);
	play_sfx(gb_, SFX_0E2);
}

// the slot's attributes, with VRAM1 mapped
void ActionHelp::colour_slot(uint8_t slot, uint8_t attributes)
{
	uint8_t offset = static_cast<uint8_t>(slot * SLOT_SIZE);
	fill_2x2(gb_, static_cast<uint16_t>(BAR_ATTRS + offset), attributes);
}

// ---------------------------------------------------------------------------
// common2.asm: graphics

void ActionHelp::load_common_pals()
{
	action_help_.blacked_out() = TRUE;
	routines_.load_bg_pals(pals::LOAD_COMMON.at(gb_));
}

// The OB palettes: garlic and the later power-ups, and the vampire, recolour
// the first two.
void ActionHelp::load_power_up_pals()
{
	bool main = main_power_up();
	routines_.load_ob_pals(main ? pals::LOAD_POWER_UP_MAIN.at(gb_) : pals::LOAD_POWER_UP_NOT_MAIN.at(gb_));
	uint8_t power_up = action_help_.power_up();
	if (main ? power_up < GARLIC : power_up != POWER_UP_VAMPIRE)
		return;
	routines_.copy_short(main ? pals::LOAD_POWER_UP_MAIN_2.at(gb_) : pals::LOAD_POWER_UP_NOT_MAIN_2.at(gb_), screen_.ob_pals(), 2 * PAL_SIZE);
}

void ActionHelp::load_gfx()
{
	display_.use_vram(VRAM1);
	routines_.decompress(main_power_up() ? rom::ACTION_HELP_OBJECTS1_GFX.at(gb_) : rom::ACTION_HELP_OBJECTS2_GFX.at(gb_), v1Tiles0);
	display_.use_vram(0);
	routines_.decompress(rom::ACTION_HELP_HUD_GFX.at(gb_), v0Tiles0);
}

// The power-up bar: the power-ups Wario has coloured, the rest empty; all
// empty for a transformation.
void ActionHelp::load_bg_maps()
{
	display_.use_vram(VRAM1);
	routines_.decompress(rom::ACTION_HELP_ATTRMAP.at(gb_), v1BGMap1);
	display_.use_vram(0);
	routines_.decompress(rom::ACTION_HELP_TILEMAP.at(gb_), v0BGMap1);

	uint8_t empty = NUM_BAR_SLOTS;
	if (main_power_up()) {
		uint8_t level = progress_.power_up_level() & POWER_UP_MASK;
		if (level) {
			display_.use_vram(VRAM1);
			for (uint8_t slot = 0; slot < level; slot++)
				fill_2x2(gb_, static_cast<uint16_t>((BAR_ATTRS & 0xff00) | static_cast<uint8_t>(BAR_ATTRS + slot * SLOT_SIZE)), 0x03);
		}
		display_.use_vram(0);
		empty = static_cast<uint8_t>(NUM_BAR_SLOTS - 1 - level);
		if (!empty)
			return;
	}
	// from the last slot leftwards
	uint16_t addr = BAR_TILES + (NUM_BAR_SLOTS - 1) * SLOT_SIZE;
	do {
		draw_empty_slot(addr);
		addr = static_cast<uint16_t>(addr - SLOT_SIZE);
	} while (--empty);
}

void ActionHelp::draw_empty_slot(uint16_t addr)
{
	display_.use_vram(VRAM1);
	fill_2x2(gb_, addr, 0x07);
	display_.use_vram(0);
	mem_[addr] = 0x64;
	mem_[addr + 1] = 0x65;
	mem_[addr + TILEMAP_WIDTH] = 0x74;
	mem_[addr + TILEMAP_WIDTH + 1] = 0x75;
}

void ActionHelp::load_sprite(MenuObject obj)
{
	obj.load_sprite(sprites::LOAD_SPRITE.at(gb_));
}

void run_action_help(GB *gb)
{
	ActionHelp(gb).run_state();
}

} // namespace wl3::action_help
