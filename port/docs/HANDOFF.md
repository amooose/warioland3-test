# Handoff

Where the PC port stands and how to carry on. [PORTING.md](PORTING.md) is
how the game's code is written and checked, [ROADMAP.md](ROADMAP.md) what
could come next, [ASM_BUGS.md](ASM_BUGS.md) the original's bugs that are
kept, [COOP.md](COOP.md) how two play together, and
[HISTORY.md](HISTORY.md) the long log of how it got here.

## The project

Wario Land 3 for PC, as modern C++, made from the disassembly in this
repository. Every routine was first ported exactly, then rewritten as
classes, checked against the original at each step.

- **`port/src/native`** is the game: a class for each part (below). It has
  no CPU, registers, hooks or bank switches.
- **`port/src/coop`** lets two copies of the game be played together over
  the network: [COOP.md](COOP.md).
- **`port/src/assets`** is its data: pictures, maps, text and tables in
  files, extracted once from the player's own ROM.
- **`port/src/*.c`** is the machine it runs on: video memory and timing
  (ppu.c), sound channels (apu.c), memory (mem.c), save states, and the
  SDL2 frontend (main.c). src/game.h is where main.c enters the game.
- **`port/src/interp.c`, `cpu.c`, `trace.c`** run the original's code and
  compare the game with it. Only the development build has them.

The faithful version from before the modernisation, where every routine
keeps the original's registers and flags, is tag `faithful-native`. The last
version of the rewrite whose routines can be checked and fuzzed one by one
(tests/hooks, the difftest) is tag `per-routine-checks-final`.

## Two builds

| | Game build | Development build |
| --- | --- | --- |
| Made with | `build.bat`, `-DWL3_INTERPRETER=OFF` | `build.bat dev`, the default |
| In | `port/build-game` | `port/build` |
| Data from | the assets (extracted the first time) | the ROM, or `--assets DIR` |
| Has | the game | the game, the interpreter, the tests, recording |

## The game's code (src/native)

- **home/**: what the rest is built on. start.cpp (`Game`: power-on, the
  main loop, waiting for V-Blank, resets), vblank.hpp (the functions the
  V-Blank runs), memory.hpp (copies, `decompress`), sprites, fades,
  palettes, system.
- **level/**: a class per part on `LevelPart`: `LevelState`, `RoomStart`,
  `LevelFrame` (a frame, in the order things happen), `Camera`,
  `TileQueue`, `RoomLoader`, `MapLoader`, `Collisions`, `BlockTypes`,
  `ObjectMap`, `Particles`...
  - wario/: his states, a class per family (`Swimming`, `OnFire`...), each
    state an `enter_*` and an `update_*`. `go(STAND)` changes state.
  - objects/, enemies/, bosses/: a class each on `Object` (object.hpp).
    Enemies that share a life are an `Enemy` with a `Kind`.
  - object_engine/: `SharedStates` (thrown, falling, stunned...),
    `CurrentObject`, and the engine that goes over all of them.
  - interaction/: `Interactions`, what happens when Wario touches one.
- **overworld/**, **cutscenes/**, **title/**, **pause/**, **clear/**,
  **golf/**, **action_help/**, **screens/**, **audio/**: what they say.
- **video/**: `FrameRenderer` draws each frame whole at V-Blank from the
  tile maps, sprites and palettes.
- **state/**: the game's state, a class for each part (`state::Wario`,
  `state::Room`, `state::Screen`...), its fields by name: `wario_.x()`. A
  class of the game has those it uses as members. structs.hpp has the
  records in it (`ObjectSlot` and the like).
- **data/**: names for the game's data. `data/<path>.hpp` has what
  `<path>.cpp` uses (`frames::HIDE_LEFT`, `pals::`, `tables::`), named.hpp
  what keeps its name from the disassembly (`rom::`).
- **native.hpp**: `Memory`, for the few places that are an address (the
  tile map, the block map), and `RomPtr`, a pointer into the data.

A field's name comes from the disassembly's label (`wFooBar` is
`foo_bar()`), or says what it is where that says little (`w2d013`). A byte used for different things in different places has a name
for each. `object_timer(n)` is the step and frames the map's scenes keep for
scene object n. `unused_*` is written and never read.

The state is laid out as the original's RAM. That is what lets the tests
compare it byte for byte, and what keeps save files and save states the
same between the game and the original.

## The assets (src/assets)

- `tools/catalog.cpp` lists every piece of data in the ROM from the
  disassembly (`generated/asset_catalog.cpp`): the 927 files its sources
  INCBIN, and 4,300 labelled tables. A new macro that makes data has to be
  added to its list (`Sources::is_data`).
- `store.cpp` extracts them (graphics as PNG, texts and tables as text,
  maps as binary) and loads them where the ROM had them; what was packed is
  kept unpacked, for `decompress`. Memory with no asset is $ff, as in the
  ROM: some tables are read past their end.
- A few assets are code: the V-Blank functions and the others the original
  copies to RAM. The game only compares them, to know which is installed.
- A file must keep its size: a picture its dimensions, a table its length.

## Tests

`ctest --test-dir port/build -L quick -j6` before every commit (a few
minutes). For each recording in tests/inputs:

- `trace_*`: replays it on the original and on the game, and compares all
  memory and the screen at the end of every frame.
- `assets_*`: the same with only the assets, without the ROM.

And `object_updates` (the game has every update function the original gives
an object), `assets` (extracted and loaded, the assets are what the ROM has),
`game_build` (builds the game alone and compares its pictures), `coop`
(two games played together, in step, have to agree) and
`generated_*` (the committed copies in generated/ are current).

The routines aren't checked one by one any more, so **what no recording
reaches isn't checked**. For a change there, make a recording first, or try
it by hand.

Of the 15 recordings, three are committed; the others are the user's own,
and a local ctest picks them up.

To find a failure: run the failing command from
`build/Testing/Temporary/LastTest.log`; a trace check prints the first
frame that differs and the bytes, by label.

## Working on it

- **Windows:** build from MSYS2 UCRT64. From Git Bash:
  `MSYSTEM=UCRT64 /c/msys64/usr/bin/bash.exe -lc "cd /c/.../port && cmake --build build -j8"`.
  A running wl3.exe can't be replaced; use a second build directory while
  tests run.
- **Don't edit sources while the quick tier runs**: game_build compiles
  them.
- After changing the disassembly's labels, constants or data:
  `cmake --build build --target update_generated`, and commit the result.
- The user's PC is in use: about 8 jobs at most, at low priority.
- Commit only what you changed; the recordings in tests/inputs that aren't
  committed are the user's.

## Known gaps

- **Co-op** is tested by two copies on one PC: the first level, treasures,
  the map, a few bosses and random play over a delayed connection. It hasn't
  been played by two people from start to end, or over a real slow network.
- **Not in any recording:** Perfect, the GB incompatible notice, the
  Japanese time attack text, the epilogue's last steps, and most
  transformations in full. Their routines were last checked, by the fuzzer,
  at tag `per-routine-checks-final`.
