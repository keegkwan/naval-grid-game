# Naval Grid Game

A single-player terminal naval-grid game in C featuring a randomized computer opponent.

## Features

- Uses two 10×10 character arrays to represent boards.
- Supports manual or randomized placement of a five-ship fleet, checking boundaries and overlaps.
- Records hits/misses, hides the opponent’s ships, and logs game and accuracy statistics to `battleship.log`.

## Build and run

Requires a C17 compiler. From the repository root on Linux, macOS, or a compatible shell with Make:

```sh
make
./program
```

On Windows, use a Visual Studio Developer Command Prompt:

```bat
cl /nologo /std:c17 /Fe:program.exe src\BattleShip.c src\main.c
program.exe
```

Choose manual or random placement. Enter attacks as zero-based row and column coordinates (0–9), separated by a space. The first player to hit all 17 occupied cells wins. The computer chooses random untargeted cells.

## Project structure

- `src/` — C implementation and header files.
- `tests/test.c` — focused assertions for core functions.
- `Makefile` — build and test commands.

## Verification

Run `make test` to compile and execute the included function-level checks. The program and tests were compiled and run with GCC during portfolio preparation; a complete interactive game playthrough and Windows-specific execution have not been independently verified.

## Notes

Original implementation by Keegan Hosch; documentation, build configuration, tests, and targeted fixes were added during portfolio preparation. Added the missing statistics declaration, placement/shot bounds checks, duplicate-shot protection, and basic menu validation. The opponent is random rather than strategic; nonnumeric manual placement is not fully handled.
