// Wario on a side of the map (bank20.asm, Func_80e89): standing on a level
// or walking its paths to the next one, entering levels, and leaving the
// side by its exits. scene_step is the state, scene_frames counts its frames. See
// overworld.hpp.
#include "map_walk.hpp"
#include "scene_objects.hpp"
#include "animations.hpp"
#include "side_animations.hpp"
#include "level_treasures.hpp"
#include "bottom_bar.hpp"
#include "events.hpp"
#include "palettes.hpp"
#include "path_preview.hpp"
#include "top_bar.hpp"
#include "overworld.hpp"
#include "../home/system.hpp"
#include "../data/overworld/map_walk.hpp"
#include "../../coop/coop.hpp"

namespace wl3::overworld {

namespace {

static_assert(PAD_RIGHT == 0x10 && PAD_LEFT == 0x20 && PAD_UP == 0x40 && PAD_DOWN == 0x80);

enum State : uint8_t {
	ARRIVE, // Func_80ee7: Wario at wMapSideLevelID
	START_MUSIC, // Func_80f0d
	START_ON_LEVEL, // Func_80f3c
	SHOW_LEVEL_NAME, // Func_80fb8
	FADE_IN_LEVEL_NAME, // Func_80fd6
	ON_LEVEL, // Func_80ff7: waiting for input
	START_WALK, // Func_810bb
	WALK, // Func_8115c
	WALK_OUT, // Func_811cf: off the side, by an exit
	NEXT_SIDE, // Func_81200
	TEMPLE, // Func_81346: going into the temple
	NUM_STATES,
};

// the frames between Wario's footsteps' sound, walking and running
constexpr uint8_t STEP_SFX_FRAMES = 0x24;

// Func_8208d's animation bank
constexpr uint8_t OW_ANIMATION_BANK = 0x2a;

} // namespace

// Func_80e89
void MapWalk::update()
{
	home::process_dpad_repeat(gb_);
	SideAnimations(gb_).update();
	CommonAnimations(gb_).update();
	TopBar(gb_).update();
	if (map_bars_.ow_bars_state()) {
		update_objects();
		return;
	}
	BottomBar bottom_bar(gb_);
	bottom_bar.handle();
	bottom_bar.draw();
	Palettes(gb_).fade_out_level_name();
	++map_.scene_frames();
	switch (map_.scene_step()) {
	case ARRIVE: arrive(); return;
	case START_MUSIC: start_music(); return;
	case START_ON_LEVEL: start_on_level(); return;
	case SHOW_LEVEL_NAME: show_level_name(); return;
	case FADE_IN_LEVEL_NAME: fade_in_level_name(); return;
	case ON_LEVEL: on_level(); return;
	case START_WALK: start_walk(); return;
	case WALK: walk(); return;
	case WALK_OUT: walk_out(); return;
	case NEXT_SIDE: next_side(); return;
	case TEMPLE: temple(); return;
	default: impossible(gb_); return;
	}
}

void MapWalk::next_state()
{
	++map_.scene_step();
}

// ---------------------------------------------------------------------------
// The states

void MapWalk::arrive()
{
	place_on_level();
	get_allowed_dpad_input();
	uint8_t level = map_path_.map_side_level_id();
	map_path_.level2() = level;
	map_wario_.map_level() = level;
	map_pals_.config1_total_steps() = 0;
	map_bars_.level_name_state() = 0;
	map_pals_.transition_state() = 0;
	update_objects();
	map_.scene_frames() = 0;
	next_state();
}

// The side's music, or by night first the day/night palettes.
void MapWalk::start_music()
{
	if (!has_bit(progress_.day_night(), 7)) {
		home::play_overworld_music(gb_);
		update_objects();
		next_state();
		return;
	}
	Palettes(gb_).day_night();
	update_objects();
	if (map_pals_.transition_state())
		return;
	without_interrupts([&] { set_vblank_overworld(gb_); });
}

// On an exit Wario walks on into the next side; on a level, a d-pad
// direction still held walks on along it.
void MapWalk::start_on_level()
{
	map_bars_.magnifying_glass_counter() = 0;
	place_on_level();
	get_allowed_dpad_input();
	uint8_t level = map_path_.map_side_level_id();
	if (level == OW_EXIT_RIGHT || level == OW_EXIT_LEFT) {
		map_path_.level_arrow_directions1() = level == OW_EXIT_RIGHT ? PAD_LEFT : PAD_RIGHT;
		set_next_level();
		update_objects();
		map_.scene_frames() = 0;
		map_.scene_step() = START_WALK;
		return;
	}
	load_map_level_from_level_index();
	LevelTreasures(gb_).load_for_bottom_bar();
	map_.scene_frames() = 0;
	uint8_t direction = dpad(input_.down()) & map_path_.ow_allowed_d_pad_input();
	if (direction) {
		map_.scene_step() = ON_LEVEL;
		walk_towards(direction);
		return;
	}
	update_objects();
	map_path_.level_arrow_directions1() = 0;
	map_path_.map_run() = 0;
	next_state();
}

// Func_80fb8: once the palettes are done, the level's name
void MapWalk::show_level_name()
{
	update_objects();
	if (map_bars_.level_name_state())
		return;
	Events(gb_).load_level_name_if_valid();
	next_state();
}

void MapWalk::fade_in_level_name()
{
	update_objects();
	if (map_path_.map_side_level_id() < OW_EXITS) {
		if (Palettes(gb_).fade_in_level_name()) // still fading in
			return;
	}
	next_state();
}

// Func_80ff7: on a level, waiting for A (to enter it), Select (the top
// bar), B (the temple's arrows) or a direction to walk to
void MapWalk::on_level()
{
	if (enter_level() || map_pals_.transition_state()) {
		update_objects();
		return;
	}
	if (!has_bit(input_.down(), B_PAD_B) && has_bit(input_.pressed(), B_PAD_SELECT)) {
		++map_bars_.ow_bars_state();
		update_objects();
		return;
	}
	PathPreview(gb_).update();
	if (map_path_.preview_step() || go_to_temple()) {
		update_objects();
		return;
	}
	// bug: the asm's jr c after Func_80de0 never jumps (its xor a clears
	// carry), so the walk goes on the frame the best times open
	check_best_times(gb_);
	uint8_t direction = dpad(input_.pressed()) & map_path_.ow_allowed_d_pad_input();
	if (!direction) {
		update_objects();
		return;
	}
	walk_towards(direction);
}

// Func_81034: off along the path in direction
void MapWalk::walk_towards(uint8_t direction)
{
	map_path_.level_arrow_directions1() = direction;
	set_next_level();
	map_path_.level2() = map_wario_.map_level();
	map_bars_.level_name_state() = 3;
	map_pals_.config1_total_steps() = 0;
	update_objects();
	map_.scene_frames() = 0;
	next_state();
}

// Func_810bb: the path's start, from where Wario is to the next level
void MapWalk::start_walk()
{
	map_path_.owy_coord2() = map_path_.owy_coord1();
	map_path_.owx_coord2() = map_path_.owx_coord1();
	uint16_t coords = map_level_coords(map_wario_.map_level());
	uint8_t y = mem_[coords];
	uint8_t x = mem_[static_cast<uint16_t>(coords + 1)];
	map_path_.target_y() = static_cast<uint8_t>(mem_[static_cast<uint16_t>(coords + 2)] + y);
	map_path_.target_x() = static_cast<uint8_t>(mem_[static_cast<uint16_t>(coords + 3)] + x);
	next_path_leg();
	path_distances();
	update_objects();
	map_.scene_frames() = 0;
	next_state();
}

// Func_8115c: a step along the path (two, running: a direction held for
// 6 frames sets map_run's bit 7)
void MapWalk::walk()
{
	path_step();
	uint8_t &run = map_path_.map_run();
	if (!has_bit(run, 7) && (input_.down() & PAD_CTRL_PAD)) {
		++run;
		if (run >= 6)
			set_bit(run, 7);
	}
	if (has_bit(run, 7))
		path_step();

	map_wario_.y() = map_path_.owy_coord1();
	map_wario_.x() = map_path_.owx_coord1();
	if (map_path_.line_steps_left()) { // still on this leg
		update_objects();
		return;
	}
	if (next_path_leg() != 0xff) {
		path_distances();
		face_path(); // Func_81142
		update_objects();
		return;
	}

	// arrived
	uint8_t level = map_wario_.map_level();
	map_path_.map_side_level_id() = level;
	if (level < OW_EXITS) {
		map_.scene_step() = START_ON_LEVEL;
	} else {
		stop_music2(gb_);
		play_sfx(gb_, SFX_0EB);
		map_.scene_frames() = 0;
		next_state();
	}
	update_objects();
}

// Func_811cf: off the side's edge, a pixel every other frame
void MapWalk::walk_out()
{
	if (map_.scene_frames() >= 2) {
		// xor a / ld [hl], a with hl still the jumptable's target, this
		// routine: a write to the MBC's RAM bank register
		mem_[code::WALK_OUT] = 0;
		uint8_t step, end;
		if (!exit_step(step, end, 0xa8, 0xf0))
			return;
		uint8_t &x = map_wario_.x();
		x += step;
		if (x == end)
			next_state();
	}
	update_objects();
}

// Func_81200: on to the next side
void MapWalk::next_side()
{
	update_objects();
	uint8_t step, end;
	if (!exit_step(step, end, 0, 0))
		return;
	uint8_t &side = map_path_.next_map_side();
	side = (side + step) & 0x03;
	uint8_t &level = map_path_.map_side_level_id();
	level += step;
	map_wario_.map_level() = level;
	uint8_t next = side;
	// between the north and west sides, SST_OVERWORLD_1E
	if (!(next & 0x02) && (static_cast<uint8_t>(next + step) & 0x02))
		game_.sub_state() = SST_OVERWORLD_1E;
	else
		game_.sub_state() = SST_OVERWORLD_08;
}

// Func_81346
void MapWalk::temple()
{
	Palettes(gb_).fade_out_level_name();
	temple_step();
	SceneObjects(gb_).update_before();
	draw_wario();
	SceneObjects(gb_).update_after();
}

// Func_8137a: at the temple, the hint for the next treasure: the level it
// is in, named, until a button closes it. temple_visit_step is the step, temple_visit_frames
// counts its frames.
void MapWalk::temple_step()
{
	++temple_.visit_frames();
	switch (temple_.visit_step()) {
	case 0: // Func_81398
		break;
	case 1: // Func_8139f
	case 8:
		if (temple_.visit_frames() < 8)
			return;
		map_bars_.level_name_state() = 3;
		break;
	case 2: // Func_813ad
	case 9:
		if (map_bars_.level_name_state())
			return;
		break;
	case 3: { // Func_813b4: the next treasure's level name
		Events::SideLevel at = Events(gb_).next_treasure_side_level();
		home::load_level_name(gb_, at.side, at.level);
		break;
	}
	case 4: // Func_813ef
	case 6:
		map_pals_.config1_total_steps() = 0;
		break;
	case 5: // Func_813f6
		if (Palettes(gb_).fade_in_level_name()) // still fading in
			return;
		set_state(object(13), 0x1c);
		break;
	case 7: // Func_81413
		if (input_.pressed() & (PAD_B | PAD_RIGHT | PAD_LEFT | PAD_DOWN))
			set_state(object(13), 0);
		else if (object(13).state())
			return;
		break;
	case 10: // Func_8142d: back to the map
		set_wario_oam(OWWARIO_DOWN);
		map_.scene_step() = ARRIVE;
		map_.scene_frames() = 0;
		temple_.visit_step() = 0;
		return;
	default:
		impossible(gb_);
		return;
	}
	// Func_81398: the next step
	temple_.visit_frames() = 0;
	++temple_.visit_step();
}

// ---------------------------------------------------------------------------
// Helpers

// A map exit's step (1 to the right, -1 to the left) and end; false (the
// asm's debug_nop: it hangs) when Wario isn't on an exit.
bool MapWalk::exit_step(uint8_t &step, uint8_t &end, uint8_t right_end, uint8_t left_end)
{
	uint8_t level = map_path_.map_side_level_id();
	if (level == OW_EXIT_RIGHT) {
		step = 1;
		end = right_end;
		return true;
	}
	if (level == OW_EXIT_LEFT) {
		step = 0xff;
		end = left_end;
		return true;
	}
	impossible(gb_);
	return false;
}

// Func_810a9, Func_80f3c.GetDirectionalInput: up or down if held, else
// right or left
uint8_t MapWalk::dpad(uint8_t pad)
{
	pad &= PAD_CTRL_PAD;
	if (pad & (PAD_DOWN | PAD_UP))
		return pad & (PAD_UP | PAD_DOWN);
	return pad;
}

// Func_81240: A on a level enters it (the temple, its own sub-state)
bool MapWalk::enter_level()
{
	if (map_pals_.transition_state() || progress_.ow_level() == 0x80
		|| !has_bit(input_.pressed(), B_PAD_A))
		return false;
	load_map_level_from_level_index();
	if (!progress_.ow_level()) {
		play_sfx(gb_, SFX_SELECTION);
		game_.sub_state() = SST_OVERWORLD_1A;
		return true;
	}
	game_.sub_state() = 0;
	++game_.state(); // ST_LEVEL
	return true;
}

// Func_81077: up at the temple (with treasures left to find, or before the
// end) goes in
bool MapWalk::go_to_temple()
{
	if (map_path_.next_map_side() | map_path_.map_side_level_id())
		return false;
	if (!has_bit(input_.pressed(), B_PAD_UP))
		return false;
	if (progress_.next_treasure() == TREASURES_END && has_bit(progress_.game_mode_flags(), MODE_GAME_CLEARED_F))
		return false;
	home::fill(gb_, &scene_objects_.unused_2d0c0(), 0, 0x10); // Func_3c76
	set_wario_oam(OWWARIO_UP);
	play_sfx(gb_, SFX_113);
	map_.scene_step() = TEMPLE;
	return true;
}

// LoadMapLevelFromLevelIndex: wOWLevel, from the side and its level
void MapWalk::load_map_level_from_level_index()
{
	uint8_t side = map_path_.next_map_side();
	uint8_t level = map_path_.map_side_level_id();
	if (!side && level >= OWNORTH_JUNCTION) {
		progress_.ow_level() = 0x80;
		return;
	}
	uint8_t first = rom::MAP_SIDE_INITIAL_LEVELS.at(gb_)[side];
	progress_.ow_level() = static_cast<uint8_t>(level + first);
}

// GetMapLevelCoords: the level's entry in MapLevelCoords
uint16_t MapWalk::map_level_coords(uint8_t level)
{
	return overworld::map_level_coords(gb_, level);
}

// Func_8212c: Wario at the level, wario_level_y / wario_level_x its coords
void MapWalk::place_on_level()
{
	uint8_t level = map_path_.map_side_level_id();
	map_path_.level1() = level;
	uint16_t coords = map_level_coords(level);
	uint8_t y = mem_[coords];
	uint8_t x = mem_[static_cast<uint16_t>(coords + 1)];
	map_wario_.level_y() = y;
	map_wario_.level_x() = x;
	uint8_t wario_y = static_cast<uint8_t>(mem_[static_cast<uint16_t>(coords + 2)] + y);
	uint8_t wario_x = static_cast<uint8_t>(mem_[static_cast<uint16_t>(coords + 3)] + x);
	map_path_.owy_coord1() = wario_y;
	map_wario_.y() = wario_y;
	map_path_.owx_coord1() = wario_x;
	map_wario_.x() = wario_x;
}

// GetOWAllowedDPadInput: the directions with a path from the level (the
// tile next to it is a path, 1 or 2, drawn in VRAM bank 1: an arrow)
void MapWalk::get_allowed_dpad_input()
{
	if (map_path_.map_side_level_id() == OWNORTH_JUNCTION) {
		map_path_.ow_allowed_d_pad_input() = PAD_RIGHT | PAD_UP | PAD_DOWN;
		return;
	}
	uint8_t *tile = home::ow_map_tile(gb_, map_wario_.level_y(), map_wario_.level_x());
	uint8_t allowed = 0;
	struct {
		int offset;
		uint8_t direction;
	} constexpr NEIGHBOURS[4] = {
		{1, PAD_RIGHT}, {-1, PAD_LEFT}, {-TILEMAP_WIDTH, PAD_UP}, {TILEMAP_WIDTH, PAD_DOWN}};
	for (auto n : NEIGHBOURS) {
		uint8_t *at = tile + n.offset;
		if (*at != 1 && *at != 2)
			continue;
		if (has_bit(map_.attribute_of(at), B_BG_BANK1))
			allowed |= n.direction;
	}
	map_path_.ow_allowed_d_pad_input() = allowed;
}

// Func_820e6: the level (wario_map_level) and path shape in wLevelArrowDirections1's
// direction, from the level's paths (Func_82111)
void MapWalk::set_next_level()
{
	uint16_t paths = level_paths();
	uint8_t arrows = map_path_.level_arrow_directions1();
	int i = 3; // down (or none: debug_nop is never reached)
	if (arrows & PAD_RIGHT)
		i = 0;
	else if (arrows & PAD_LEFT)
		i = 1;
	else if (arrows & PAD_UP)
		i = 2;
	uint16_t entry = static_cast<uint16_t>(paths + i);
	map_wario_.map_level() = mem_[entry];
	map_path_.ow_path_shape() = mem_[static_cast<uint16_t>(entry + 4)];
	map_path_.leg() = 0;
}

// Func_810fc: the path's next leg; its new shape (0, 1 or 2), or $ff at its
// end
uint8_t MapWalk::next_path_leg()
{
	uint8_t &shape = map_path_.ow_path_shape();
	switch (shape) {
	case PATH_NONE: // the end (marked in the byte after)
		map_path_.leg() = 0xff;
		return 0xff;
	case PATH_BEELINE: // to (path_target_y, path_target_x)
		map_path_.owy_coord2() = map_path_.target_y();
		map_path_.owx_coord2() = map_path_.target_x();
		shape = 0;
		return 0;
	case PATH_Y_THEN_X:
		map_path_.owy_coord2() = map_path_.target_y();
		shape = 1;
		return 1;
	case PATH_X_THEN_Y:
		map_path_.owx_coord2() = map_path_.target_x();
		shape = 1;
		return 1;
	case PATH_S_SHAPE: { // halfway across first
		uint8_t x = map_path_.owx_coord1();
		int8_t half = static_cast<int8_t>(static_cast<uint8_t>(map_path_.target_x() - x)) >> 1;
		map_path_.owx_coord2() = static_cast<uint8_t>(x + half);
		shape = 2;
		return 2;
	}
	default:
		impossible(gb_);
		return 0;
	}
}

// Func_821a1: the leg's distances (wOWYDistance, wOWXDistance) from
// wOWCoords1 to wOWCoords2, and the line's step: path_line_flags's bit 0 when x's
// is the longer, bits 1 and 2 going up or left; path_line_steps_left the steps left,
// path_line_accumulated the shorter axis' accumulator, path_line_step_y and _x the steps
void MapWalk::path_distances()
{
	uint8_t &flags = map_path_.line_flags();
	flags = 0;
	auto distance = [&](uint8_t from, uint8_t to, uint8_t backwards) { // .CalculateDistance
		if (to >= from)
			return static_cast<uint8_t>(to - from);
		flags = flags | backwards;
		return static_cast<uint8_t>(from - to);
	};
	uint8_t dy = distance(map_path_.owy_coord1(), map_path_.owy_coord2(), 1 << 1);
	map_path_.owy_distance() = dy;
	uint8_t dx = distance(map_path_.owx_coord1(), map_path_.owx_coord2(), 1 << 2);
	map_path_.owx_distance() = dx;
	uint8_t longer = dy, shorter = dx;
	uint8_t bits = flags;
	if (dy < dx) {
		longer = dx;
		shorter = dy;
		bits |= 1;
	}
	map_path_.line_steps_left() = longer;
	map_path_.line_longer() = longer;
	map_path_.line_accumulated() = shorter;
	map_path_.line_shorter() = shorter;
	flags = bits;
	map_path_.line_step_y() = (bits & (1 << 1)) ? 0xff : 0x01;
	map_path_.line_step_x() = (bits & (1 << 2)) ? 0xff : 0x01;
}

// Func_82208: a step along the leg: the longer axis each time, the
// shorter when its accumulator passes the longer distance
void MapWalk::path_step()
{
	uint8_t &left = map_path_.line_steps_left();
	if (!left)
		return;
	--left;
	auto step = [this](bool x) { // .asm_82234
		if (x)
			map_path_.owx_coord1() += map_path_.line_step_x();
		else
			map_path_.owy_coord1() += map_path_.line_step_y();
	};
	uint8_t longer = map_path_.line_longer();
	uint8_t &accumulated = map_path_.line_accumulated();
	accumulated = static_cast<uint8_t>(map_path_.line_shorter() + accumulated);
	bool x_longer = map_path_.line_flags() & 1;
	if (accumulated >= longer) { // .Func_82224
		accumulated = static_cast<uint8_t>(accumulated - longer);
		step(!x_longer);
	}
	step(x_longer); // .Func_8222f
}

// Func_82111: the level's paths (OWLevelPaths, or OWExitPaths at the
// exits), by side
uint16_t MapWalk::level_paths()
{
	uint8_t level = map_path_.map_side_level_id();
	uint16_t table = rom::OW_LEVEL_PATHS;
	if (level >= OW_EXITS) {
		level = static_cast<uint8_t>(level - OW_EXIT_RIGHT);
		table = rom::OW_EXIT_PATHS;
	}
	uint8_t index = static_cast<uint8_t>(level * 4);
	// GetCthWordFromAthTable
	uint16_t side = mem_.word(static_cast<uint16_t>(table + map_path_.next_map_side() * 2));
	return static_cast<uint16_t>(side + index * 2);
}

// Func_81142: Wario facing along the path's leg
void MapWalk::face_path()
{
	uint8_t &flags = map_path_.line_flags();
	uint8_t direction;
	if (has_bit(flags, 0)) // along x: right, or left
		direction = has_bit(flags, 2) ? PAD_LEFT : PAD_RIGHT;
	else // along y: down, or up
		direction = has_bit(flags, 1) ? PAD_UP : PAD_DOWN;
	map_path_.level_arrow_directions1() = direction;
}

// Func_81055: the scene objects around Wario (behind and in front of him)
void MapWalk::update_objects()
{
	SceneObjects(gb_).update_before();
	update_wario();
	SceneObjects(gb_).update_after();
}

// Func_82041: Wario, with his footsteps' sound while he walks, and facing
// the way he goes
void MapWalk::update_wario()
{
	uint8_t &steps = map_path_.map_step_sfx_frames();
	bool reset = map_wario_.map_level() == map_path_.map_side_level_id();
	if (!reset) {
		if (!steps)
			play_sfx(gb_, SFX_12A);
		++steps;
		uint8_t period = has_bit(map_path_.map_run(), 7) ? STEP_SFX_FRAMES / 4 : STEP_SFX_FRAMES;
		reset = steps >= period;
	}
	if (reset)
		steps = 0;

	uint8_t arrows = map_path_.level_arrow_directions1();
	if (arrows != map_path_.shown_level_arrows()) {
		map_path_.shown_level_arrows() = arrows;
		uint8_t oam = OWWARIO_DOWN;
		if (arrows & PAD_UP)
			oam = OWWARIO_UP;
		else if (arrows & PAD_RIGHT)
			oam = OWWARIO_RIGHT;
		else if (arrows & PAD_LEFT)
			oam = OWWARIO_LEFT;
		set_wario_oam(oam);
	}
	draw_wario();
}

// SetOWWarioOAM: Wario's frameset by direction (OWWARIO_*, 0 for none),
// with the walking or the other sprites
void MapWalk::set_wario_oam(uint8_t oam)
{
	static constexpr uint16_t FRAMESETS = ADDR_SetOWWarioOAM__framesets;
	map_wario_.pose() = oam;
	if (!oam)
		return;
	uint16_t sprites = oam < 0x05 ? sprites::SET_WARIO_X05 : sprites::SET_WARIO_NOT_X05;
	uint16_t frameset = mem_.word(static_cast<uint16_t>(FRAMESETS + static_cast<uint8_t>((oam - 1) * 2)));
	map_wario_.frameset() = frameset;
	map_wario_.sprites() = sprites;
	map_wario_.duration() = 0;
	map_wario_.object().frameset_offset() = 0;
}

// Func_8208d: Wario's animation and sprite
void MapWalk::draw_wario()
{
	if (!map_wario_.pose())
		return;
	home::update_ow_animation(gb_, OW_ANIMATION_BANK, map_wario_.object(), map_wario_.frameset());
	const uint8_t first = state::Sprites(gb_).virtual_oam_byte_size();
	home::load_ow_sprite_with_scroll(gb_, OW_ANIMATION_BANK, map_wario_.sprites(), map_wario_.object().oam());
	coop::drew_map_wario(gb_, first);
}

} // namespace wl3::overworld
