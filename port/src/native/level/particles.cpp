// The particles (particles.asm). See particles.hpp.
#include "particles.hpp"
#include "object.hpp"
#include "../home/sprites.hpp"

#include <iterator>

namespace wl3::level {

namespace {

constexpr uint16_t COMMON = ADDR_OAM_d20e;

constexpr Particles::Look BUBBLES{ADDR_Frameset_d502, ADDR_Frameset_d50b, COMMON};
constexpr Particles::Look MAGIC_1{ADDR_Frameset_d8e7, ADDR_Frameset_d8e7, ADDR_OAM_d80d};
constexpr Particles::Look MAGIC_2{ADDR_Frameset_d8f4, ADDR_Frameset_d8f4, ADDR_OAM_d80d};
constexpr Particles::Look MAGIC_STOP{ADDR_Frameset_d901, ADDR_Frameset_d901, ADDR_OAM_d80d};
constexpr Particles::Look OWL_FEATHERS{ADDR_Frameset_d7b4, ADDR_Frameset_d7b4, ADDR_OAM_d763};
constexpr Particles::Look TREASURE_GLOW{ADDR_Frameset_d75a, ADDR_Frameset_d75a, ADDR_OAM_d716};
constexpr Particles::Look BUBBLE_BURST{ADDR_Frameset_d622, ADDR_Frameset_d622, ADDR_OAM_d5ae};
constexpr Particles::Look BOUNCY_JUMP{ADDR_Frameset_d591, ADDR_Frameset_d591, ADDR_OAM_d532};
constexpr Particles::Look SNOW{ADDR_Frameset_d806, ADDR_Frameset_d806, ADDR_OAM_d7bd};
constexpr Particles::Look ICE{ADDR_Frameset_d6fd, ADDR_Frameset_d6e4, ADDR_OAM_d62b};
constexpr Particles::Look DUST{ADDR_Frameset_d4c5, ADDR_Frameset_d4c5, COMMON};
constexpr Particles::Look DEBRIS{ADDR_Frameset_d49a, ADDR_Frameset_d49a, COMMON};
constexpr Particles::Look STARS{ADDR_Frameset_d525, ADDR_Frameset_d525, COMMON};
constexpr Particles::Look SMOKE_LARGE{ADDR_Frameset_d4f3, ADDR_Frameset_d4f3, COMMON};
constexpr Particles::Look SMOKE_SMALL{ADDR_Frameset_d4ea, ADDR_Frameset_d4ea, COMMON};
constexpr Particles::Look SPLASH{ADDR_Frameset_d4ba, ADDR_Frameset_d4ba, COMMON};

using Needs = Particles::Needs;
using Moves = Particles::Moves;
using Lasts = Particles::Lasts;

// By PARTICLE_*
constexpr Particles::Kind KINDS[] = {
	{}, // PARTICLE_NONE
	{.look = DEBRIS, .sfx = SFX_BLOCK_BREAK},
	{.look = STARS},
	{.look = SPLASH},
	{.look = DUST},
	{.look = DUST, .moves = Moves::BEHIND_ON_LEFT, .lasts = Lasts::WHILE_SLIDING}, // sliding right
	{.look = DUST, .moves = Moves::BEHIND_ON_RIGHT, .lasts = Lasts::WHILE_SLIDING},
	{.look = SMOKE_LARGE},
	{.look = SMOKE_SMALL},
	{.look = BUBBLES},
	{.look = BOUNCY_JUMP, .needs = Needs::BOUNCING, .moves = Moves::WITH_WARIO},
	{.look = BUBBLE_BURST},
	{.look = ICE},
	{.look = TREASURE_GLOW, .lasts = Lasts::FOR_EVER},
	{.look = OWL_FEATHERS, .moves = Moves::UP, .lasts = Lasts::ON_SCREEN},
	{.look = SNOW},
	{.look = MAGIC_1, .needs = Needs::MAGIC, .moves = Moves::WITH_WARIO, .lasts = Lasts::FOR_EVER},
	{.look = MAGIC_2, .needs = Needs::MAGIC, .moves = Moves::WITH_WARIO, .lasts = Lasts::FOR_EVER},
	{.look = MAGIC_STOP, .moves = Moves::WITH_WARIO},
};

} // namespace

const Particles::Kind *Particles::kind(uint8_t id) { return id && id < std::size(KINDS) ? &KINDS[id] : nullptr; }

// A particle_struct. (The asm goes through it with inc c, so its fields
// stay in a page.)
class Particles::Slot {
public:
	Slot(Memory mem, uint16_t address) : mem_(mem), address_(address) {}

