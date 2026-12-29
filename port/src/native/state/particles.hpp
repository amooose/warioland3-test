// The particles.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Particles : public Storage {
public:
	using Storage::Storage;

	uint8_t &particles() const { return field<uint8_t, 0>(wParticles); }
	uint8_t &num_particles() const { return field<uint8_t, 0>(wNumParticles); }
	uint8_t &index() const { return field<uint8_t, 0>(wCurParticleIndex); }
	uint8_t &y_coord() const { return field<uint8_t, 0>(wCurParticleYCoord); }
	uint8_t &x_coord() const { return field<uint8_t, 0>(wCurParticleXCoord); }
	uint8_t &frame() const { return field<uint8_t, 0>(wCurParticleFrame); }
	uint8_t &attributes() const { return field<uint8_t, 0>(wCurParticleAttributes); }
	uint8_t &anim_ended() const { return field<uint8_t, 0>(wCurParticleAnimEnded); }

	Particle particle(int n) const; // of MAX_NUM_PARTICLES
};

} // namespace wl3::state
