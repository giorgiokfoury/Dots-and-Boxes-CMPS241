# Dots and Boxes - Sprint 1 (two-player console game)

**AUB | Fall 2026/27 | Team:** Giorgio Kfoury and Zad Abi Rached

> **Course label:** This repository is named **CMPS241** to match the project filename and your course. Please note that the screenshot of the PDF itself has a heading reading “CMPS 270 - Software Construction”; check which course number your instructor intends.

## What has been implemented

- Two human players (A and B), in a **terminal-only** interface.
- Exactly **4 rows x 5 columns of boxes** (5 x 6 labeled dots).
- Accepts a move as `row1 col1 row2 col2`, e.g., `0 0 0 1`.
- Only connects adjacent horizontal or vertical dots.
- Rejects coordinates outside the grid, diagonal moves, already-drawn lines, and malformed input **without consuming the turn**.
- Renders the updated board after each successful move and shows the score.
- Marks each completed box A or B and awards it to the person completing the fourth side.
- Awards an extra turn after a box, as in standard Dots and Boxes rules.
- Detects the game ending after all 20 boxes are claimed and announces winner or tie.
- Builds with a multi-file C codebase and a Makefile; unit tests and CLI test included.
- Provides a **script to configure a standard Alpine Linux VM** to start the game automatically on tty1 without presenting a username/password prompt.

## Build and play (Linux or macOS)

Requirements: a C11 compiler and `make`.

```sh
make clean all
./bin/dots-and-boxes
```

Sample move: `0 0 0 1` (connect top-left dot to the dot to its right).
Type `q` to quit early. Type `./bin/dots-and-boxes --help` for controls.

## Tests

```sh
make test        # six unit-test scenarios, including a full 49-edge game
make test-cli    # duplicate edge, correct ownership, score, and clean quit
```

The game state consists of three fixed-size arrays:

- `horizontal[5][5]`: 25 possible horizontal lines.
- `vertical[4][6]`: 24 possible vertical lines.
- `owner[4][5]`: 20 box owners, initially empty.

Only the one or two boxes adjacent to a played line are checked for completion. Therefore each move takes **O(1)** time for this fixed-size game (also O(1) relative to a generalized board). Printing the board takes O(rows x columns); storage is O(rows x columns).

## Debugging with GDB and Valgrind

Install the tools on the **Alpine VM**:

```sh
apk add --no-cache build-base gdb valgrind
make clean all test test-cli
make debug-check
make valgrind-check
```

The last two commands save evidence to `evidence/gdb_session.txt`, `evidence/valgrind.log`, and `evidence/valgrind_game_output.txt`. This repository also includes `docs/DEBUGGING_GUIDE.md`.

**Important:** The helper scripts are provided, but their results must be run and photographed on your real Alpine VM. Do not claim a clean Valgrind run unless you actually obtain one.

## Alpine VM first-boot gameplay (required by the assignment)

1. Install **Alpine Linux to the VM virtual disk** (not only a transient live session). Use a **console-only** Alpine installation; do not install a GUI.
2. While logged in as root inside the Alpine VM, copy/clone this repository into the VM and build it.
3. From this directory, run:

   ```sh
   sh scripts/configure_alpine_autostart.sh
   reboot
   ```

4. On reboot, the **tty1** login prompt should be bypassed and Dots and Boxes should appear directly. The launcher uses a dedicated non-admin account `dotsgame`; **tty2 remains available** for normal administrative login. For troubleshooting see `docs/ALPINE_VM_SETUP.md`.
5. Shut down and then cold-boot the VM a second time to prove it still starts automatically. Capture a genuine screenshot/video of the automatic launch.

**Caution:** The script changes `/etc/inittab` on that *specific VM*. Use only inside a disposable project VM. It saves an original backup, and `scripts/restore_alpine_login.sh` undoes the change. This configuration has not been tested in your VM by the assistant.

## Deliverables and submission

- Source: `include/game.h`, `src/game.c`, `src/main.c`, `Makefile`.
- Testing: `tests/`, `scripts/run_gdb.sh`, `scripts/run_valgrind.sh`.
- Report: `docs/Sprint1_Report.pdf` (includes actual local code-test results; VM-specific validation must be completed).
- Alpine auto-start: `scripts/configure_alpine_autostart.sh`, restore script.
- Suggested group presentation: `docs/PRESENTATION_NOTES.md`.
- Group work / presentation checklist: `docs/SUBMISSION_CHECKLIST.md`.

**Not done just by downloading this ZIP:** Building/running inside your Alpine VM, verifying it automatically launches after VM boot, recording actual GDB and Valgrind evidence in the VM, creating genuine GitHub commits as the two students, pushing the files, and presenting your actual work. These require access to your devices and GitHub account.

## Ownership and version history

Project members: Giorgio Kfoury and Zad Abi Rached. The archive is a starting repository, **not a claim that both students made GitHub commits**. Both members should review, test, and understand the implementation, then commit their actual work to the team repository with meaningful commit messages.

## Rules clarification

The standard game awards an extra turn after completing a box, which this implementation uses. The two shared screenshots do not explicitly mention that rule, so confirm it against the instructor's linked game instructions. This code can be adjusted if the professor expects strictly alternating turns instead.
