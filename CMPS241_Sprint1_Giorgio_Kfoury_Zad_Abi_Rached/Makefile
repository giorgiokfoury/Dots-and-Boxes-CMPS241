CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Werror -O0 -g
CPPFLAGS += -Iinclude
LDFLAGS ?=
LDLIBS ?=

GAME := bin/dots-and-boxes
TEST := bin/test-game
COMMON := obj/game.o

.PHONY: all clean test test-cli debug-check valgrind-check help

all: $(GAME)

$(GAME): obj/main.o $(COMMON) | bin
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(TEST): tests/test_game.c $(COMMON) | bin
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $^ $(LDLIBS) -o $@

obj/%.o: src/%.c include/game.h | obj
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

bin obj:
	mkdir -p $@

test: $(TEST)
	./$(TEST)

test-cli: $(GAME)
	sh tests/test_cli.sh

valgrind-check: $(GAME)
	sh scripts/run_valgrind.sh

debug-check: $(GAME)
	sh scripts/run_gdb.sh

clean:
	rm -f obj/*.o bin/dots-and-boxes bin/test-game

help:
	@printf 'make | make test | make test-cli | make valgrind-check | make debug-check | make clean\n'
