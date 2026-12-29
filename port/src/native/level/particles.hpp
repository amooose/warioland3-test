// The particles: up to 4 small effects at once (a block's debris, dust,
// splashes, bubbles, an owl's feathers, magic...). A new one takes the
// oldest one's slot.
#pragma once

#include "level_part.hpp"
#include "../data/named.hpp"

namespace wl3::level {

class Particles : public LevelPart {
public:
	// Its frames (by the way Wario faces) and sprites
	struct Look {
		uint16_t left, right;
		uint16_t sprites;
	};
	enum class Needs { NOTHING, BOUNCING, MAGIC }; // of Wario, or it goes
	enum class Moves { NO, WITH_WARIO, BEHIND_ON_LEFT, BEHIND_ON_RIGHT, UP };
	enum class Lasts { ONE_ANIMATION, FOR_EVER, WHILE_SLIDING, ON_SCREEN };
	struct Kind {
		Look look;
		Needs needs = Needs::NOTHING;
		Moves moves = Moves::NO;
		Lasts lasts = Lasts::ONE_ANIMATION;
		uint16_t sfx = 0;
	};
	static const Kind *kind(uint8_t id); // null for PARTICLE_NONE

	explicit Particles(GB *gb) : LevelPart(gb, rom::CREATE_PARTICLE_BANK) {}

	void create(uint8_t id); // at hPos
	void create_in_block(uint8_t id, uint16_t block);
	void look_in_block(uint16_t block); // hPos = a block's middle
	void update();
	void update_one(uint8_t id, Particle particle);

	void draw(const Look &look, Particle particle);
	void animate(uint16_t frameset, Particle particle);
	void draw_sprite(uint16_t sprites);

private:
	bool goes_on(const Kind &kind) const;
	void move(const Kind &kind, Particle particle);
	bool finished(const Kind &kind) const;
	void remove(Particle particle);
	state::Particles particles_{gb_};
	state::Sprites sprites_state_{gb_};
};

} // namespace wl3::level
