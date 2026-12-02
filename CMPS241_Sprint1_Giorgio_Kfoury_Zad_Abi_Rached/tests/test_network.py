#!/usr/bin/env python3
"""Integration test: real TCP sockets, two clients, validation and turn locking."""
import socket
import subprocess
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

def receive_until(sock, token, timeout=3):
    sock.settimeout(timeout)
    data = bytearray()
    while token.encode() not in data:
        part = sock.recv(8192)
        if not part:
            raise AssertionError('Unexpected disconnect: ' + repr(data[-200:]))
        data.extend(part)
    return data.decode(errors='replace')

def connect(port):
    return socket.create_connection(('127.0.0.1', port), timeout=3)

def main():
    reservation = socket.socket()
    reservation.bind(('127.0.0.1', 0))
    port = reservation.getsockname()[1]
    reservation.close()
    process = subprocess.Popen([str(ROOT/'bin/dots-server'), str(port)],
                               stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    try:
        time.sleep(0.15)
        with connect(port) as a:
            assert 'WELCOME: You are Player A' in receive_until(a,'WAIT:')
            with connect(port) as b:
                assert 'WELCOME: You are Player B' in receive_until(b,'ENDSTATE')
                assert 'TURN: Player A' in receive_until(a,'ENDSTATE')
                b.sendall(b'PLAY 0 0 0 1\n')
                assert 'ERROR: Not your turn' in receive_until(b,'ERROR:')
                a.sendall(b'PLAY 0 0 0 1\n')
                a_data = receive_until(a,'ENDSTATE')
                b_data = receive_until(b,'ENDSTATE')
                assert 'MOVE: Player A' in a_data
                assert 'TURN: Player B' in b_data
                assert 'Moves=1' in b_data
                a.sendall(b'PLAY 0 1 0 2\n')
                assert 'ERROR: Not your turn' in receive_until(a,'ERROR:')
                b.sendall(b'PLAY 0 0 1 0\n')
                assert 'TURN: Player A' in receive_until(b,'ENDSTATE')
                assert 'Moves=2' in receive_until(a,'ENDSTATE')
                a.sendall(b'PLAY 0 0 0 1\n')
                assert 'ERROR: Invalid move' in receive_until(a,'ERROR:')
                a.sendall(b'PLAY 1 0 1 1\n')
                assert 'TURN: Player B' in receive_until(a,'ENDSTATE')
                receive_until(b,'ENDSTATE')
                b.sendall(b'PLAY 0 1 1 1\n')
                b_data = receive_until(b,'ENDSTATE')
                assert 'claimed 1 box(es)' in b_data
                assert 'Score A=0 B=1' in b_data
                assert 'TURN: Player B' in b_data
                assert 'Score A=0 B=1' in receive_until(a,'ENDSTATE')
                with connect(port) as c:
                    assert 'Room is full' in receive_until(c,'Room is full')
                a.sendall(b'QUIT\n')
                assert 'disconnected' in receive_until(b,'disconnected')
                with connect(port) as replacement:
                    assert 'WELCOME: You are Player A' in receive_until(replacement,'ENDSTATE')
                    assert 'TURN: Player B' in receive_until(b,'ENDSTATE')
                    replacement.sendall(b'PLAY 0 2 0 3\n')
                    assert 'ERROR: Not your turn' in receive_until(replacement,'ERROR:')
        print('PASS: real TCP integration - connections, turns, scoring, validation, lock-protected reconnection')
    finally:
        process.terminate()
        try:
            process.wait(timeout=3)
        except subprocess.TimeoutExpired:
            process.kill()
            process.wait(timeout=3)

if __name__ == '__main__':
    main()
