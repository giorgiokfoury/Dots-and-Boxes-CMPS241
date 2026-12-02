CC = cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Werror -O0 -g
CPPFLAGS += -Iinclude

GAME := bin/dots-and-boxes
TEST := bin/test-game
BOT_TEST := bin/test-bot
SERVER := bin/dots-server
CLIENT := bin/dots-client
COMMON := obj/game.o

.PHONY: all clean test test-cli test-bot test-network debug-check valgrind-check help
all: $(GAME) $(SERVER) $(CLIENT)

$(GAME): obj/main.o $(COMMON) obj/bot.o | bin
	$(CC) $(CFLAGS) $^ -o $@

$(TEST): tests/test_game.c $(COMMON) | bin
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -o $@

$(BOT_TEST): tests/test_bot.c $(COMMON) obj/bot.o | bin
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -o $@

$(SERVER): obj/net_server.o $(COMMON) | bin
	$(CC) $(CFLAGS) $^ -pthread -o $@

$(CLIENT): obj/net_client.o | bin
	$(CC) $(CFLAGS) $^ -o $@

obj/%.o: src/%.c include/game.h | obj
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

obj/bot.o: src/bot.c include/bot.h include/game.h | obj
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

bin obj:
	mkdir -p $@

test: $(TEST) $(BOT_TEST)
	./$(TEST)
	./$(BOT_TEST)

test-cli: $(GAME)
	sh tests/test_cli.sh
	sh tests/test_bot_cli.sh

test-network: $(SERVER) $(CLIENT)
	python3 tests/test_network.py

valgrind-check: $(GAME)
	sh scripts/run_valgrind.sh

debug-check: $(GAME)
	sh scripts/run_gdb.sh

clean:
	rm -f obj/*.o bin/dots-and-boxes bin/test-game bin/test-bot bin/dots-server bin/dots-client

help:
	@printf 'make | make test | make test-cli | make test-network | make debug-check | make valgrind-check | make clean\n'
