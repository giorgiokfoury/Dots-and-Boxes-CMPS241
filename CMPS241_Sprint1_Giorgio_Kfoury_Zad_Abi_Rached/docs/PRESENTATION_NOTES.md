# Sprints 1 and 2 oral presentation - suggested live demo and talking points

## 1. Introduction (both students)

The project implements the game Dots and Boxes in C as a two-player console application on Alpine Linux, with a 4x5 grid of boxes.

## 2. Architecture and design

- `include/game.h`: constants, Game state, API and result types.
- `src/game.c`: adjacency/duplicate validation, edge placement, square completion, scoring, game-end logic, board printing.
- `src/main.c`: terminal commands, input parsing, game loop, feedback.
- `Makefile`: debug-symbol C11 build, tests, debugger entry points.
- Edge arrays store line existence, while the box-owner array stores the scoring player.
- A successful new edge checks at most two adjacent boxes, so the move-checking logic is constant-time.

## 3. Live demo

1. Show the Alpine VM booting directly into the game without a login prompt.
2. Place four lines enclosing a square. Explain why the owner letter is written and why the current player gets another turn.
3. Try an illegal diagonal, out-of-range coordinates, and an already-drawn line to show they are rejected without losing the turn.
4. Show `make test`, `make test-cli`, GDB and Valgrind in the VM.
5. Open the team's actual GitHub history to show both students' genuine contributions.

## 4. Complexity and quality

A move uses O(1) adjacency and score checks; displaying an R x C board is O(RC). Memory usage is O(RC). Build with warning flags, test every edge of the 4x5 grid, and run memory checks.

## 5. Group preparation

The exact division of work must be agreed upon and reflected in real commits. Both students should be able to answer how the edge arrays work, why one edge may finish two boxes, and how the Alpine boot launcher works.

## 6. Hard bot

Explain depth-limited minimax, alpha-beta pruning, extra-turn handling, move ordering and heuristic evaluation. Demonstrate `./bin/dots-and-boxes --bot` and discuss search complexity.
