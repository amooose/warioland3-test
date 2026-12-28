// What the cutscenes share (bank27.asm). See cutscene.hpp.
#include "cutscene.hpp"

#include "../home/ow.hpp"
#include "../home/system.hpp"
#include "../overworld/palettes.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

static_assert(w2d013 + 1 == w2d014);

void Cutscene::unrealistic()
{
	if (gb_->test.active)
		gb_->test.unrealistic = true;
}

// AdvanceCutsceneFunc: the next step, from its frame 0
void Cutscene::advance()
{
	wram_.scene_frames() = 0;
	++wram_.scene_step();
}

// WaitCutsceneFunc
void Cutscene::wait(uint8_t frames)
{
	if (frame() < frames)
		return;
	advance();
}

// EndCutscene, Func_9cd16: the cutscene's over, after frames
void Cutscene::end(uint8_t frames)
{
	if (frame() < frames)
		return;
	finish();
}

void Cutscene::finish()
{
	++wram_.sub_state();
	stop_sfx();
}

void Cutscene::stop_sfx()
{
	mem_.sfx().hi() = 0xff;
	mem_.sfx().lo() = 0x00;
}

// Func_9ccf9 (and the steps' own copies): the object at (x, y) in state
void Cutscene::place(uint16_t obj, uint8_t y, uint8_t x, uint8_t state)
{
	SceneObject object = mem_.scene_object(obj);
	object.y() = y;
	object.x() = x;
	set_state(obj, state);
}

void Cutscene::set_state(uint16_t obj, uint8_t state)
{
	home::set_scene_obj_state(gb_, static_cast<uint16_t>(obj + 6), state);
}

// Func_9cd40
void Cutscene::set_bg_pals_to_load()
{
	wram_.pal_config1_source_hi() = wTempPals1 >> 8;
	wram_.pal_config1_source_lo() = wTempPals1 & 0xff;
	wram_.pal_config1_index() = BGPI_AUTOINC | 0;
	wram_.pal_config1_number() = 8;
	wram_.pal_config1_register() = static_cast<uint8_t>(rBGPI);
}

// Func_9cd5a
void Cutscene::set_ob_pals_to_load()
{
	wram_.pal_config2_source_hi() = wTempPals2 >> 8;
	wram_.pal_config2_source_lo() = wTempPals2 & 0xff;
	wram_.pal_config2_index() = OBPI_AUTOINC | 0;
	wram_.pal_config2_number() = 8;
	wram_.pal_config2_register() = static_cast<uint8_t>(rOBPI);
}

void Cutscene::copy_far(uint8_t bank, uint16_t src, uint16_t dest, uint8_t count)
{
	home::copy_far_bytes(gb_, bank, src, dest, count);
}

// Func_9cdcd: every 6 frames, wSCY by the next of 7 steps, then back by a
// pixel and the next step
void Cutscene::shake_screen()
{
	static_assert(wCollectionLinkStateCounter + 1 == wCollectionScrollMode);
	static constexpr uint8_t DY[7] = {0xfc, 0x04, 0xfd, 0x03, 0xfe, 0x02, 0xff};
	uint8_t &frames = wram_.collection_scroll_mode();
	++frames;
	uint8_t &step = wram_.collection_link_state_counter();
	if (frames < 6)
		return;
	if (step < 7) {
		wram_.scy() += DY[static_cast<uint8_t>(step)];
		frames = 0;
		++step;
		return;
	}
	wram_.scy() += 1;
	frames = 0;
	step = 0;
	advance();
}

// .asm_9e77c and the like
void Cutscene::next_fade(uint8_t bank, uint16_t pals)
{
	copy_temp_pals_to_bg_ob_pals(gb_);
	load_pals1(bank, pals);
	advance();
}

// Func_9cd8d
void Cutscene::whiten()
{
	routines_.in_bank(BANK_Func_85046, ADDR_Func_85046, [&] { overworld::Palettes(gb_).whiten_to_next_step(); });
}

void Cutscene::fade()
{
	routines_.in_bank(BANK_Func_84fff, ADDR_Func_84fff, [&] { overworld::Palettes(gb_).fade_to_next_step(); });
}

// the decompress_* macros (decompress_attrmap and _tiles1 in VRAM bank 1)
void Cutscene::decompress(uint8_t bank, uint16_t src, uint16_t dest, bool vram1)
{
	if (vram1)
		mem_[rVBK] = 1;
	wram_.temp_bank() = bank;
	routines_.in_bank(bank, ADDR_Decompress, [&] { home::decompress(gb_, RomPtr(gb_, bank, src), dest); });
	if (vram1)
		mem_[rVBK] = 0;
}

void Cutscene::load_pals1(uint8_t bank, uint16_t pals)
{
	home::load_far_pals_to_temp_pals1(gb_, bank, pals);
}

void Cutscene::load_pals2(uint8_t bank, uint16_t pals)
{
	home::load_far_pals_to_temp_pals2(gb_, bank, pals);
}

void Cutscene::rise(uint16_t obj, uint8_t sound_at, uint8_t stop_at, uint8_t dx)
{
	uint8_t &at = mem_.scene_object(obj).y();
	--at;
	if (dx)
		mem_.scene_object(obj).x() += dx;
	if (at == sound_at) {
		play_sfx(mem_, SFX_112); // Func_9ce1f
		return;
	}
	if (at == stop_at)
		advance();
}

// Func_9f0a5: the state's frameset in table (1-based)
uint16_t Cutscene::frameset(uint16_t table, uint8_t state)
{
	uint8_t index = static_cast<uint8_t>(state - 1);
	return mem_.word(static_cast<uint16_t>(table + index * 2));
}

