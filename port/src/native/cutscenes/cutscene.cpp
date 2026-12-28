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
void Cutscene::place(SceneObject obj, uint8_t y, uint8_t x, uint8_t state)
{
	obj.y() = y;
	obj.x() = x;
	obj.start(state);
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

void Cutscene::rise(SceneObject obj, uint8_t sound_at, uint8_t stop_at, uint8_t dx)
{
	--obj.y();
	obj.x() += dx;
	if (obj.y() == sound_at)
		play_sfx(mem_, SFX_112); // Func_9ce1f
	else if (obj.y() == stop_at)
		advance();
}

// Func_9f0a5: the state's frameset in table (1-based)
uint16_t Cutscene::frameset(uint16_t table, uint8_t state)
{
	uint8_t index = static_cast<uint8_t>(state - 1);
	return mem_.word(static_cast<uint16_t>(table + index * 2));
}

// Func_9f0ae (UpdateOWAnimation): the object, animated
SceneObject Cutscene::animate(SceneObject obj, uint16_t frameset, uint8_t bank)
{
	home::update_ow_animation(gb_, bank, static_cast<uint16_t>(obj.addr() + 4), frameset);
	return obj;
}

// Func_9f0d0: when the animation's over, the object's next state from its
// first frame; whether it was over
bool Cutscene::next_state_when_done(SceneObject obj, uint8_t next)
{
	if (wram_.ow_animation_finished() != 0xff)
		return false;
	obj.start(next);
	return true;
}

// Func_9f0bc and the like (LoadOWSprite)
void Cutscene::draw(SceneObject obj, uint16_t oam, uint8_t bank)
{
	home::load_ow_sprite(gb_, bank, oam, obj.addr());
}

// Func_9fb53: while object 1's y is y_check, a sprite of frame at the
// object's coords
void Cutscene::draw_shadow(SceneObject obj, Shadow shadow, uint8_t y_check, uint8_t frame)
{
	if (object(1).y() != y_check)
		return;
	const SpriteOam sprite = mem_.sprite(static_cast<uint16_t>(wCurSceneObj + shadow * 4));
	sprite.y() = obj.y();
	sprite.x() = obj.x();
	sprite.frame() = frame;
	sprite.attributes() = 0;
	home::load_ow_sprite(gb_, ANIMATION_BANK, ADDR_OAM_bc000, sprite.addr()); // Func_9fb61
}

// .Func_9f52e and the like: the sound at count 1, the count back to 0 at
// period
void Cutscene::loop_sound(uint8_t &counter, uint8_t period, uint16_t sfx)
{
	++counter;
	if (counter == 1)
		play_sfx(mem_, sfx);
	else if (counter >= period)
		counter = 0;
}

// .Func_9f4d8 and the like
void Cutscene::periodic_sound(uint8_t &counter, uint8_t period, uint16_t sfx)
{
	++counter;
	if (counter < period)
		return;
	counter = 0;
	play_sfx(mem_, sfx);
}

// Func_9f3cd and the like: each object in its state's frameset, drawn with
// oam
void Cutscene::animate_all(std::initializer_list<SceneObject> objects, uint16_t framesets, uint16_t oam)
{
	animate_all(objects, framesets, oam, {});
}

void Cutscene::animate_all(std::initializer_list<SceneObject> objects, uint16_t framesets, uint16_t oam,
	std::initializer_list<Next> next)
{
	for (const SceneObject obj : objects) {
		while (obj.state()) {
			animate(obj, frameset(framesets, obj.state()));
			bool again = false;
			for (const Next &n : next) {
				if (obj.state() == n.from) {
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

// Func_9f1f3: object 2 with its shadows
void Cutscene::draw_with_shadows()
{
	draw_shadow(object(2), SHADOW_2, 0x01, 0x02); // Func_9fb75
	draw_shadow(object(2), SHADOW_1, 0x03, 0x05); // Func_9fb97
	animate_all({object(2)}, FUNC_9F1F3_FRAMESETS, ADDR_OAM_bd7a1);
	draw_shadow(object(2), SHADOW_2, 0x01, 0x03); // Func_9fb7e
}

// Func_9ea9e, Func_9eab4: while object 12's y (x), object 10 (11) follows
// Data_9ec16 (Data_9ec41); at its end, both cleared
void Cutscene::move_debris()
{
	auto move = [&](uint8_t &moving, SceneObject debris, uint16_t path) {
		if (!moving || !home::apply_ow_movement(gb_, debris.addr(), path, false, mem_.code_bank()).finished)
			return;
		moving = 0;
		debris.state() = 0;
	};
	move(object(12).y(), object(10), ADDR_Data_9ec16);
	move(object(12).x(), object(11), ADDR_Data_9ec41);
}

} // namespace wl3::cutscenes
