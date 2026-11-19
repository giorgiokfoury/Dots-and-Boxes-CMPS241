# GDB and Valgrind workflow and genuine evidence

All grading evidence must come from your own Alpine VM run, not a mock terminal image.

```sh
apk add --no-cache build-base gdb valgrind
make clean all test test-cli
make debug-check
make valgrind-check
```

**GDB:** `make debug-check` starts the program using the included input, sets a breakpoint at `game_play_move`, and saves `info args` plus `backtrace` to `evidence/gdb_session.txt`. You can also explore interactively:

```sh
gdb ./bin/dots-and-boxes
(gdb) break game_play_move
(gdb) run
(gdb) print *game
(gdb) next
(gdb) continue
(gdb) quit
```

**Valgrind:** `make valgrind-check` runs Memcheck with leak checks and sets a nonzero exit on errors. Inspect `evidence/valgrind.log` for `ERROR SUMMARY: 0 errors` and for the heap summary. If Valgrind is missing for your Alpine architecture/repository, do not claim that it passed; document the problem and ask the instructor whether an alternative platform is permitted.

**What to capture:** screenshots of the GDB breakpoint with `row1`, `col1`, `row2`, `col2` and of Valgrind's actual memory/error summary. Save both text logs. Do not submit unrelated old screenshots or edit the tool output.
