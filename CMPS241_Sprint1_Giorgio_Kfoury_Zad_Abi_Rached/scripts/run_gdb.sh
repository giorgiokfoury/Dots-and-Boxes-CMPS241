#!/bin/sh
set -eu
if ! command -v gdb >/dev/null 2>&1; then
    echo 'GDB is not installed. On Alpine: apk add gdb' >&2
    exit 1
fi
mkdir -p evidence
gdb --batch -q ./bin/dots-and-boxes \
    -ex 'set pagination off' \
    -ex 'break game_play_move' \
    -ex 'run < tests/sample_moves.txt' \
    -ex 'info args' \
    -ex 'backtrace' \
    -ex 'disable breakpoints' \
    -ex 'continue' \
    > evidence/gdb_session.txt 2>&1
cat evidence/gdb_session.txt
printf '\nGDB transcript: evidence/gdb_session.txt\n'
