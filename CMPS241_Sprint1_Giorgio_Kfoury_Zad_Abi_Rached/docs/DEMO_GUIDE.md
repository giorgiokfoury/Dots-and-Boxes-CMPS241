# Sprint 2 + Sprint 3 demo guide

Team: Giorgio Kfoury and Zad Abi Rached. Before the oral presentation, each member should be able to explain the existing Sprint 1 game, the bot's move ordering and alpha-beta pruning, and the threading and synchronization choices of the network server.

## Demo preparation

Build from the project folder:

```sh
make clean all
make test
make test-cli
make test-network
```

Sprint 1: `./bin/dots-and-boxes` and enter sequential coordinates between adjacent dots.

Sprint 2: `./bin/dots-and-boxes --bot`. Show one legal human move followed by the bot's automatic response. Run `./bin/dots-and-boxes --bot --bot-depth 4` to show that the move search depth can change. Emphasize that the bot is heuristic depth-limited minimax (not perfect-play exhaustive).

Sprint 3: use three terminals. First launch `./bin/dots-server 5555`, then launch `./bin/dots-client 127.0.0.1 5555` twice. Show player A drawing, player B receiving the updated board, and an out-of-turn move being rejected. For two actual machines on the same LAN, replace the loopback IP with the server's local IP and ensure port 5555 is reachable.

## Alpine Linux

Only install the autostart script on a disposable installed Alpine Linux VM. Follow `docs/ALPINE_VM_SETUP.md` and perform a fresh cold boot to verify the game appears on the console without a login prompt. This step has not been confirmed on the actual VM.

## Presentation split

Giorgio can present gameplay state and the bot's minimax/alpha-beta search. Zad can present TCP sockets, worker threads, mutex protection, and networking tests. Each should be able to answer questions on both sections. Use the final PDF and PowerPoint in the Moodle ZIP for the complete presentation.
