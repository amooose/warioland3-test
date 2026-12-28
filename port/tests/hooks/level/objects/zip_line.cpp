// The tests' entry points into level/objects/zip_line.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/objects/zip_line.cpp"
#include "hook.hpp"

using ZipLine = wl3::level::ZipLine;

PORT_LOCAL_EX(ZipLineFunc, Func_49356, 0, ALL_REGISTERS) { ZipLine(gb).reset(); }
PORT_LOCAL_EX(ZipLineFunc, Func_49418, 0, ALL_REGISTERS) { ZipLine(gb).move(); }
