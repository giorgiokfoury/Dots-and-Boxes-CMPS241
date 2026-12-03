#!/bin/sh
set -eu
output=$(./bin/dots-and-boxes < tests/sample_moves.txt)
printf '%s\n' "$output" | grep -q 'this line has already been drawn'
printf '%s\n' "$output" | grep -q 'Player B completed 1 box and gets another turn!'
printf '%s\n' "$output" | grep -q 'Player A: 0   Player B: 1'
printf '%s\n' "$output" | grep -q 'Game stopped by player.'
full_output=$(./bin/dots-and-boxes < tests/full_game.txt)
printf '%s\n' "$full_output" | grep -q 'Claimed: 20/20'
printf '%s\n' "$full_output" | grep -q "GAME OVER: It's a tie!"
winner_output=$(./bin/dots-and-boxes < tests/full_game_winner.txt)
printf '%s\n' "$winner_output" | grep -q 'Claimed: 20/20'
printf '%s\n' "$winner_output" | grep -q 'GAME OVER: Player' 
printf 'PASS: end-to-end CLI rejection, scoring, quit and full-game winner\n'