// Func_9f0ae (UpdateOWAnimation): the object's animation, by the address of
// its state; returns the object
uint16_t Cutscene::animate(uint16_t state, uint16_t frameset, uint8_t bank)
{
	// dec c / dec c: the duration, two bytes before the state
	uint16_t duration = static_cast<uint16_t>((state & 0xff00) | static_cast<uint8_t>(state - 2));
	home::update_ow_animation(gb_, bank, duration, frameset);
	return static_cast<uint16_t>((duration & 0xff00) | (duration & 0xf8));
}

// Func_9f0d0: when the animation's over, the object's next state from its
// first frame; whether it was over
bool Cutscene::next_state_when_done(uint16_t obj, uint8_t next)
{
	if (wram_.ow_animation_finished() != 0xff)
		return false;
	mem_.scene_object(obj).start(next);
	return true;
}

// Func_9f0bc and the like (LoadOWSprite)
void Cutscene::draw(uint16_t obj, uint16_t oam, uint8_t bank)
{
	home::load_ow_sprite(gb_, bank, oam, obj);
}

// Func_9fb53: while wSceneObj1YCoord is y_check, a sprite of frame at the
// object's coords, through a 4-byte slot at dest (in wCurSceneObj)
void Cutscene::draw_shadow(uint16_t obj, uint16_t dest, uint8_t y_check, uint8_t frame)
{
	if (mem_.scene_obj1_y_coord() != y_check)
		return;
	mem_[dest] = mem_[obj];
	mem_[static_cast<uint16_t>(dest + 1)] = mem_[static_cast<uint16_t>((obj & 0xff00) | static_cast<uint8_t>(obj + 1))];
	mem_.sprite(dest).frame() = frame;
	mem_.sprite(dest).attributes() = 0;
	draw(static_cast<uint16_t>(dest & 0xfffc), ADDR_OAM_bc000); // Func_9fb61
}

// .Func_9f52e and the like: the sound at count 1, the count back to 0 at
// period
void Cutscene::loop_sound(uint16_t counter, uint8_t period, uint16_t sfx)
{
	Byte c = mem_[counter];
	++c;
	if (c == 1) {
		play_sfx(mem_, sfx);
		return;
	}
	if (c >= period)
		c = 0;
}

// .Func_9f4d8 and the like
void Cutscene::periodic_sound(uint16_t counter, uint8_t period, uint16_t sfx)
{
	Byte c = mem_[counter];
	++c;
	if (c < period)
		return;
	c = 0;
	play_sfx(mem_, sfx);
}

// Func_9f3cd and the like: each object (by the address of its state) in
// its state's frameset, drawn with oam
void Cutscene::animate_all(std::initializer_list<uint16_t> states, uint16_t framesets, uint16_t oam)
{
	for (uint16_t state : states) {
		uint8_t s = mem_[state];
		if (!s)
			continue;
		draw(animate(state, frameset(framesets, s)), oam);
	}
}

void Cutscene::animate_all(std::initializer_list<uint16_t> states, uint16_t framesets, uint16_t oam,
	std::initializer_list<Next> next)
{
	for (uint16_t state : states) {
		for (;;) {
			uint8_t s = mem_[state];
			if (!s)
				break;
			uint16_t obj = animate(state, frameset(framesets, s));
			uint8_t now = mem_[state];
			bool again = false;
			for (const Next &n : next) {
				if (now == n.from) {
					again = next_state_when_done(obj, n.to);
					break;
				}
			}
			if (again)
				continue;
			draw(obj, oam);
			break;
		}
	}
}

constexpr uint16_t FUNC_9F1F3_FRAMESETS = ADDR_Func_9f1f3 + 0x2a; // Func_9f1f3.framesets

// InitCutscene02, InitCutscene04
void Cutscene::load_north(uint16_t pals2, uint8_t pals2_bank, void (*load_gfx)(GB *gb))
{
	load_pals1(BANK_Pals_b8200, ADDR_Pals_b8200);
	load_pals2(pals2_bank, pals2);
	load_gfx(gb_);
	load_cutscene_bg_maps(gb_, 1);
	load_cutscene_bg_maps(gb_, 2);
}

// Func_9f1f3: wSceneObj2 with its shadows
void Cutscene::draw_with_shadows()
{
	draw_shadow(wSceneObj2, wCurSceneObjDuration, 0x01, 0x02); // Func_9fb75
	draw_shadow(wSceneObj2, wCurSceneObj, 0x03, 0x05); // Func_9fb97
	animate_all({wSceneObj2State}, FUNC_9F1F3_FRAMESETS, ADDR_OAM_bd7a1);
	draw_shadow(wSceneObj2, wCurSceneObjDuration, 0x01, 0x03); // Func_9fb7e
}

// Func_9ea9e, Func_9eab4: while wSceneObj12's y (x), wSceneObj10 (11)
// follows Data_9ec16 (Data_9ec41); at its end, both cleared with what
// ApplyOWMovement leaves in a
void Cutscene::move_debris()
{
	static constexpr struct {
		uint16_t flag, obj, path;
	} DEBRIS[2] = {
		{wSceneObj12YCoord, wSceneObj10, ADDR_Data_9ec16},
		{wSceneObj12XCoord, wSceneObj11, ADDR_Data_9ec41},
	};
	for (const auto &d : DEBRIS) {
		if (!mem_[d.flag])
			continue;
		if (!home::apply_ow_movement(gb_, d.obj, d.path, false, mem_.code_bank()).finished)
			continue;
		mem_[d.flag] = 0;
		mem_.scene_object(d.obj).state() = 0;
	}
}

} // namespace wl3::cutscenes
