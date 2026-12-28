// The temple shaking, with its falling and bouncing rocks (bank56.asm).
#pragma once

#include "map_part.hpp"

namespace wl3::overworld {

class TempleRocks : public MapPart {
public:
	explicit TempleRocks(GB *gb) : MapPart(gb, BANK__HandleTempleShakeAndRocks) {}

	void update(); // _HandleTempleShakeAndRocks

private:
	void shake(); // HandleTempleScreenShake
	void next_shake_step();
	void fall(uint16_t rock, uint16_t obj, bool can_be_large, uint8_t x1, uint8_t x2, uint8_t max_y);
	void bounce(uint16_t rock, uint16_t obj, bool fast, bool left, uint8_t x1, uint8_t x2);
	void spawn(uint16_t obj, uint8_t y, uint8_t seed, uint8_t x1, uint8_t x2); // SpawnRock
	void set_size(uint16_t rock, uint16_t obj, uint8_t seed, bool can_be_large);
	void next_action(uint16_t rock);
	uint8_t y_velocity(Byte counter); // GetRockYVel
	bool move(uint16_t obj, uint16_t data, bool left); // ApplyOWMovement(_Mirrored)
};

} // namespace wl3::overworld
