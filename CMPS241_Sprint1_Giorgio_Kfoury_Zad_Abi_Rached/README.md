# Dots and Boxes — Sprints 1, 2 and 3

**AUB Fall 2026/27** · **Team: Giorgio Kfoury and Zad Abi Rached**  
C11 console game, 4 rows by 5 columns of boxes. This project preserves Sprint 1's two-player game, adds Sprint 2's hard-level bot, and implements the optional Sprint 3 TCP multiplayer and POSIX threads.

## Build / requirements

Linux (or Alpine Linux) with a C11 compiler and make. Python 3 is used by the TCP integration test.

```sh
make clean all
make test
make test-cli
make test-network
```

**Game modes**

```sh
./bin/dots-and-boxes                # Sprint 1, two humans
./bin/dots-and-boxes --bot          # Sprint 2, human A versus bot B
./bin/dots-and-boxes --bot --bot-depth 4
```

Enter `row1 col1 row2 col2` to connect adjacent dots, for example `0 0 0 1`. Complete a square to score and earn an extra turn; enter `q` to quit.

**Sprint 2 bot:** depth-limited minimax with alpha-beta pruning, move ordering (captures, safer edges), and heuristic evaluation of scoreboard and box threats. The search depth is capped based on moves remaining; it is not an exhaustive perfect-play solver. `include/bot.h` and `src/bot.c` contain the algorithm.

**Sprint 3 networking:** run a TCP server and connect two clients in separate terminals or, on a trusted local network, separate Linux machines:

```sh
./bin/dots-server 5555
./bin/dots-client 127.0.0.1 5555
./bin/dots-client 127.0.0.1 5555
```

For another computer, replace `127.0.0.1` with the host's reachable IP. The server authoritatively checks turns and valid moves and broadcasts scores and boards. Two worker threads share the game state under a `pthread_mutex_t` lock. This protocol is **unencrypted**; use on a trusted LAN only. See `docs/NETWORK_PROTOCOL.md` and `docs/DEMO_GUIDE.md`.

## Testing and debugging

`make test` tests the game and bot. `make test-cli` tests interactive console modes. `make test-network` runs a local real-TCP integration test for turns, scorekeeping, duplicate-move rejection, extra turns, a full room and reconnects. `make debug-check` and `make valgrind-check` require GDB and Valgrind installed. The generated project archive contains local test transcripts and final presentation/report files.

## Required Alpine Linux VM proof

The submitted code includes `scripts/configure_alpine_autostart.sh`, for an installed Alpine VM, plus a recovery script. **The Alpine cold-boot/automatic launch has not been verified on the team's actual UTM VM.** The separate-machine LAN demo is likewise outstanding; local socket tests do not replace it.

The server and bot source have been locally built and tested on Linux. To test on Alpine, install `git build-base python3 gdb valgrind`, build from the project root and test there. See `docs/ALPINE_VM_SETUP.md`. Do not apply the autostart script to Codespaces or a personal machine.

## Project structure

`src/` — main game, bot, server and client; `include/` — public headers; `tests/` — gameplay, bot, CLI and networking tests; `scripts/` — debug/Valgrind/Alpine VM scripts; `docs/` — handoff, protocol and report information; `evidence/` — preserved original student screenshots.

The report and PowerPoint files are also packaged in `Kfoury_AbiRached.DotsAndBoxes.zip` for Moodle submission. Do not claim the VM or two-physical-machine demo was completed until it has been witnessed and recorded.
