// bank56.asm's small scene object scripts: the music box's notes (Func_15848a,
// a cutscene of bank2b's) and the six objects of the prologue's map
// function (Func_15868e, bank2d's). See overworld.hpp.
#include "temple_notes.hpp"
#include "overworld.hpp"

namespace wl3::overworld {

namespace {

// The notes' steps and frames. The asm's labels for the third and fifth
// are one byte off the wTempleMusicBox structs (wPlanePart2Counter,
// wTempleMusicBox5Counter): those are the bytes it uses.
constexpr StepTimerFields STAFF = {&GameState::unk_2d8a0, &GameState::unk_2d8a1};
constexpr StepTimerFields NOTE1 = {&GameState::temple_music_box1, &GameState::temple_music_box1_counter};
constexpr StepTimerFields NOTE2 = {&GameState::plane_part2_counter, &GameState::temple_music_box3};
constexpr StepTimerFields NOTE3 = {&GameState::temple_music_box4, &GameState::temple_music_box4_counter};
constexpr StepTimerFields NOTE4 = {&GameState::temple_music_box5_counter, &GameState::pal_fade2_colour3_green_unk1};

// Func_15848a.data_1 and .data_2: a note's rise by frame, to $80
constexpr uint16_t RISE_SLOW = ADDR_Func_15848a__data_1;
constexpr uint16_t RISE_FAST = ADDR_Func_15848a__data_2;
constexpr uint8_t RISE_END = 0x80;

constexpr uint8_t NOTE_STATE = 0x15;
constexpr uint8_t NOTE_FADE_STATE = 0x14;
constexpr uint8_t STAFF_STATE = 0x16;

// Func_15868e: the six objects' steps. Each object goes round them in its
// own order: appear at a spot (with state $29 or $2a, by rDIV), then move
// along a path, three times, then back to step 1.
enum class Kind : uint8_t { Idle, Appear, Move, Restart };
struct Step {
	Kind kind;
	uint8_t y, x; // APPEAR: where
	uint16_t path; // MOVE: the ApplyOWMovement data
};
constexpr Step IDLE = {Kind::Idle, 0, 0, 0};
constexpr Step AT_869 = {Kind::Appear, 0x30, 0x50, 0}; // .Func_158869
constexpr Step AT_87B = {Kind::Appear, 0x2e, 0x4e, 0}; // .Func_15887b
constexpr Step AT_882 = {Kind::Appear, 0x2e, 0x52, 0}; // .Func_158882
constexpr Step AT_889 = {Kind::Appear, 0x31, 0x4f, 0}; // .Func_158889
constexpr Step AT_890 = {Kind::Appear, 0x31, 0x51, 0}; // .Func_158890
constexpr Step PATH_897 = {Kind::Move, 0, 0, ADDR_Data_158897};
constexpr Step PATH_8DE = {Kind::Move, 0, 0, ADDR_Data_1588de};
constexpr Step PATH_925 = {Kind::Move, 0, 0, ADDR_Data_158925};
constexpr Step AGAIN = {Kind::Restart, 0, 0, 0};

struct PrologueObject {
	Field step;
	int obj;
	bool mirrored;
	Step steps[8];
};
// in the order Func_15868e runs them
constexpr PrologueObject PROLOGUE_OBJECTS[6] = {
	{&GameState::unk_2d150, 2, false, {IDLE, AT_87B, PATH_897, AT_869, PATH_8DE, AT_889, PATH_925, AGAIN}},
	{&GameState::unk_2d151, 3, true, {IDLE, AT_882, PATH_897, AT_869, PATH_8DE, AT_890, PATH_925, AGAIN}},
	{&GameState::unk_d152, 5, false, {IDLE, AT_869, PATH_8DE, AT_889, PATH_925, AT_87B, PATH_897, AGAIN}},
	{&GameState::unk_d153, 8, true, {IDLE, AT_869, PATH_8DE, AT_890, PATH_925, AT_882, PATH_897, AGAIN}},
	{&GameState::unk_d154, 9, false, {IDLE, AT_889, PATH_925, AT_87B, PATH_897, AT_869, PATH_8DE, AGAIN}},
	{&GameState::unk_d155, 10, true, {IDLE, AT_890, PATH_925, AT_882, PATH_897, AT_869, PATH_8DE, AGAIN}},
};
constexpr uint8_t PROLOGUE_OBJ_STATE = 0x29;

} // namespace

// ---------------------------------------------------------------------------
// Func_15848a: the notes

void TempleNotes::update_notes()
{
	staff(); // .Func_15849a
	note(mem_[NOTE1], object(5), 0, 0xf8, 0xfd, RISE_SLOW, 0); // .Func_1584da
	note(mem_[NOTE2], object(6), 10, 0xf8, 0x03, RISE_SLOW, 0); // .Func_158529
	note(mem_[NOTE3], object(7), 0, 0xfa, 0xfc, RISE_FAST, 0xff); // .Func_15858c
	note(mem_[NOTE4], object(8), 8, 0xf0, 0x06, RISE_FAST, 1); // .Func_1585e1
}

// .Func_15849a: object 1 rises from y $18 above object 9, a pixel every
// 4 frames, to $58
void TempleNotes::staff()
{
	const StepTimer timer = mem_[STAFF];
	uint8_t &counter = timer.frames;
	++counter;
	uint8_t &action = timer.step;
	switch (action) {
	case 0:
		counter = 0;
		return;
	case 1:
		object(1).y() = 0x18;
		object(1).x() = object(9).x();
		set_state(object(1), STAFF_STATE);
		counter = 0;
		++action;
		return;
	case 2: {
		if (counter & 0x03)
			return;
		uint8_t &y = object(1).y();
		++y;
		if (y != 0x58)
			return;
		object(1).state() = 0;
		action = 0;
		return;
	}
	default:
		unrealistic();
		return;
	}
}

// A note from object 1 (dy, dx from it), rising along a table, its
// x stepping by x_step on odd frames. The second and fourth wait first (10
// and 8 frames) and come round again while object 1 is shown.
void TempleNotes::note(StepTimer timer, SceneObject obj, uint8_t waits, uint8_t dy, uint8_t dx, uint16_t rise, uint8_t x_step)
{
	uint8_t &counter = timer.frames;
	++counter;
	uint8_t &action = timer.step;
	auto next = [&] { timer.next(); };
	uint8_t step = action;
	// the notes that wait have a step for it after the first
	if (waits && step >= 1) {
		if (step == 1) {
			if (counter < waits)
				return;
			next();
			return;
		}
		if (step == 4) {
			action = object(1).state() ? 2 : 0;
			return;
		}
		step = static_cast<uint8_t>(step - 1);
	}
	switch (step) {
	case 0:
		if (!object(1).state())
			return;
		next();
		return;
	case 1:
		obj.y() = static_cast<uint8_t>(object(1).y() + dy);
		obj.x() = static_cast<uint8_t>(object(1).x() + dx);
		set_state(obj, NOTE_STATE);
		next();
		return;
	case 2: { // .Func_15864a / .Func_15866e: the rise
		uint8_t frame = counter;
		uint8_t by = mem_[static_cast<uint16_t>(rise + frame)];
		if (by == RISE_END) {
			obj.state() = 0;
			if (waits)
				next();
			else
				action = 0;
			return;
		}
		uint8_t &y = obj.y();
		y += by;
		if (x_step && (counter & 1)) {
			uint8_t &x = obj.x();
			x += x_step;
		}
		if (counter == 3)
			obj.state() = NOTE_FADE_STATE;
		return;
	}
	default:
		unrealistic();
		return;
	}
}

// ---------------------------------------------------------------------------
// Func_15868e: the prologue's six objects

void TempleNotes::update_prologue_objects()
{
	for (const auto &o : PROLOGUE_OBJECTS) {
		uint8_t &step = mem_[o.step];
		if (step >= 8) {
			unrealistic();
			continue;
		}
		const Step &s = o.steps[step];
		const SceneObject obj = object(o.obj);
		switch (s.kind) {
		case Kind::Idle:
			break;
		case Kind::Appear: { // .Func_158869 and the like
			obj.y() = s.y;
			obj.x() = s.x;
			set_state(obj, static_cast<uint8_t>((mem_[rDIV] & 1) + PROLOGUE_OBJ_STATE));
			++step;
			break;
		}
		case Kind::Move:
			if (!move(obj, s.path, o.mirrored))
				++step;
			break;
		case Kind::Restart:
			step = 1;
			break;
		}
	}
}

} // namespace wl3::overworld

using wl3::overworld::TempleNotes;

// Only farcalled; their callers reload what they use after.
PORT_EX(Func_15848a, 0, ALL_REGISTERS) { TempleNotes(gb).update_notes(); }
PORT_EX(Func_15868e, 0, ALL_REGISTERS) { TempleNotes(gb).update_prologue_objects(); }