	uint16_t address(uint8_t field) const { return static_cast<uint16_t>((address_ & 0xff00) | static_cast<uint8_t>(address_ + field)); }
	Byte operator[](uint8_t field) const { return mem_[address(field)]; }
	uint16_t y() const { return word(PARTICLE_STRUCT_Y_POS); }
	void set_position(uint16_t y, uint16_t x)
	{
		set_word(PARTICLE_STRUCT_Y_POS, y);
		set_word(PARTICLE_STRUCT_X_POS, x);
	}
	void move_up(uint8_t by)
	{
		const uint16_t to = static_cast<uint16_t>(y() - by);
		(*this)[PARTICLE_STRUCT_Y_POS + 1] = static_cast<uint8_t>(to);
		(*this)[PARTICLE_STRUCT_Y_POS] = static_cast<uint8_t>(to >> 8);
	}

private:
	uint16_t word(uint8_t field) const { return static_cast<uint16_t>((*this)[field] << 8 | (*this)[field + 1]); }
	void set_word(uint8_t field, uint16_t value)
	{
		(*this)[field] = static_cast<uint8_t>(value >> 8);
		(*this)[field + 1] = static_cast<uint8_t>(value);
	}

	Memory mem_;
	uint16_t address_;
};

// ---- A new one ----

void Particles::create(uint8_t id)
{
	const uint8_t index = mem_.cur_particle_index();
	mem_.cur_particle_index() = (index + 1) & (MAX_NUM_PARTICLES - 1);
	Slot slot(mem_, static_cast<uint16_t>(wParticles + static_cast<uint8_t>(index * PARTICLE_STRUCT_LENGTH)));
	if (!slot[PARTICLE_STRUCT_ID])
		++mem_.num_particles();
	slot[PARTICLE_STRUCT_ID] = id;
	slot[PARTICLE_STRUCT_INITIALISED] = FALSE;
	slot.set_position(mem_.pos_y(), mem_.pos_x());
}

void Particles::look_in_block(uint16_t block)
{
	const uint8_t row = static_cast<uint8_t>((block >> 8) - MAP_TOP), column = static_cast<uint8_t>(block);
	const uint8_t rows_above = static_cast<uint8_t>((mem_.block_ptr_bank() - 1) * 2);
	mem_.pos_y() = static_cast<uint16_t>((rows_above << 8) + row * 16 + 16);
	mem_.pos_x() = static_cast<uint16_t>(column * 16 + 8);
}

void Particles::create_in_block(uint8_t id, uint16_t block)
{
	look_in_block(block);
	create(id);
}

// ---- A frame ----

void Particles::update()
{
	if (!mem_.num_particles())
		return;
	for (int n = 0; n < MAX_NUM_PARTICLES; n++) {
		const uint16_t slot = static_cast<uint16_t>(wParticles + n * PARTICLE_STRUCT_LENGTH);
		const uint8_t id = mem_[slot];
		if (id >= NUM_PARTICLES) { // never: the asm would jump past its table
			if (gb_->test.active)
				gb_->test.unrealistic = true;
			return;
		}
		if (id)
			update_one(id, slot);
	}
}

void Particles::update_one(uint8_t id, uint16_t address)
{
	const Kind *found = kind(id);
	if (!found)
		return;
	const Kind &kind = *found;
	if (!goes_on(kind)) {
		remove(address);
		return;
	}
	Slot slot(mem_, address);
	if (slot[PARTICLE_STRUCT_INITIALISED]) {
		move(kind, slot);
	} else {
		slot[PARTICLE_STRUCT_INITIALISED] = TRUE;
		slot[PARTICLE_STRUCT_DURATION] = 0;
		slot[PARTICLE_STRUCT_FRAMESET_OFFSET] = 0;
		if (kind.sfx)
			play_sfx(mem_, kind.sfx);
	}
	draw(kind.look, slot.address(PARTICLE_STRUCT_DURATION));
	if (finished(kind))
		remove(address);
}

bool Particles::goes_on(const Kind &kind) const
{
	switch (kind.needs) {
	case Needs::BOUNCING: return mem_.wario_state() == WST_BOUNCY_AIRBORNE;
	case Needs::MAGIC: return mem_.wario_state() != WST_MAGIC_STOPPING;
	case Needs::NOTHING: break;
	}
	return true;
}

void Particles::move(const Kind &kind, Slot &slot)
{
	int up = 0, right = 0;
	switch (kind.moves) {
	case Moves::NO: return;
	case Moves::UP: slot.move_up(2); return;
	case Moves::WITH_WARIO: break;
	case Moves::BEHIND_ON_LEFT: up = 12, right = -12; break;
	case Moves::BEHIND_ON_RIGHT: up = 12, right = 12; break;
	}
	mem_.pos_y() = static_cast<uint16_t>(mem_.wario_y() - up);
	mem_.pos_x() = static_cast<uint16_t>(mem_.wario_x() + right);
	slot.set_position(mem_.pos_y(), mem_.pos_x());
}

bool Particles::finished(const Kind &kind) const
{
	switch (kind.lasts) {
	case Lasts::ONE_ANIMATION: return mem_.cur_particle_anim_ended();
	case Lasts::WHILE_SLIDING: return mem_.wario_state() != WST_SLIDING;
	case Lasts::ON_SCREEN: return mem_.cur_sprite_y_coord() >= 0xc0; // past its top
	case Lasts::FOR_EVER: break;
	}
	return false;
}

void Particles::remove(uint16_t slot)
{
	mem_[slot] = PARTICLE_NONE;
	--mem_.num_particles();
}

// ---- Drawing ----

// A frameset has a frame and its duration at a time, and $ff at the end
void Particles::animate(uint16_t frameset, uint16_t timer)
{
	Byte duration = mem_[timer], offset = mem_[static_cast<uint16_t>(timer + 1)], frame = mem_[static_cast<uint16_t>(timer + 2)];
	mem_.cur_particle_anim_ended() = FALSE;
	const uint8_t left = duration;
	duration = static_cast<uint8_t>(left - 1);
	if (left)
		return;
	const RomPtr next = RomPtr(gb_, BANK_UpdateParticles, frameset) + offset;
	if (next[0] == 0xff) {
		offset = 0;
		duration = 0;
		mem_.cur_particle_anim_ended() = TRUE;
		return;
	}
	frame = next[0];
	offset += 2;
	duration = next[1];
}

void Particles::draw(const Look &look, uint16_t timer)
{
	animate(mem_.direction() ? look.right : look.left, timer);
	// (from its frame back, some of the steps staying in the page)
	auto back = [](uint16_t at, int n) { return static_cast<uint16_t>((at & 0xff00) | static_cast<uint8_t>(at - n)); };
	const uint16_t frame = static_cast<uint16_t>(timer + 2);
	const uint16_t x = back(static_cast<uint16_t>(frame - 1), 2), y = back(static_cast<uint16_t>(x - 1), 1);
	mem_.cur_particle_frame() = mem_[frame];
	mem_.cur_particle_x_coord() = mem_[x];
	mem_.cur_particle_y_coord() = mem_[y];
	mem_.cur_particle_attributes() = 0;
	draw_sprite(look.sprites);
}

// (against the Hidden Figure, wSCX and wSCY are the window's)
void Particles::draw_sprite(uint16_t sprites)
{
	const bool hidden_figure = mem_.camera_config_flags() == HIDDEN_FIGURE_CAMCONFIG;
	const uint8_t scy = hidden_figure ? mem_.camera_scy().lo() : mem_.scy();
	const uint8_t scx = hidden_figure ? mem_.camera_scx().lo() : mem_.scx();
	mem_.cur_sprite_y_coord() = static_cast<uint8_t>(mem_.cur_particle_y_coord() + OAM_Y_OFS - scy);
	mem_.cur_sprite_x_coord() = static_cast<uint8_t>(mem_.cur_particle_x_coord() + OAM_X_OFS - scx);
	mem_.cur_sprite_frame() = mem_.cur_particle_frame();
	mem_.cur_sprite_attributes() = mem_.cur_particle_attributes();
	home::load_sprite(gb_, RomPtr(gb_, BANK_UpdateParticles, sprites));
}

void update_particles(GB *gb) { Particles(gb).update(); }
void create_particle(GB *gb, uint8_t id) { Particles(gb).create(id); }
void create_particle_in_block(GB *gb, uint16_t block, uint8_t id) { Particles(gb).create_in_block(id, block); }

} // namespace wl3::level

