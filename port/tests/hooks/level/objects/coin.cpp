// The tests' entry points into level/objects/coin.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/objects/coin.cpp"
#include "hook.hpp"

using Coin = wl3::level::Coin;

PORT_LOCAL_EX(CoinFunc, Init, 0, ALL_REGISTERS) { Coin(gb).set_up(); }
PORT_LOCAL_EX(CoinFunc, StartMovement, 0, ALL_REGISTERS) { Coin(gb).start_moving(); }
PORT_LOCAL_EX(CoinFunc, Move1Start, 0, ALL_REGISTERS) { Coin(gb).hop(0, true); }
PORT_LOCAL_EX(CoinFunc, Move1, 0, ALL_REGISTERS) { Coin(gb).hop(0, false); }
PORT_LOCAL_EX(CoinFunc, Move2Start, 0, ALL_REGISTERS) { Coin(gb).hop(1, true); }
PORT_LOCAL_EX(CoinFunc, Move2, 0, ALL_REGISTERS) { Coin(gb).hop(1, false); }
PORT_LOCAL_EX(CoinFunc, Move3Start, 0, ALL_REGISTERS) { Coin(gb).hop(2, true); }
PORT_LOCAL_EX(CoinFunc, Move3, 0, ALL_REGISTERS) { Coin(gb).hop(2, false); }
PORT_LOCAL_EX(CoinFunc, Move4Start, 0, ALL_REGISTERS) { Coin(gb).hop(3, true); }
PORT_LOCAL_EX(CoinFunc, Move4, 0, ALL_REGISTERS) { Coin(gb).hop(3, false); }
PORT_LOCAL_EX(CoinFunc, Move5Start, 0, ALL_REGISTERS) { Coin(gb).hop(4, true); }
PORT_LOCAL_EX(CoinFunc, Move5, 0, ALL_REGISTERS) { Coin(gb).hop(4, false); }
PORT_LOCAL_EX(CoinFunc, Move6Start, 0, ALL_REGISTERS) { Coin(gb).hop(5, true); }
PORT_LOCAL_EX(CoinFunc, Move6, 0, ALL_REGISTERS) { Coin(gb).hop(5, false); }
PORT_LOCAL_EX(CoinFunc, FallLeftStart, 0, ALL_REGISTERS) { Coin(gb).fall(false, true); }
PORT_LOCAL_EX(CoinFunc, FallLeft, 0, ALL_REGISTERS) { Coin(gb).fall(false, false); }
PORT_LOCAL_EX(CoinFunc, FallRightStart, 0, ALL_REGISTERS) { Coin(gb).fall(true, true); }
PORT_LOCAL_EX(CoinFunc, FallRight, 0, ALL_REGISTERS) { Coin(gb).fall(true, false); }
PORT_LOCAL_EX(CoinFunc, State10, 0, ALL_REGISTERS) { Coin(gb).slide(false); }
PORT_LOCAL_EX(CoinFunc, State11, 0, ALL_REGISTERS) { Coin(gb).slide(true); }
PORT_LOCAL_EX(CoinFunc, State12, 0, ALL_REGISTERS) { Coin(gb).rest(0x13); }
PORT_LOCAL_EX(CoinFunc, State13, 0, ALL_REGISTERS) { Coin(gb).resting(); }
PORT_LOCAL_EX(CoinFunc, State14, 0, ALL_REGISTERS) { Coin(gb).bounce(true); }
PORT_LOCAL_EX(CoinFunc, State15, 0, ALL_REGISTERS) { Coin(gb).bounce(false); }
PORT_LOCAL_EX(CoinFunc, State16, 0, ALL_REGISTERS) { Coin(gb).rest(0x17); }
PORT_LOCAL_EX(CoinFunc, State17, 0, ALL_REGISTERS) { Coin(gb).flicker(); }
PORT_LOCAL_EX(CoinFunc, State18, 0, ALL_REGISTERS) { wl3::Memory mem(gb); wl3::state::Object(gb).flags() = 0; }
