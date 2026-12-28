# Wario Land 3 for PC

Wario Land 3 as a native PC game, in modern C++, made from this
disassembly. It plays exactly like the original, checked against it frame
by frame, without its slowdown and torn frames.

No ROM or game data is distributed with this project: you need your own ROM
of the game. The first time it runs, the game extracts its graphics, maps,
text, music and tables from the ROM into files, and plays from those.

## How it works

- **The game** (`src/native/`): a class for each part of it, from Wario's
  states to the credits.
- **Its data** (`src/assets/`): files the game extracts from the ROM and
  loads.
- **The machine under it** (`src/ppu.c`, `src/apu.c`, `src/mem.c`,
  `src/main.c`): video memory, sound, memory and save RAM, presented through
  SDL2.
- **The tests** (development builds only): an interpreter runs the
  original's code beside the game's, from the same state, and everything in
  memory has to match.

See [docs/PORTING.md](docs/PORTING.md) for how the code is written and
checked, [docs/HANDOFF.md](docs/HANDOFF.md) for where things are, and
[docs/ROADMAP.md](docs/ROADMAP.md) for what could come next.

## Building

You need CMake (3.16+), a C and C++20 compiler, SDL2 development files, GNU make and
[RGBDS 1.0+](https://github.com/gbdev/rgbds/releases) (to build the ROM from
the disassembly).

### Linux and macOS

```sh
# Debian/Ubuntu: sudo apt install cmake gcc make libsdl2-dev
# macOS:         brew install cmake sdl2 rgbds
cmake -B port/build -S port            # add -DRGBDS=/path/to/rgbds/ if not on PATH
cmake --build port/build
./port/build/wl3
```

### Windows

Building the ROM uses the repository's `Makefile` and Unix tools, so build
from an [MSYS2](https://www.msys2.org/) **UCRT64** shell (not `cmd` or
PowerShell).

1. Install MSYS2, then open "MSYS2 UCRT64" from the Start menu and run:
   ```sh
   pacman -S --needed git make mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake \
       mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-SDL2
   ```
2. Download `rgbds-win64.zip` from the
   [RGBDS 1.0.0 release](https://github.com/gbdev/rgbds/releases/tag/v1.0.0)
   and extract it, for example to `C:\rgbds`.
3. Build, from the repository folder (Windows drives are under `/c/`):
   ```sh
   cd /c/Users/you/path/to/warioland3-test
   cmake -B port/build -S port -G Ninja -DRGBDS=/c/rgbds/
   cmake --build port/build
   ./port/build/wl3.exe
   ```

After that, `build.bat` in the repository root builds the game, without the
interpreter, in `port\build-game` (`build.bat run` also starts it), and
`build.bat dev` builds the development build in `port\build`: the one with the
interpreter, for the tests and for recording. Edit the paths at its top if
MSYS2 or RGBDS live somewhere other than `C:\msys64` and `C:\rgbds`. From the
MSYS2 shell, `port/build.sh` (or `port/build.sh dev`) does the same. Close the
game before building: a running `wl3.exe` can't be replaced.

`push.bat` pushes the current branch's commits to
`https://github.com/amooose/warioland3-test`.

`play.bat` starts the game (double-click it, or pass options:
`play.bat --record my_run.input`). Recording, replaying and the other
development options run the development build, so build that too
(`build.bat dev`). The build also copies `SDL2.dll` next to `wl3.exe`, so it
runs from Explorer too.

The build compiles `warioland3.gbc` from the disassembly first, and then
generates from it the constants for every label and the list of its data
(`build/generated/`), so the game always matches the disassembly.

### With your own ROM, without the disassembly

The disassembly rebuilds the original ROM byte for byte, so your own works
as well. To build just the game, without RGBDS, make or the interpreter:

```sh
cmake -B port/build-game -S port -DWL3_BUILD_ROM=OFF -DWL3_INTERPRETER=OFF
cmake --build port/build-game
```

This uses the generated files committed in `port/generated/`. Put your ROM
next to `wl3` as `warioland3.gbc`, or pass `--rom PATH`, the first time. The
game checks its SHA-1 (`bb7877309834441fd03adb7fa65738e5d5b2d7ba`, the
worldwide Game Boy Color release) and refuses any other. Without
`-DWL3_INTERPRETER=OFF` you get the development build; add
`-DWL3_ROM=/path/to/your.gbc` to run its tests.

After changing labels, constants or data in the disassembly, refresh the committed copies
with `cmake --build port/build --target update_generated` (a quick-tier
test fails until they match).

### The game's data

The files are in `assets`, next to `wl3` (or `--assets DIR`). They can be
edited, and the game uses the change the next time it starts:

- `gfx/`: pictures, as PNGs in four shades of grey. The colours come from
  the palettes in `gfx/pals/` (red, green and blue, 0 to 31).
- `text/`: the texts, 16 characters to a line.
- `data/`, `engine/`, `audio/`...: maps as binary files, and tables as text
  files of numbers under `[their name in the disassembly]`.

Everything has to keep its size. To get the originals back, delete the
folder and start the game with the ROM.

## Playing

| Key | Button |
| --- | --- |
| Arrow keys | D-pad |
| X | A |
| Z | B |
| Enter | Start |
| Backspace / Right Shift | Select |
| Tab (hold) | Fast forward |
| F5 / F7 | Save / load state |
| F11 | Fullscreen |
| Esc | Quit |

Game controllers are supported through SDL. The game saves to
`warioland3.sav` next to the ROM (without one, next to the assets), in the same format as emulator saves. F5
saves a snapshot of the exact moment to `warioland3.state`, and F7 loads it.

## Recording

```sh
./port/build/wl3 --record my_run.input
```

Records everything you press, until you quit, to `my_run.input`, plus
`my_run.input.state` (the exact starting point, including save data).
Replay it with `--input my_run.input`; replays are exact, on any platform.
Recordings are how the port gets tested: see [tests/README.md](tests/README.md).

Recording needs the development build: it plays the original's code, whose
timing a recording keeps (the game has less slowdown and shorter loads, so
the button presses would land elsewhere).

## Command line

Run `wl3 --help` for the full list. The main ones:

```
  --record PATH         record your input to an input script (plus PATH.state)
  --input PATH          play an input script
  --load-state PATH     start from a save state
  --save-state N:PATH   save a state at frame N
  --headless            no window or audio
  --frames N            stop after running N frames
  --screenshot N:PATH   write a PNG of frame N
  --wav PATH            record the audio output
  --assets DIR          the folder of the game's data
  --difftest            check the game's routines against the original's
  --no-hooks            play the original's code
  --trace               print CPU state every frame
  --break LABEL         print recent instructions whenever LABEL is reached
  --watch LABEL         print the byte at LABEL every frame
  --coverage PATH       write how often each routine runs (with --input)
  --fuzz                fuzz every routine (seeded from --input)
  --fuzz-routine LABEL  fuzz only this routine
  --fuzz-verbose        list the asm instructions fuzzing never executed
```

Headless runs don't read or write the battery save unless `--sav` is given.

## Testing

In the development build:

```sh
ctest --test-dir port/build -L quick -j6
```

For every recording in `tests/inputs/`, this checks the game's routines one
by one against the original's (the difftest), and then the whole game, frame
by frame, playing from the ROM and from the assets. `-L fuzz` (about an hour)
also runs every routine on hundreds of variations of the states in the
recordings.
