// The tests' entry points into overworld/epilogue.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/epilogue.cpp"
#include "hook.hpp"

using wl3::overworld::Epilogue;

// Farcalled by the map's sub-state table (C++).
PORT_EX(_InitEpilogue, 0, ALL_REGISTERS) { Epilogue(gb).init(); }
PORT_EX(Func_af13c, 0, ALL_REGISTERS) { Epilogue(gb).update(); }

// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(EpilogueStateTable, 0, ALL_REGISTERS) { wl3::overworld::run_epilogue(gb); }

PORT_COVERED(Func_ae1ce); // done inline
