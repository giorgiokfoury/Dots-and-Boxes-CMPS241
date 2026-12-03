# Dots and Boxes — Sprints 1 and 2

**AUB Fall 2026/27** · **Team: Giorgio Kfoury and Zad Abi Rached**  
C11 console game, 4 rows by 5 columns of boxes. This project preserves Sprint 1's two-player game and adds Sprint 2's hard-level bot.

## Build / requirements

Linux (or Alpine Linux) with a C11 compiler and make.

```sh
make clean all
make test
make test-cli
```

**Game modes**

```sh
./bin/dots-and-boxes                # Sprint 1, two humans
./bin/dots-and-boxes --bot          # Sprint 2, human A versus bot B
./bin/dots-and-boxes --bot --bot-depth 4
```

Enter `row1 col1 row2 col2` to connect adjacent dots, for example `0 0 0 1`. Complete a square to score and earn an extra turn; enter `q` to quit.

**Sprint 2 bot:** depth-limited minimax with alpha-beta pruning, move ordering (captures, safer edges), and heuristic evaluation of scoreboard and box threats. The search depth is capped based on moves remaining; it is not an exhaustive perfect-play solver. `include/bot.h` and `src/bot.c` contain the algorithm.

## Testing and debugging

`make test` tests the game and bot. `make test-cli` tests both console modes. `make debug-check` and `make valgrind-check` require GDB and Valgrind.

## Alpine Linux VM

Install `git build-base gdb valgrind`, build from the project directory and test there. See `docs/ALPINE_VM_SETUP.md` for automatic startup and recovery. Verify the latest build on the actual VM before submission.

## Project structure

`src/` — main game and bot; `include/` — headers; `tests/` — game, bot and CLI tests; `scripts/` — debugging and Alpine VM setup; `docs/` — documentation; `evidence/` — original screenshots and locally generated logs.
