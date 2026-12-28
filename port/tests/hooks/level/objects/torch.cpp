// The tests' entry points into level/objects/torch.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/objects/torch.cpp"
#include "hook.hpp"

using Torch = wl3::level::Torch;

PORT_EX(Func_40c19, 0, ALL_REGISTERS) { Torch(gb).ember_towards_wario(); }
PORT_EX(TorchEmberCommonFunc, 0, ALL_REGISTERS) { Torch(gb).ember(); }
