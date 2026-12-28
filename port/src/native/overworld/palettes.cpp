// The map's palettes and tile updates (bank21.asm). See overworld.hpp.
#include "palettes.hpp"
#include "overworld.hpp"

namespace wl3::overworld {

// the module's ROM data, all in its bank ($21) (RAM through the memory map)
#define OW_ROM(addr) RomPtr(gb_, BANK_OWPals, static_cast<uint16_t>(addr))

namespace {

constexpr uint8_t FADE_COLOURS = 8 * 4; // 8 palettes of 4
constexpr uint8_t TRANSITION_STEPS = 32; // DAYNIGHT_TRANSITION_STEPS

uint8_t rotate_right(uint8_t v, int n) { return static_cast<uint8_t>(v >> n | v << (8 - n)); }
uint8_t rotate_left(uint8_t v, int n) { return static_cast<uint8_t>(v << n | v >> (8 - n)); }

ColourFade colour_fade(GB *gb, int n) { return {gb, static_cast<uint16_t>(wFadePals + n * ColourFade::LENGTH)}; }

} // namespace

// ---------------------------------------------------------------------------
// Fading a PalConfig

// FadePalConfig: a step (wPalFadeRepeat of them) of wPalConfigToFade's
// palettes, from the ones shown (wTempBGPals, wTempOBPals) toward the ones
// to show (wTempPals1, wTempPals2), each colour a unit closer; the steps
// counted at steps. Whether it's still short of 0x20 steps (the asm's
// carry).
bool Palettes::fade_pal_config(uint8_t &steps)
{
	uint8_t &total = mem_.cur_pal_total_steps();
	total = steps;
	uint8_t *shown = mem_.shown_bg_pals(); // the objects' right after them
	const uint8_t *wanted = mem_.bg_pals();
	uint8_t *target = &mem_.target_rgb(), *current = &mem_.cur_rgb();
	auto unpack = [](const uint8_t *pals, uint8_t i, uint8_t *rgb) {
		const uint8_t &lo = pals[i], &hi = pals[static_cast<uint8_t>(i + 1)];
		rgb[0] = lo & 0x1f; // red
		rgb[1] = (lo & 0xe0) >> 5;
		rgb[1] = static_cast<uint8_t>((hi & 0x03) << 3 | rgb[1]); // green
		rgb[2] = (hi & 0x7c) >> 2; // blue
	};
	do {
		PalConfig config = mem_.pal_config_to_fade() ? mem_.ob_pal_config() : mem_.bg_pal_config();
		if (config.source().hi() != mem_.address(shown) >> 8)
			unrealistic();
		uint8_t colours = rotate_left(config.number(), 2); // palettes * 4
		uint8_t i = config.source().lo();
		do {
			unpack(wanted, i, target);
			unpack(shown, i, current);
			for (int c = 2; c >= 0; c--) { // blue, green, red
				if (current[c] < target[c])
					++current[c];
				else if (current[c] > target[c])
					--current[c];
			}
			shown[i] = static_cast<uint8_t>((current[1] & 0x07) << 5 | current[0]);
			uint8_t green = (current[1] & 0x18) >> 3;
			shown[static_cast<uint8_t>(i + 1)] = static_cast<uint8_t>(rotate_left(current[2], 2) | green);
			i = static_cast<uint8_t>(i + 2);
		} while (--colours);
		++total;
	} while (--mem_.pal_fade_repeat());
	steps = total;
	return total < 0x20;
}

// FadeBGPalConfig: wPalConfig1, fast (4 steps a frame) outside events
bool Palettes::fade_bg()
{
	mem_.pal_config1_register() = static_cast<uint8_t>(rBGPI);
	mem_.pal_config_to_fade() = 0;
	mem_.pal_fade_repeat() = wram_.cur_event() ? 1 : 4;
	return fade_pal_config(mem_.pal_config1_total_steps());
}

// Func_851bc: wPalConfig1, slowly
bool Palettes::fade_bg_slow()
{
	mem_.pal_config1_register() = static_cast<uint8_t>(rBGPI);
	mem_.pal_config_to_fade() = 0;
	mem_.pal_fade_repeat() = 1;
	return fade_pal_config(mem_.pal_config1_total_steps());
}

// Func_851d1: wPalConfig2, slowly
bool Palettes::fade_ob_slow()
{
	mem_.pal_config2_register() = static_cast<uint8_t>(rOBPI);
	mem_.pal_config_to_fade() = 1;
	mem_.pal_fade_repeat() = 1;
	return fade_pal_config(mem_.pal_config2_total_steps());
}

// FadeInLevelName: the level name's palette (7) fading in, blue for
// w2d0e4, else by the time of day; whether it's still going (the asm's
// carry, left in c)
bool Palettes::fade_in_level_name()
{
	bool going = true;
	if (!wram_.pal_config1_total_steps()) { // start it
		mem_.level_name_state() = 0x02;
		routines_.copy(mem_.bg_pals(7), mem_.shown_bg_pals(7), PAL_SIZE);
		if (mem_.temple_visit_step())
			routines_.copy(ROM(gb_, Pals_852dd) + COLOR_SIZE, mem_.bg_pals(7) + COLOR_SIZE, 6);
		else
			routines_.copy(OW_ROM((mem_.is_night() ? ADDR_Pals_840c0 : ADDR_Pals_84000) + 7 * PAL_SIZE),
				mem_.bg_pals(7), PAL_SIZE);
		mem_.bg_pal_config().set(OBPI_AUTOINC | (7 * PAL_SIZE), 1, mem_.shown_bg_pals(7));
		++wram_.pal_config1_total_steps();
	} else if (!fade_bg()) { // done
		wram_.pal_config1_total_steps() = 0;
		mem_.level_name_state() = 0x01;
		going = false;
	}
	return going;
}

// Func_852e5: the level name fading out (w2d0e0 3), unless the bottom
// bar's busy
void Palettes::fade_out_level_name()
{
	if (mem_.level_name_state() != 0x03 || wram_.bottom_bar_action())
		return;
	if (!wram_.pal_config1_total_steps()) {
		routines_.copy(mem_.bg_pals(7) + COLOR_SIZE, mem_.shown_bg_pals(7) + COLOR_SIZE, 6);
		for (int i = 0; i < 6; i++)
			mem_.bg_pals(7)[COLOR_SIZE + i] = 0;
		++wram_.pal_config1_total_steps();
		mem_.bg_pal_config().set(OBPI_AUTOINC | (7 * PAL_SIZE), 1, mem_.shown_bg_pals(7));
		return;
	}
	if (fade_bg())
		return;
	wram_.pal_config1_total_steps() = 0;
	mem_.level_name_state() = 0;
}

// The fades of all the palettes (Func_84e43, Func_84fff, Func_85145,
// Func_8518c, ...): first the configs, then a step a frame until done.
// Whether they're done.
bool Palettes::fade_all(bool ob)
{
	if (!wram_.pal_config1_total_steps()) {
		++wram_.pal_config1_total_steps();
		mem_.bg_pal_config().set(BGPI_AUTOINC | 0, 8, mem_.shown_bg_pals());
		if (ob)
			mem_.ob_pal_config().set(OBPI_AUTOINC | 0, 8, mem_.shown_ob_pals());
		return false;
	}
	if (ob)
		fade_ob_slow();
	return !fade_bg_slow();
}

// Func_84e43
void Palettes::fade()
{
	if (fade_all(true)) {
		wram_.pal_config1_total_steps() = 0;
		mem_.pal_config2_total_steps() = 0;
	}
}

// Func_84fff, Func_85046, Func_850ff: when done, the next of w2d013's
// steps
void Palettes::next_step()
{
	wram_.pal_config1_total_steps() = 0;
	mem_.scene_frames() = 0;
	++mem_.scene_step();
}

void Palettes::fade_to_next_step()
{
	if (fade_all(true))
		next_step();
}

// Func_85046: palettes 1 to 7 and the objects' to white (0xff)
void Palettes::whiten_to_next_step()
{
	if (wram_.pal_config1_total_steps()) {
		fade_ob_slow();
		if (!fade_bg_slow())
			next_step();
		return;
	}
	routines_.copy(mem_.bg_pals(1), mem_.shown_bg_pals(1), 7 * PAL_SIZE);
	for (int i = 0; i < 7 * PAL_SIZE; i++)
		mem_.bg_pals(1)[i] = 0xff;
	routines_.copy(mem_.ob_pals(), mem_.shown_ob_pals(), 8 * PAL_SIZE);
	for (int i = 0; i < 8 * PAL_SIZE; i++)
		mem_.ob_pals()[i] = 0xff;
	++wram_.pal_config1_total_steps();
	mem_.bg_pal_config().set(BGPI_AUTOINC | (1 * PAL_SIZE), 7, mem_.shown_bg_pals(1));
	mem_.ob_pal_config().set(OBPI_AUTOINC | 0, 8, mem_.shown_ob_pals());
}

// Func_850b9: the objects' palettes to white
void Palettes::whiten_objects_to_next_step()
{
	if (mem_.pal_config2_total_steps()) {
		if (fade_ob_slow())
			return;
		mem_.pal_config2_total_steps() = 0;
		mem_.scene_frames() = 0;
		++mem_.scene_step();
		return;
	}
	routines_.copy(mem_.ob_pals(), mem_.shown_ob_pals(), 8 * PAL_SIZE);
	for (int i = 0; i < 8 * PAL_SIZE; i++)
		mem_.ob_pals()[i] = 0xff;
	++mem_.pal_config2_total_steps();
	mem_.ob_pal_config().set(OBPI_AUTOINC | 0, 8, mem_.shown_ob_pals());
}

// Func_850ff: BG palettes 1 to 7 to white
void Palettes::whiten_bg_to_next_step()
{
	if (wram_.pal_config1_total_steps()) {
		if (!fade_bg_slow())
			next_step();
		return;
	}
	routines_.copy(mem_.bg_pals(1), mem_.shown_bg_pals(1), 7 * PAL_SIZE);
	for (int i = 0; i < 7 * PAL_SIZE; i++)
		mem_.bg_pals(1)[i] = 0xff;
	++wram_.pal_config1_total_steps();
	mem_.bg_pal_config().set(BGPI_AUTOINC | (1 * PAL_SIZE), 7, mem_.shown_bg_pals(1));
}

// Func_85145: for the map functions, then their next step
void Palettes::fade_to_next_map_step()
{
	if (fade_all(true)) {
		wram_.pal_config1_total_steps() = 0;
		wram_.ow_func_counter() = 0;
		++wram_.map_function_step();
	}
}

// Func_8518c: the BG palettes only (with OBPI's index, as the asm)
void Palettes::fade_bg_to_next_map_step()
{
	if (!wram_.pal_config1_total_steps()) {
		mem_.bg_pal_config().set(OBPI_AUTOINC | 0, 8, mem_.shown_bg_pals());
		++wram_.pal_config1_total_steps();
		return;
	}
	if (fade_bg_slow())
		return;
	wram_.pal_config1_total_steps() = 0;
	wram_.ow_func_counter() = 0;
	++wram_.map_function_step();
}

// LoadOWStarIndicatorPals
void Palettes::star_indicator_pals()
{
	routines_.copy(ROM(gb_, Pals_848e0), mem_.ob_pals(4), 2 * PAL_SIZE);
	mem_.bg_pal_config().set(OBPI_AUTOINC | (4 * PAL_SIZE), 2, mem_.ob_pals(4));
	mem_.pal_config1_register() = static_cast<uint8_t>(rOBPI);
}

// ---------------------------------------------------------------------------
// The day and night transitions: each colour's red, green and blue in a
// ColourFadeStruct (8 bytes: base, target, sign, diff, accumulator,
// current), stepping from base to target over DAYNIGHT_TRANSITION_STEPS


// CopyPalToColourFadeStructs: src's 32 colours as the structs' bases or
// targets: red, green, blue a struct apart
void Palettes::to_fade_structs(Source src, FadeField field)
{
	uint8_t &count = mem_.unk_2d807();
	count = FADE_COLOURS;
	int n = 0;
	do {
		uint8_t lo = src.read(gb_, static_cast<uint32_t>(n / 3 * 2));
		uint8_t hi = src.read(gb_, static_cast<uint32_t>(n / 3 * 2 + 1));
		(colour_fade(gb_, n).*field)() = lo & 0x1f;
		(colour_fade(gb_, n + 1).*field)() = static_cast<uint8_t>(((hi << 8 | lo) >> 5) & 0x1f);
		(colour_fade(gb_, n + 2).*field)() = (hi >> 2) & 0x1f;
		n += 3;
		--count;
	} while (count);
}

// InitColourFadeStructs: each struct's direction and distance
void Palettes::init_fade_structs()
{
	uint8_t &count = mem_.unk_2d807();
	count = FADE_COLOURS * 3;
	int n = 0;
	do {
		ColourFade fade = colour_fade(gb_, n++);
		uint8_t base = fade.base();
		uint8_t target = fade.target();
		uint8_t sign = 0, diff = 0;
		if (target > base) {
			sign = 1; // increase
			diff = static_cast<uint8_t>(target - base);
		} else if (target < base) {
			sign = 2; // decrease
			diff = static_cast<uint8_t>(base - target);
		}
		fade.sign() = sign;
		fade.diff() = diff;
		fade.accumulator() = diff;
		fade.current() = base;
		--count;
	} while (count);
}

// ApplyPalFadeColours: the structs' current colours to the palettes shown
void Palettes::apply_fade_structs()
{
	uint8_t &count = mem_.unk_2d807();
	count = FADE_COLOURS;
	uint8_t *dest = mem_.shown_bg_pals();
	int n = 0;
	do {
		uint8_t r = colour_fade(gb_, n).current();
		uint8_t g = colour_fade(gb_, n + 1).current();
		uint8_t b = colour_fade(gb_, n + 2).current();
		*dest++ = static_cast<uint8_t>((rotate_right(g, 3) & 0xe0) | r);
		uint8_t c = rotate_left(g, 3);
		*dest++ = static_cast<uint8_t>((b << 2 | (c >> 7) << 1 | ((c >> 6) & 1)) & 0x7f);
		n += 3;
		--count;
	} while (count);
}

// DayNightTransition.AdvanceTable
void Palettes::next_transition()
{
	mem_.ow_pal_transition_counter() = 0;
	++mem_.ow_pal_transition_state();
}

// GetOWPals: the entry of OWPals for the time of day, the map side (or
// north and west with all the crayons) and which
uint16_t Palettes::ow_pals(uint8_t which)
{
	uint8_t c = static_cast<uint8_t>(which * 2);
	uint8_t side = wram_.cur_map_side();
	if ((wram_.crayon_flags() & ALL_CRAYONS) == ALL_CRAYONS) { // .CheckCrayons
		if (side == NORTH)
			side = 4;
		else if (side == WEST)
			side = 5;
	}
	uint8_t e = rotate_left(side, 4);
	uint8_t time = rotate_right(rotate_left(mem_.is_night(), 4), 1);
	return static_cast<uint16_t>(ADDR_OWPals + static_cast<uint8_t>(time | e | c));
}

// LoadBaseAndTargetOWPals: entry which's base and target palettes, to fade
void Palettes::load_base_and_target(uint8_t which)
{
	uint16_t entry = ow_pals(which);
	uint16_t base = OW_ROM(entry).word();
	uint16_t target = OW_ROM(entry).word(2);
	to_fade_structs(OW_ROM(target), &ColourFade::target);
	to_fade_structs(OW_ROM(base), &ColourFade::base);
	init_fade_structs();
	routines_.copy(OW_ROM(base), mem_.shown_bg_pals(), 8 * PAL_SIZE);
	mem_.day_night_transistion_steps() = TRANSITION_STEPS;
	mem_.pal_transition_delay() = 0;
}

// VBlank_OWPalTransition: its V-Blank function, the palettes each frame,
// copied to wVBlankFunc (it runs from there)
void Palettes::transition_vblank()
{
	without_interrupts([&] { home::set_vblank_function(gb_, ROM(gb_, VBlank_OWPalTransition) + 0xc, 0x63 - 0xc); });
}

// DayNightTransition.LoadBaseAndTargetPals: the night's last palettes as
// the target, and the first fade
void Palettes::start_transition()
{
	transition_vblank();
	routines_.copy(OW_ROM(OW_ROM(ow_pals(3)).word()), mem_.bg_pals(), 8 * PAL_SIZE);
	load_base_and_target(0);
	next_transition();
}

// DayNightTransition.FadeColours: a step every w2d809 frames, each colour
// (by its accumulated distance) a unit closer; B or a direction in the
// map's state 0x0b skips it
void Palettes::fade_colours()
{
	if (mem_.sub_state() == SST_OVERWORLD_0B) {
		uint8_t pressed = mem_.joypad_pressed();
		if ((pressed & (1 << B_PAD_B)) || (mem_.ow_allowed_d_pad_input() & pressed)) {
			skip_transition();
			return;
		}
	}
	if (mem_.ow_pal_transition_counter() < mem_.pal_transition_delay())
		return;
	mem_.ow_pal_transition_counter() = 0;
	uint8_t &count = mem_.unk_2d807();
	count = FADE_COLOURS * 3;
	int n = 0;
	do {
		ColourFade fade = colour_fade(gb_, n++);
		uint8_t sign = fade.sign();
		if (sign) {
			uint8_t step = sign == 1 ? 1 : 0xff;
			mem_.colour_fade_step() = step;
			uint8_t diff = fade.diff();
			mem_.colour_fade_diff() = diff;
			uint8_t accumulated = fade.accumulator();
			mem_.colour_fade_accumulator() = accumulated;
			uint8_t sum = static_cast<uint8_t>(accumulated + diff);
			if (sum >= TRANSITION_STEPS) {
				fade.accumulator() = static_cast<uint8_t>(sum - TRANSITION_STEPS);
				fade.current() += step;
			} else {
				fade.accumulator() = sum;
			}
		}
		--count;
	} while (count);
	apply_fade_structs();
	uint8_t &steps = mem_.day_night_transistion_steps();
	--steps;
	if (!steps)
		next_transition();
}

// SkipDayNightTransition: straight to the target palettes
void Palettes::skip_transition()
{
	routines_.copy(mem_.bg_pals(), mem_.shown_bg_pals(), 8 * PAL_SIZE);
	mem_.day_night_transistion_steps() = 0;
	mem_.ow_pal_transition_counter() = 0;
	mem_.ow_pal_transition_state() = mem_.is_night() ? 0x04 : 0x06;
}

// DayNightTransition.SwitchDayNight
void Palettes::switch_day_night()
{
	uint8_t night = mem_.is_night() ^ 1;
	mem_.is_night() = night;
	uint8_t &day_night = mem_.day_night();
	day_night = static_cast<uint8_t>(((day_night >> 1) << 1 | (night & 1)) & 0x7f);
	home::play_overworld_music(gb_);
	mem_.path_preview_step() = 0;
	mem_.ow_pal_transition_state() = 0;
	mem_.ow_pal_transition_counter() = 0;
}

// DayNightTransition: the map fading from day to night (through two
// palettes between) or back
void Palettes::day_night()
{
	auto fade_until = [this](uint8_t steps) { // and from there, every frame
		fade_colours();
		if (mem_.day_night_transistion_steps() == steps)
			mem_.pal_transition_delay() = 0;
	};

	++mem_.ow_pal_transition_counter();
	uint8_t state = mem_.ow_pal_transition_state();
	if (mem_.is_night()) { // .NightToDayTable
		switch (state) {
		case 0: // .InitNightToDay
			start_transition();
			mem_.unk_2d07c() = 0;
			mem_.unk_2d07d() = 0;
			mem_.pal_transition_delay() = 0;
			return;
		case 1: fade_until(10); return; // .FadeDayToPal1
		case 2: load_base_and_target(1); next_transition(); return; // .LoadPal1
		case 3: fade_until(0x16); return; // .FadePal1ToPal2_Night
		case 4: switch_day_night(); return;
		default: unrealistic(); return;
		}
	}
	switch (state) {
	case 0: // .InitDayToNight
		start_transition();
		mem_.unk_2d07c() = 0x01;
		mem_.unk_2d07d() = 0;
		mem_.pal_transition_delay() = 0;
		return;
	case 1: case 5: fade_colours(); return;
	case 2: load_base_and_target(1); next_transition(); return; // .LoadPal1_Day
	case 3: fade_until(12); return; // .FadePal1ToPal2_Day
	case 4: load_base_and_target(2); next_transition(); return; // .LoadPal2
	case 6: switch_day_night(); return;
	default: unrealistic(); return;
	}
}

// Func_84b97: the daytime scene's fade to day, slower, with the east's
// sun (scene object 7)
void Palettes::to_daytime()
{
	auto wait = [this](uint8_t frames) {
		if (mem_.ow_pal_transition_counter() >= frames)
			next_transition();
	};

	++mem_.ow_pal_transition_counter();
	switch (mem_.ow_pal_transition_state()) {
	case 0: // .Func_84bad
		start_transition();
		mem_.pal_transition_delay() = 0x03;
		return;
	case 1: wait(4); return; // .Func_84bb6
	case 2: // .Func_84bbf
		fade_colours();
		if (mem_.day_night_transistion_steps() == 0x0a)
			mem_.pal_transition_delay() = 0;
		return;
	case 3: wait(6); return; // .Func_84bcd
	case 4: // .Func_84bd6
		load_base_and_target(1);
		next_transition();
		mem_.pal_transition_delay() = 0x02;
		mem_.scene_object(7).start(0x13);
		return;
	case 5: // .Func_84be7
		fade_colours();
		if (mem_.day_night_transistion_steps() == 0x16)
			mem_.pal_transition_delay() = 0x03;
		return;
	case 6: // .Func_84bf6
		if (!wram_.ow_bars_state())
			mem_.day_night() = 0;
		mem_.is_night() = 0;
		mem_.path_preview_step() = 0;
		mem_.ow_pal_transition_state() = 0;
		mem_.ow_pal_transition_counter() = 0;
		return;
	default:
		unrealistic();
		return;
	}
}

// Func_84c0d: the day and night spell's transition (no music)
void Palettes::spell_transition()
{
	++mem_.ow_pal_transition_counter();
	switch (mem_.ow_pal_transition_state()) {
	case 0: // .Init
		transition_vblank();
		load_base_and_target(0);
		next_transition();
		return;
	case 1: case 3: case 5: fade_colours(); return;
	case 2: load_base_and_target(1); next_transition(); return;
	case 4: load_base_and_target(2); next_transition(); return;
	case 6: // .SwitchDayNight
		mem_.is_night() = mem_.is_night() ^ 0x01;
		mem_.path_preview_step() = 0;
		mem_.ow_pal_transition_state() = 0;
		mem_.ow_pal_transition_counter() = 0;
		return;
	default:
		unrealistic();
		return;
	}
}

// OWGreyTransition: the map fading to grey (an exit unlocking)
void Palettes::grey_transition()
{
	++mem_.ow_pal_transition_counter();
	switch (mem_.ow_pal_transition_state()) {
	case 0: // .Start
		to_fade_structs(mem_.bg_pals(), &ColourFade::base);
		routines_.copy(mem_.bg_pals(), mem_.shown_bg_pals(), 8 * PAL_SIZE);
		load_grey();
		to_fade_structs(mem_.bg_pals(), &ColourFade::target);
		init_fade_structs();
		mem_.day_night_transistion_steps() = TRANSITION_STEPS;
		mem_.pal_transition_delay() = 0;
		transition_vblank();
		next_transition();
		return;
	case 1: fade_colours(); return;
	case 2: // .Finish
		mem_.path_preview_step() = 0;
		mem_.ow_pal_transition_state() = 0;
		mem_.ow_pal_transition_counter() = 0;
		return;
	default:
		unrealistic();
		return;
	}
}

// LoadGreyOWPals: the side's grey palettes (the east's without its ice
// before the Blue Book and the Magic Wand), without the level name's
void Palettes::load_grey()
{
	uint8_t side = wram_.cur_map_side();
	uint16_t entry = static_cast<uint16_t>(ADDR_Data_84e39 + static_cast<uint8_t>(side * 2));
	if (side == EAST) { // .GetEastMapNoIcePalette
		auto collected = [this](uint8_t treasure) { return home::is_treasure_collected(gb_, treasure); };
		if (!collected(BLUE_BOOK) || !collected(MAGIC_WAND))
			entry += 2;
	}
	routines_.copy(OW_ROM(OW_ROM(entry).word()), mem_.bg_pals(), 8 * PAL_SIZE);
	for (int i = 0; i < 6; i++)
		mem_.bg_pals(7)[COLOR_SIZE + i] = 0;
}

// _PrologueFade: the prologue's and epilogue's fades, by w2d880, from
// wTempBGPals/wTempOBPals to the scene's palettes; then w2d013's next step
void Palettes::prologue_fade()
{
	if (wram_.pal_config1_total_steps()) { // .do_fade
		fade_ob_slow();
		if (fade_bg_slow())
			return;
		wram_.pal_config1_total_steps() = 0;
		mem_.pal_config2_total_steps() = 0;
		mem_.scene_frames() = 0;
		++mem_.scene_step();
		return;
	}
	auto from_current = [this] { // .CopyPalsToBGAndOBPals
		routines_.copy(mem_.bg_pals(), mem_.shown_bg_pals(), 8 * PAL_SIZE);
		routines_.copy(mem_.ob_pals(), mem_.shown_ob_pals(), 8 * PAL_SIZE);
	};
	auto zero = [this](uint8_t *pals, int count) { // WriteAToHL_BCTimes
		home::fill(gb_, pals, 0, static_cast<uint32_t>(count));
	};
	switch (mem_.unk_2d880()) {
	case 0: // .zero: to black
		from_current();
		zero(mem_.bg_pals(), 8 * PAL_SIZE); // ClearTempPals_Bank21
		zero(mem_.ob_pals(), 8 * PAL_SIZE);
		break;
	case 1: case 6: // .one / .six
		from_current();
		routines_.copy(ROM(gb_, Pals_869cd), mem_.bg_pals(), 8 * PAL_SIZE);
		routines_.copy(ROM(gb_, Pals_86a8d), mem_.ob_pals(), 8 * PAL_SIZE);
		if (mem_.unk_2d880() == 6)
			routines_.copy(ROM(gb_, Pals_86acd), mem_.ob_pals(), PAL_SIZE);
		break;
	case 2: // .two
		from_current();
		routines_.copy(ROM(gb_, Pals_86a4d), mem_.bg_pals(), 8 * PAL_SIZE);
		routines_.copy(ROM(gb_, Pals_86a8d), mem_.ob_pals(), 8 * PAL_SIZE);
		routines_.copy(ROM(gb_, Pals_86ad5), mem_.ob_pals(), PAL_SIZE);
		break;
	case 3: // .three
		from_current();
		zero(mem_.bg_pals(), 6 * PAL_SIZE);
		zero(mem_.ob_pals(1), 7 * PAL_SIZE);
		break;
	case 4: // .four
		from_current();
		home::copy_far_bytes(gb_, BANK_Pals_db000, ADDR_Pals_db000, mem_.bg_pals(), 8 * PAL_SIZE);
		home::copy_far_bytes(gb_, BANK_Pals_db040, ADDR_Pals_db040, mem_.ob_pals(3), 5 * PAL_SIZE);
		break;
	case 5: // .five
		from_current();
		routines_.copy(ROM(gb_, Pals_86a4d) + 6 * PAL_SIZE, mem_.bg_pals(6), 2 * PAL_SIZE);
		routines_.copy(ROM(gb_, Pals_86a8d), mem_.ob_pals(), 8 * PAL_SIZE);
		routines_.copy(ROM(gb_, Pals_86ad5), mem_.ob_pals(), PAL_SIZE);
		break;
	default: // straight to the configs
		break;
	}
	mem_.bg_pal_config().set(BGPI_AUTOINC | 0, 8, mem_.shown_bg_pals()); // .set_pal_configs
	mem_.ob_pal_config().set(OBPI_AUTOINC | 0, 8, mem_.shown_ob_pals());
	++wram_.pal_config1_total_steps();
}

// ---------------------------------------------------------------------------
// The map's tiles

// Func_85a68 / Func_85aa2 / Func_85acb: a column of the frozen sea's
// tiles, each with its attribute 3 pages below from 0xa0 on, stepping down
// rows
void Palettes::freeze_column(IceStream ice)
{
	for (;;) {
		uint16_t dest = ice.dest();
		uint16_t src = ice.source();
		if (dest == rWBK || static_cast<uint16_t>(dest - 0x300) == rWBK) // a fuzzed one, switching banks
			unrealistic();
		mem_.pointed(dest, 2) = mem_.pointed(src, 2);
		mem_.pointed(static_cast<uint16_t>(dest - 0x300), 2) = mem_.pointed(static_cast<uint16_t>(src + 0xa0), 2);
		--ice.rows();
		if (!ice.rows())
			return;
		ice.dest() = static_cast<uint16_t>(ice.dest() + TILEMAP_WIDTH); // Func_85a91
		ice.source() = static_cast<uint16_t>(ice.source() + TILEMAP_WIDTH);
	}
}

// Func_854ee: runs of tiles and their attributes (3 pages up), each
// address then bytes to 0x70, until a 0 address
void Palettes::update_tiles(uint16_t data)
{
	while (uint8_t lo = OW_ROM(data++)[0]) {
		uint8_t hi = OW_ROM(data++)[0];
		uint16_t tiles = static_cast<uint16_t>(hi << 8 | lo);
		uint16_t attrs = static_cast<uint16_t>((hi - 3) << 8 | lo);
		for (uint8_t b; (b = OW_ROM(data++)[0]) != 0x70;)
			mem_.pointed(tiles++, 2) = b;
		for (uint8_t b; (b = OW_ROM(data++)[0]) != 0x70;)
			mem_.pointed(attrs++, 2) = b;
	}
}

} // namespace wl3::overworld

