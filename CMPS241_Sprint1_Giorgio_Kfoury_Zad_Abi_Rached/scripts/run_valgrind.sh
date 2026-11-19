#!/bin/sh
set -eu
if ! command -v valgrind >/dev/null 2>&1; then
    echo 'Valgrind is not installed. On Alpine: apk add valgrind' >&2
    exit 1
fi
mkdir -p evidence
valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all \
    --track-origins=yes --error-exitcode=1 --log-file=evidence/valgrind.log \
    ./bin/dots-and-boxes < tests/sample_moves.txt > evidence/valgrind_game_output.txt
cat evidence/valgrind.log
printf '\nValgrind log: evidence/valgrind.log\n'
