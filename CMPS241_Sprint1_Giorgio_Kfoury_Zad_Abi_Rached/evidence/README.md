# Alpine Linux 3.22.1 verification

Original screenshots from the team's VM, December 3, 2026.

- ss1.png: strict build and automated tests (earlier clone attempts visible).
- ss2.png: GDB sample game and normal exit.
- ss3.png: Valgrind sample game; zero errors and leaks.
- ss4.png: Valgrind bot unit tests; zero errors and leaks.
- ss5.png: automatic startup setup.
- ss6.png: initial automatic two-player launch.
- ss7.png: final mode-selection menu.
- ss8.png: two-player move validation.
- ss9.png: bot response and search statistics.

The raw GDB and Valgrind text logs were generated on the VM but were not supplied for this archive. To reproduce them, run `make debug-check` and `make valgrind-check` on Alpine.