using wl3::overworld::Palettes;

// Farcalled by the map's C++ (and _PrologueFade, Func_84e43 by bank2b's C,
// which reads no registers after); FadeInLevelName leaves c (1 while
// fading).
PORT_EX(DayNightTransition, 0, ALL_REGISTERS) { Palettes(gb).day_night(); }
PORT_EX(Func_84b97, 0, ALL_REGISTERS) { Palettes(gb).to_daytime(); }
PORT_EX(Func_84c0d, 0, ALL_REGISTERS) { Palettes(gb).spell_transition(); }
PORT_EX(OWGreyTransition, 0, ALL_REGISTERS) { Palettes(gb).grey_transition(); }
PORT_EX(LoadGreyOWPals, 0, ALL_REGISTERS) { Palettes(gb).load_grey(); }
PORT_EX(FadeInLevelName, 0, R_A | R_F | R_B | R_D | R_E | R_H | R_L) { gb->cpu.c = Palettes(gb).fade_in_level_name(); }
PORT_EX(Func_852e5, 0, ALL_REGISTERS) { Palettes(gb).fade_out_level_name(); }
PORT_EX(Func_84e43, 0, ALL_REGISTERS) { Palettes(gb).fade(); }
PORT_EX(Func_84fff, 0, ALL_REGISTERS) { Palettes(gb).fade_to_next_step(); }
PORT_EX(Func_85046, 0, ALL_REGISTERS) { Palettes(gb).whiten_to_next_step(); }
PORT_EX(Func_850b9, 0, ALL_REGISTERS) { Palettes(gb).whiten_objects_to_next_step(); }
PORT_EX(Func_850ff, 0, ALL_REGISTERS) { Palettes(gb).whiten_bg_to_next_step(); }
PORT_EX(Func_85145, 0, ALL_REGISTERS) { Palettes(gb).fade_to_next_map_step(); }
PORT_EX(Func_8518c, 0, ALL_REGISTERS) { Palettes(gb).fade_bg_to_next_map_step(); }
PORT_EX(_PrologueFade, 0, ALL_REGISTERS) { Palettes(gb).prologue_fade(); }
PORT_EX(ApplyPalConfig_Bank21, 0, ALL_REGISTERS) { wl3::home::apply_pal_config(gb, wl3::PalConfig(gb, REG_HL(gb))); }
PORT_EX(ApplyPalConfig1, 0, ALL_REGISTERS) { wl3::home::apply_pal_config(gb, wl3::Memory(gb).bg_pal_config()); }
PORT_EX(ApplyPalConfig2, 0, ALL_REGISTERS) { wl3::home::apply_pal_config(gb, wl3::Memory(gb).ob_pal_config()); }
PORT_EX(LoadOWStarIndicatorPals, 0, ALL_REGISTERS) { Palettes(gb).star_indicator_pals(); }
PORT_EX(Func_854ee, 0, ALL_REGISTERS) { Palettes(gb).update_tiles(REG_HL(gb)); }
PORT_EX(Func_85a68, 0, ALL_REGISTERS) { Palettes(gb).freeze_column(wl3::overworld::ice_stream(gb, 0)); }
PORT_EX(Func_85aa2, 0, ALL_REGISTERS) { Palettes(gb).freeze_column(wl3::overworld::ice_stream(gb, 1)); }
PORT_EX(Func_85acb, 0, ALL_REGISTERS) { Palettes(gb).freeze_column(wl3::overworld::ice_stream(gb, 2)); }

// Only the routines above run these.
PORT_COVERED(LoadBaseAndTargetOWPals);
PORT_COVERED(GetOWPals);
PORT_COVERED(InitColourFadeStructs);
PORT_COVERED(CopyPalToColourFadeStructs);
PORT_COVERED(ApplyPalFadeColours);
PORT_COVERED(SkipDayNightTransition);
PORT_COVERED(VBlank_OWPalTransition);
PORT_COVERED(ClearTempPals_Bank21);
PORT_COVERED(Func_851bc);
PORT_COVERED(Func_851d1);
PORT_COVERED(FadeBGPalConfig);
PORT_COVERED(FadePalConfig);
PORT_COVERED(Func_85a91);
PORT_COVERED(GetMapSidePalGroup1);
PORT_COVERED(GetMapSidePalGroup2);
PORT_COVERED(Func_84fd5); // unreferenced
