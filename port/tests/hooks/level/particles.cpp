// The tests' entry points into level/particles.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/particles.cpp"
#include "hook.hpp"

using namespace wl3::level;

// The particle a register points at (the asm's steps through it stay in the
// page, so it does too)
static wl3::Particle particle_at(GB *gb, int address)
{
	const bool banked = (address & 0xf000) == 0xd000; // they're all in bank 0
	if (gb->test.active && (banked || (address & 0xff) > 0x100 - PARTICLE_STRUCT_LENGTH))
		gb->test.unrealistic = true;
	return wl3::Particle(gb, static_cast<uint16_t>(address));
}

// No caller reads a register these leave
PORT_EX(UpdateParticles, 0, ALL_REGISTERS) { Particles(gb).update(); }
PORT_EX(CreateParticle, 0, ALL_REGISTERS) { Particles(gb).create(gb->cpu.b); }
PORT_EX(CreateParticleInBlock, 0, ALL_REGISTERS) { Particles(gb).create_in_block(gb->cpu.b, REG_HL(gb)); }
PORT_EX(Func_ce3e, 0, ALL_REGISTERS) { Particles(gb).look_in_block(REG_HL(gb)); }
PORT_EX(UpdateParticleAnimation, 0, ALL_REGISTERS) { Particles(gb).animate(REG_DE(gb), particle_at(gb, REG_HL(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(LoadParticleSprite, 0, ALL_REGISTERS) { Particles(gb).draw_sprite(REG_HL(gb)); }

// bc = the particle
PORT_EX(ParticleFunc_None, 0, ALL_REGISTERS) {}
PORT_EX(ParticleFunc_Debris, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_DEBRIS, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_Stars, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_STARS, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_Splash, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_SPLASH, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_Dust, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_DUST, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_SlideDustRight, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_SLIDE_DUST_RIGHT, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_SlideDustLeft, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_SLIDE_DUST_LEFT, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_SmokeLarge, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_SMOKE_LARGE, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_SmokeSmall, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_SMOKE_SMALL, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_Bubbles, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_BUBBLES, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_BouncyJump, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_BOUNCY_JUMP, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_BubbleBurst, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_BUBBLE_BURST, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_Ice, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_ICE, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_TreasureGlow, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_TREASURE_GLOW, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_Owl, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_OWL, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_Snow, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_SNOW, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_Magic1, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_MAGIC_1, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_Magic2, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_MAGIC_2, particle_at(gb, REG_BC(gb))); }
PORT_EX(ParticleFunc_MagicStop, 0, ALL_REGISTERS) { Particles(gb).update_one(PARTICLE_MAGIC_STOP, particle_at(gb, REG_BC(gb))); }

// bc = its frame duration
PORT_EX(ParticleAnim_Debris, 0, ALL_REGISTERS) { Particles(gb).draw(DEBRIS, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(ParticleAnim_Stars, 0, ALL_REGISTERS) { Particles(gb).draw(STARS, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(ParticleAnim_Splash, 0, ALL_REGISTERS) { Particles(gb).draw(SPLASH, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(ParticleAnim_Dust, 0, ALL_REGISTERS) { Particles(gb).draw(DUST, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(ParticleAnim_SmokeLarge, 0, ALL_REGISTERS) { Particles(gb).draw(SMOKE_LARGE, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(ParticleAnim_SmokeSmall, 0, ALL_REGISTERS) { Particles(gb).draw(SMOKE_SMALL, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(ParticleAnim_Bubbles, 0, ALL_REGISTERS) { Particles(gb).draw(BUBBLES, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(ParticleAnim_BouncyJump, 0, ALL_REGISTERS) { Particles(gb).draw(BOUNCY_JUMP, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(ParticleAnim_BubbleBurst, 0, ALL_REGISTERS) { Particles(gb).draw(BUBBLE_BURST, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(ParticleAnim_Ice, 0, ALL_REGISTERS) { Particles(gb).draw(ICE, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(ParticleAnim_TreasureGlow, 0, ALL_REGISTERS) { Particles(gb).draw(TREASURE_GLOW, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(ParticleAnim_Owl, 0, ALL_REGISTERS) { Particles(gb).draw(OWL_FEATHERS, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(ParticleAnim_Snow, 0, ALL_REGISTERS) { Particles(gb).draw(SNOW, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(ParticleAnim_Magic1, 0, ALL_REGISTERS) { Particles(gb).draw(MAGIC_1, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(ParticleAnim_Magic2, 0, ALL_REGISTERS) { Particles(gb).draw(MAGIC_2, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
PORT_EX(ParticleAnim_MagicStop, 0, ALL_REGISTERS) { Particles(gb).draw(MAGIC_STOP, particle_at(gb, REG_BC(gb) - PARTICLE_STRUCT_DURATION)); }
