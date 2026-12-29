// The temple shaking, with its falling and bouncing rocks (bank56.asm).
#pragma once

#include "map_part.hpp"
#include "../data/named.hpp"

namespace wl3::overworld {

// temple_rock_struct
class TempleRock : public Struct<BANK_wTempleRocks, 4> {
public:
	using Struct::Struct;
	uint8_t &action() const { return byte(0); }
	uint8_t &counter() const { return byte(1); }
	uint8_t &size() const { return byte(2); }
	uint8_t &respawn_time() const { return byte(3); }
};
// 1 to 10
inline TempleRock temple_rock(GB *gb, int n) { return {gb, static_cast<uint16_t>(wTempleRock1 + (n - 1) * TEMPLE_ROCK_STRUCT_LENGTH)}; }

class TempleRocks : public MapPart {
public:
	explicit TempleRocks(GB *gb) : MapPart(gb, rom::HANDLE_TEMPLE_SHAKE_AND_ROCKS_BANK) {}

	void update(); // _HandleTempleShakeAndRocks

private:
	void shake(); // HandleTempleScreenShake
	void next_shake_step();
	void fall(TempleRock rock, SceneObject obj, bool can_be_large, uint8_t x1, uint8_t x2, uint8_t max_y);
	void bounce(TempleRock rock, SceneObject obj, bool fast, bool left, uint8_t x1, uint8_t x2);
	void spawn(SceneObject obj, uint8_t y, uint8_t seed, uint8_t x1, uint8_t x2); // SpawnRock
	void set_size(TempleRock rock, SceneObject obj, uint8_t seed, bool can_be_large);
	void next_action(TempleRock rock);
	uint8_t y_velocity(uint8_t &counter); // GetRockYVel
};

} // namespace wl3::overworld
