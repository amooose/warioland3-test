// The particles (particles.asm). See particles.hpp.
#include "particles.hpp"
#include "object.hpp"
#include "../home/sprites.hpp"
#include "../data/named.hpp"
#include "../data/level/particles.hpp"

#include <iterator>

namespace wl3::level {

namespace {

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

// ---- A new one ----

void Particles::create(uint8_t id)
{
	const uint8_t index = particles_.index();
	particles_.index() = (index + 1) & (MAX_NUM_PARTICLES - 1);
	const Particle particle = particles_.particle(index & 0x0f);
	if (!particle.id())
		++particles_.num_particles();
	particle.id() = id;
	particle.initialised() = FALSE;
	particle.y() = blocks_state_.pos_y();
	particle.x() = blocks_state_.pos_x();
}

void Particles::look_in_block(uint16_t block)
{
	const uint8_t row = static_cast<uint8_t>((block >> 8) - MAP_TOP), column = static_cast<uint8_t>(block);
	const uint8_t rows_above = static_cast<uint8_t>((blocks_state_.block_ptr_bank() - 1) * 2);
	blocks_state_.pos_y() = static_cast<uint16_t>((rows_above << 8) + row * 16 + 16);
	blocks_state_.pos_x() = static_cast<uint16_t>(column * 16 + 8);
}

void Particles::create_in_block(uint8_t id, uint16_t block)
{
	look_in_block(block);
	create(id);
}

// ---- A frame ----

void Particles::update()
{
	if (!particles_.num_particles())
		return;
	for (int n = 0; n < MAX_NUM_PARTICLES; n++) {
		const Particle particle = particles_.particle(n);
		const uint8_t id = particle.id();
		if (id >= NUM_PARTICLES) { // never: the asm would jump past its table
			impossible(gb_);
			return;
		}
		if (id)
			update_one(id, particle);
	}
}

void Particles::update_one(uint8_t id, Particle particle)
{
	const Kind *found = kind(id);
	if (!found)
		return;
	const Kind &kind = *found;
	if (!goes_on(kind)) {
		remove(particle);
		return;
	}
	if (particle.initialised()) {
		move(kind, particle);
	} else {
		particle.initialised() = TRUE;
		particle.duration() = 0;
		particle.frameset_offset() = 0;
		if (kind.sfx)
			play_sfx(gb_, kind.sfx);
	}
	draw(kind.look, particle);
	if (finished(kind))
		remove(particle);
}

bool Particles::goes_on(const Kind &kind) const
{
	switch (kind.needs) {
	case Needs::BOUNCING: return wario_.state() == WST_BOUNCY_AIRBORNE;
	case Needs::MAGIC: return wario_.state() != WST_MAGIC_STOPPING;
	case Needs::NOTHING: break;
	}
	return true;
}

void Particles::move(const Kind &kind, Particle particle)
{
	int up = 0, right = 0;
	switch (kind.moves) {
	case Moves::NO: return;
	case Moves::UP: particle.y() -= 2; return;
	case Moves::WITH_WARIO: break;
	case Moves::BEHIND_ON_LEFT: up = 12, right = -12; break;
	case Moves::BEHIND_ON_RIGHT: up = 12, right = 12; break;
	}
	blocks_state_.pos_y() = static_cast<uint16_t>(wario_.y() - up);
	blocks_state_.pos_x() = static_cast<uint16_t>(wario_.x() + right);
	particle.y() = blocks_state_.pos_y();
	particle.x() = blocks_state_.pos_x();
}

bool Particles::finished(const Kind &kind) const
{
	switch (kind.lasts) {
	case Lasts::ONE_ANIMATION: return particles_.anim_ended();
	case Lasts::WHILE_SLIDING: return wario_.state() != WST_SLIDING;
	case Lasts::ON_SCREEN: return sprites_state_.cur_sprite_y_coord() >= 0xc0; // past its top
	case Lasts::FOR_EVER: break;
	}
	return false;
}

void Particles::remove(Particle particle)
{
	particle.id() = PARTICLE_NONE;
	--particles_.num_particles();
}

// ---- Drawing ----

// A frameset has a frame and its duration at a time, and $ff at the end
void Particles::animate(uint16_t frameset, Particle particle)
{
	uint8_t &duration = particle.duration(), &offset = particle.frameset_offset();
	particles_.anim_ended() = FALSE;
	if (duration--)
		return;
	const RomPtr next = RomPtr(gb_, rom::UPDATE_PARTICLES_BANK, frameset) + offset;
	if (next[0] == 0xff) {
		offset = 0;
		duration = 0;
		particles_.anim_ended() = TRUE;
		return;
	}
	particle.frame() = next[0];
	offset += 2;
	duration = next[1];
}

void Particles::draw(const Look &look, Particle particle)
{
	animate(wario_.direction() ? look.right : look.left, particle);
	particles_.frame() = particle.frame();
	particles_.x_coord() = particle.x().lo();
	particles_.y_coord() = particle.y().lo();
	particles_.attributes() = 0;
	draw_sprite(look.sprites);
}

// (against the Hidden Figure, wSCX and wSCY are the window's)
void Particles::draw_sprite(uint16_t sprites)
{
	const bool hidden_figure = camera_.config_flags() == HIDDEN_FIGURE_CAMCONFIG;
	const uint8_t scy = hidden_figure ? camera_.scy().lo() : screen_.scy();
	const uint8_t scx = hidden_figure ? camera_.scx().lo() : screen_.scx();
	sprites_state_.cur_sprite_y_coord() = static_cast<uint8_t>(particles_.y_coord() + OAM_Y_OFS - scy);
	sprites_state_.cur_sprite_x_coord() = static_cast<uint8_t>(particles_.x_coord() + OAM_X_OFS - scx);
	sprites_state_.cur_sprite_frame() = particles_.frame();
	sprites_state_.cur_sprite_attributes() = particles_.attributes();
	home::load_sprite(gb_, RomPtr(gb_, rom::UPDATE_PARTICLES_BANK, sprites));
}

void update_particles(GB *gb) { Particles(gb).update(); }
void create_particle(GB *gb, uint8_t id) { Particles(gb).create(id); }
void create_particle_in_block(GB *gb, uint16_t block, uint8_t id) { Particles(gb).create_in_block(id, block); }

} // namespace wl3::level