using namespace wl3::level;

// No caller reads a register these leave
PORT_EX(UpdateParticles, 0, ALL_REGISTERS) { Particles(gb).update(); }
PORT_EX(CreateParticle, 0, ALL_REGISTERS) { Particles(gb).create(gb->cpu.b); }
PORT_EX(CreateParticleInBlock, 0, ALL_REGISTERS) { Particles(gb).create_in_block(gb->cpu.b, REG_HL(gb)); }
PORT_EX(Func_ce3e, 0, ALL_REGISTERS) { Particles(gb).look_in_block(REG_HL(gb)); }
PORT_EX(UpdateParticleAnimation, 0, ALL_REGISTERS) { Particles(gb).animate(REG_DE(gb), REG_HL(gb)); }
PORT_EX(LoadParticleSprite, 0, ALL_REGISTERS) { Particles(gb).draw_sprite(REG_HL(gb)); }

// bc = the particle
PORT_EX(ParticleFunc_None, 0, ALL_REGISTERS) {}
PORT_EX(ParticleFunc_Debris, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_DEBRIS, REG_BC(gb)); }
PORT_EX(ParticleFunc_Stars, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_STARS, REG_BC(gb)); }
PORT_EX(ParticleFunc_Splash, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_SPLASH, REG_BC(gb)); }
PORT_EX(ParticleFunc_Dust, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_DUST, REG_BC(gb)); }
PORT_EX(ParticleFunc_SlideDustRight, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_SLIDE_DUST_RIGHT, REG_BC(gb)); }
PORT_EX(ParticleFunc_SlideDustLeft, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_SLIDE_DUST_LEFT, REG_BC(gb)); }
PORT_EX(ParticleFunc_SmokeLarge, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_SMOKE_LARGE, REG_BC(gb)); }
PORT_EX(ParticleFunc_SmokeSmall, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_SMOKE_SMALL, REG_BC(gb)); }
PORT_EX(ParticleFunc_Bubbles, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_BUBBLES, REG_BC(gb)); }
PORT_EX(ParticleFunc_BouncyJump, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_BOUNCY_JUMP, REG_BC(gb)); }
PORT_EX(ParticleFunc_BubbleBurst, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_BUBBLE_BURST, REG_BC(gb)); }
PORT_EX(ParticleFunc_Ice, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_ICE, REG_BC(gb)); }
PORT_EX(ParticleFunc_TreasureGlow, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_TREASURE_GLOW, REG_BC(gb)); }
PORT_EX(ParticleFunc_Owl, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_OWL, REG_BC(gb)); }
PORT_EX(ParticleFunc_Snow, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_SNOW, REG_BC(gb)); }
PORT_EX(ParticleFunc_Magic1, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_MAGIC_1, REG_BC(gb)); }
PORT_EX(ParticleFunc_Magic2, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_MAGIC_2, REG_BC(gb)); }
PORT_EX(ParticleFunc_MagicStop, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_MAGIC_STOP, REG_BC(gb)); }

