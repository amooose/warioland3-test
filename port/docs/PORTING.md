# The game's code and its tests

How code in `src/native` is written, and how it's checked against the
original. (How routines were first ported, with exact registers and flags,
is in the faithful version: tag `faithful-native`.)

## Writing the game's code

- **Say what the game does**, not what the original's instructions do. No
  registers, flags, jumps or bank numbers: classes, parameters and return
  values. A class is a part of the game (`Camera`, `PauseMenu`) or a thing
  in it (`Spearhead`).
- **State by name**, from the class of the part it belongs to (src/native/
  state): `wario_.x()`, `object_.current().state()`. They return references:
  `auto x = wario_.x()` is a copy.
- **Data by name** (src/native/data): `rom::PALS_WHITE`,
  `frames::HIDE_LEFT`. Each knows its bank; `.at(gb)` is a pointer to it.
- **Memory must match at the end of a frame**: every byte the original
  changes, scratch bytes included. Nothing else about how it got there has
  to.
- **The original's bugs stay**, with a `// bug:` comment and a line in
  ASM_BUGS.md.
- **8-bit arithmetic wraps.** Use `uint8_t` where the original's does.
  `facing_right()` is anything but 0, and a rotate isn't a shift.
- **Time doesn't pass** while the game's code runs. A loop that waits for
  the hardware has to call `idle()`.
- **A reset** (`home::reset`, after a game over or saving) doesn't return.

## Checking a change

The quick tier, `ctest --test-dir build -L quick -j6`, plays every recording
in tests/inputs on the original and on the game, and compares all of memory
and the screen at the end of every frame. One recording at a time:

```sh
./build/wl3 --headless --input tests/inputs/X.input --trace-write X.trace
./build/wl3 --headless --input tests/inputs/X.input --trace-check X.trace
```

That only checks what a recording reaches. For anything else, record it
first (tests/README.md). `the game shouldn't get here` on stderr is a bug,
even when the check passes.

Up to tag `per-routine-checks-final`, each routine could also be run beside the
original's on the same state, and fuzzed (`--difftest`, `--fuzz`).

## ROM banks

The game's code doesn't switch banks. What it reads from the ROM names its
bank: `rom::X.at(gb)`, or `RomPtr(gb, bank, addr)`. The original's
bookkeeping (`wROMBank`, `hCallFuncBank`, `hCallFuncPointer`,
`wAudioBankBackup`) isn't compared.

## Debugging

In the development build:

- `--trace-check` names the first frame that differs, and the bytes.
- `--original` plays the original's code: is it a bug of the port at all?
- `--watch Label` prints a byte every frame, `--break Label` the
  original's last instructions whenever it gets there.
- `--screen-diffs DIR` with `--trace-check` writes pictures of the frames
  the original tore.
