# The game's code and its tests

How code in `src/native` is written, and how it's checked against the
original. (How routines were first ported, with exact registers and flags,
is in the faithful version: tag `faithful-native`.)

## Writing the game's code

- **Say what the game does**, not what the original's instructions do. No
  registers, flags, jumps or bank numbers: classes, parameters and return
  values. A class is a part of the game (`Camera`, `PauseMenu`) or a thing
  in it (`Spearhead`).
- **State by name**: `mem_.wario_x()`, `mem_.current_object().state()`. The
  names come from the disassembly (generated/ram_fields.h). They return
  references: `auto x = mem_.foo()` is a copy.
- **Data by label**: `ROM(gb_, PalsWhite)` is a pointer to it. It finds the
  label's bank itself; adding to it stays in the bank.
- **Memory must match at the end of a routine**: every byte the original
  changes, scratch bytes included. Nothing else about how it got there has
  to.
- **The original's bugs stay**, with a `// bug:` comment and a line in
  ASM_BUGS.md.
- **8-bit arithmetic wraps.** Use `uint8_t` where the original's does. The
  fuzzer gives a routine values play never has, so `facing_right()` is
  anything but 0, a rotate isn't a shift, and an index may be past a table.
- **Time doesn't pass** while the game's code runs. A loop that waits for
  the hardware has to call `idle()`.
- **A reset** (`home::reset`, after a game over or saving) doesn't return.

## Hooks (tests/hooks)

A hook runs a piece of the game under the original routine's label, so the
difftest and the fuzzer can run both on the same state:

```cpp
#include "native/clear/clear.cpp"
#include "hook.hpp"

PORT_EX(ClearScreenStateTable, 0, ALL_REGISTERS) { wl3::clear::run_clear_screen(gb); }
```

- The file has the same path as the game's file it includes, and can reach
  what's in that file's unnamed namespace.
- `PORT(Label)` compares every register and flag too. The last argument of
  `PORT_EX` says which the routine doesn't promise; `ALL_REGISTERS` is
  right unless something reads one afterwards. (The middle one is for
  routines that end in a jump: `HOOK_MANUAL_RET`.)
- Parameters the original took in registers are read from `gb->cpu` here.
- `PORT_LOCAL(Label, local)` hooks a local label. `PORT_COVERED(Label)`
  says a routine is part of another, for the progress report.
- Don't make hooks with a macro of your own: tools/gen.c finds them by
  their text.

An object's update functions aren't hooks: `OBJECT_UPDATE(Label)` in the
game's own table gives each one's label.

## Checking a change

1. Build, and fuzz the hooks it touches, on a recording that reaches them:
   ```sh
   ./build/wl3 --headless --fuzz --input tests/inputs/boot_through_n1.input --fuzz-routine "CoinFunc,CoinFunc.Update"
   ```
   The columns are seeds, samples, passed, failed, inconclusive, and how
   much of the original's code ran. Compare *passed* with what it was
   before: a mistake can make every check inconclusive, which isn't a
   failure.
2. The quick tier: `ctest --test-dir build -L quick -j6`.
3. After changing something many routines use, the fuzz tier: `-L fuzz`.

What makes a check inconclusive: the original running off into data,
waiting for V-Blank, taking an interrupt or switching a bank under itself;
or a garbage pointer into something only the original keeps (its stack, and
the byte that says which ROM bank is mapped).

## ROM banks

The game's code doesn't switch ROM banks. What it reads from the ROM names
its bank: `ROM(gb, Label)`, or `RomPtr(gb, bank, addr)`. The checks run it
with a wrong bank mapped, so code that relies on the bank mapped fails; the
original's bookkeeping (`wROMBank`, `hCallFuncBank`, `hCallFuncPointer`,
`wAudioBankBackup`) isn't compared.

A home routine that reads its caller's bank is given it with
`HOOK_IN_BANK(bank)`, in `PORT_EX`'s middle argument.

## Debugging

In the development build:

- `--trace-check` names the first frame that differs, and the bytes.
- `--no-hooks` plays the original's code: is it a bug of the port at all?
- `--watch Label` prints a byte every frame, `--break Label` the
  original's last instructions whenever it gets there.
- `--screen-diffs DIR` with `--trace-check` writes pictures of the frames
  the original tore.
