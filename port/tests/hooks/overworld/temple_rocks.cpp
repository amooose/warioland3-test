// The tests' entry points into overworld/temple_rocks.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/temple_rocks.cpp"
#include "hook.hpp"

using wl3::overworld::TempleRocks;

// Only farcalled, by HandleTempleShakeAndRocks, whose callers reload every
// register they use.
PORT_EX(_HandleTempleShakeAndRocks, 0, ALL_REGISTERS) { TempleRocks(gb).update(); }

PORT_COVERED(HandleTempleScreenShake);
PORT_COVERED(Func_1580c8);
PORT_COVERED(StubTempleRockFunc);
PORT_COVERED(SetTempleRockSize_WithLarge);
PORT_COVERED(SetTempleRockSize_WithoutLarge);
PORT_COVERED(SpawnRock_Top);
PORT_COVERED(SpawnRock);
PORT_COVERED(SpawnRock_Bottom);
PORT_COVERED(PlayFallingRockSFX);
PORT_COVERED(HandleTempleRock1Fall);
PORT_COVERED(HandleTempleRock2Fall);
PORT_COVERED(HandleTempleRock3Fall);
PORT_COVERED(HandleTempleRock4Fall);
PORT_COVERED(HandleTempleRock5Fall);
PORT_COVERED(HandleTempleRock6Fall);
PORT_COVERED(GetRockYVel);
PORT_COVERED(HandleTempleRock7Bounce);
PORT_COVERED(HandleTempleRock8Bounce);
PORT_COVERED(HandleTempleRock9Bounce);
PORT_COVERED(HandleTempleRock10Bounce);
PORT_COVERED(BounceTempleRockRight);
PORT_COVERED(BounceTempleRockLeft);
