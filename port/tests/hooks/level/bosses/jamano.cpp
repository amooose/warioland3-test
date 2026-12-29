// The tests' entry points into level/bosses/jamano.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/bosses/jamano.cpp"
#include "hook.hpp"

using wl3::level::Jamano;
using wl3::level::JamanoHat;
using wl3::level::HatPlatform;
using wl3::level::Skull;

PORT_LOCAL_EX(JamanoFunc, Func_54ee4, 0, ALL_REGISTERS) { Jamano(gb).face_y(); }
PORT_LOCAL_EX(JamanoFunc, Func_54f55, 0, ALL_REGISTERS) { Jamano(gb).face_wario(); }
PORT_EX(Func_554bc, 0, ALL_REGISTERS) 
{
	// hl = its substate, e = the high byte of its frameset's low byte
	const uint16_t object = static_cast<uint16_t>(REG_HL(gb) - OBJ_SUBSTATE);
	if (gb->test.active && ((object & (OBJ_STRUCT_LENGTH - 1)) || gb->cpu.e != static_cast<uint8_t>(object + OBJ_FRAMESET_PTR + 1)))
		gb->test.unrealistic = true;
	const wl3::Memory mem(gb);
	Jamano::hammer_frame(wl3::state::Bosses(gb).doll_boy_hammer_range(), wl3::state::Object(gb).at(object));
}
PORT_EX(Func_55407, 0, ALL_REGISTERS) { Jamano(gb).hammer_range(); }
PORT_LOCAL_EX(Func_55407, Func_5548b, 0, ALL_REGISTERS) { Jamano(gb).find_jamano(); }


PORT_LOCAL_EX(SkullFunc, Func_553e8, 0, ALL_REGISTERS) { Skull(gb).flicker(); }