// bc = its frame duration
PORT_EX(ParticleAnim_Debris, 0, ALL_REGISTERS) { Particles(gb).draw(DEBRIS, REG_BC(gb)); }
PORT_EX(ParticleAnim_Stars, 0, ALL_REGISTERS) { Particles(gb).draw(STARS, REG_BC(gb)); }
PORT_EX(ParticleAnim_Splash, 0, ALL_REGISTERS) { Particles(gb).draw(SPLASH, REG_BC(gb)); }
PORT_EX(ParticleAnim_Dust, 0, ALL_REGISTERS) { Particles(gb).draw(DUST, REG_BC(gb)); }
PORT_EX(ParticleAnim_SmokeLarge, 0, ALL_REGISTERS) { Particles(gb).draw(SMOKE_LARGE, REG_BC(gb)); }
PORT_EX(ParticleAnim_SmokeSmall, 0, ALL_REGISTERS) { Particles(gb).draw(SMOKE_SMALL, REG_BC(gb)); }
PORT_EX(ParticleAnim_Bubbles, 0, ALL_REGISTERS) { Particles(gb).draw(BUBBLES, REG_BC(gb)); }
PORT_EX(ParticleAnim_BouncyJump, 0, ALL_REGISTERS) { Particles(gb).draw(BOUNCY_JUMP, REG_BC(gb)); }
PORT_EX(ParticleAnim_BubbleBurst, 0, ALL_REGISTERS) { Particles(gb).draw(BUBBLE_BURST, REG_BC(gb)); }
PORT_EX(ParticleAnim_Ice, 0, ALL_REGISTERS) { Particles(gb).draw(ICE, REG_BC(gb)); }
PORT_EX(ParticleAnim_TreasureGlow, 0, ALL_REGISTERS) { Particles(gb).draw(TREASURE_GLOW, REG_BC(gb)); }
PORT_EX(ParticleAnim_Owl, 0, ALL_REGISTERS) { Particles(gb).draw(OWL_FEATHERS, REG_BC(gb)); }
PORT_EX(ParticleAnim_Snow, 0, ALL_REGISTERS) { Particles(gb).draw(SNOW, REG_BC(gb)); }
PORT_EX(ParticleAnim_Magic1, 0, ALL_REGISTERS) { Particles(gb).draw(MAGIC_1, REG_BC(gb)); }
PORT_EX(ParticleAnim_Magic2, 0, ALL_REGISTERS) { Particles(gb).draw(MAGIC_2, REG_BC(gb)); }
PORT_EX(ParticleAnim_MagicStop, 0, ALL_REGISTERS) { Particles(gb).draw(MAGIC_STOP, REG_BC(gb)); }
