# Sprint 3 — TCP networking protocol

The server uses `./bin/dots-server [port]` (default port 5555), and the client uses `./bin/dots-client HOST [port]`. Both communicate over a TCP connection with newline-delimited text messages. Connections are unauthenticated and unencrypted; limit gameplay to a trusted network.

Each of the first two connections is assigned Player A or Player B. The third connection is rejected as a full room. Both clients can view the same board, including score, ownership, and next turn.

The client converts coordinate entry to `PLAY row1 col1 row2 col2\n`, and `state` to `STATE\n`. Sending `QUIT\n` disconnects. The server answers `ERROR` for out-of-turn or invalid moves, `WAIT` if the other player is missing, and `MOVE` followed by a snapshot for a successful move.

A snapshot includes a printed 4×5 board, scores for A/B, number of claimed boxes, number of moves, current turn (or game-over winner), and an `ENDSTATE` sentinel. The server is authoritative: client input never directly edits local game state. Each player has a POSIX thread; `pthread_mutex_t` protects shared turn and score state and connected sockets.

The test in `tests/test_network.py` runs two real local TCP connections and checks joining, turn rejection, board updates, scoring, extra turns, room capacity, disconnects and reconnection. Physical-machine networking remains a separate demonstration requirement.
