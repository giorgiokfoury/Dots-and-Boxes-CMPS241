#!/bin/sh
set -eu
output=$(printf '0 0 0 1\nq\n' | ./bin/dots-and-boxes --bot)
printf '%s\n' "$output" | grep -q 'Human A vs Hard Bot B'
printf '%s\n' "$output" | grep -q 'Bot B draws:'
printf '%s\n' "$output" | grep -q 'Game stopped by player.'
printf 'PASS: bot mode interactive CLI\n'
