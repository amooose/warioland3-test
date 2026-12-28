// The tests' entry points into overworld/temple_notes.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/temple_notes.cpp"
#include "hook.hpp"

using wl3::overworld::TempleNotes;

// Only farcalled; their callers reload what they use after.
PORT_EX(Func_15848a, 0, ALL_REGISTERS) { TempleNotes(gb).update_notes(); }
PORT_EX(Func_15868e, 0, ALL_REGISTERS) { TempleNotes(gb).update_prologue_objects(); }
