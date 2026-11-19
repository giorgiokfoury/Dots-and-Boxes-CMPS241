# Alpine Linux VM setup - no GUI, automatic game launch

## VM installation

Create an Alpine Linux virtual machine in UTM, VirtualBox or another hypervisor. Use a matching architecture for your host (e.g., aarch64 on Apple Silicon). During installation, select a persistent virtual disk, and choose a text-only installation (no desktop environment). Install git and a C compiler using `apk add --no-cache git build-base`. If using a shared Mac host folder, ensure it is accessible in the VM before copying code.

For a course submission, make sure the running VM is really Alpine Linux and not Ubuntu/Debian. Verify with `cat /etc/alpine-release`.

## Transfer files

Option A: Clone your repository from GitHub after uploading it:

```sh
apk add --no-cache git build-base
# Replace the URL with your real project repo address:
git clone https://github.com/YOUR-ACCOUNT/YOUR-REPO.git
cd YOUR-REPO
```

Option B: Copy/extract the supplied ZIP into the Alpine VM via a supported shared folder or `scp`, then `cd` to the project root. Do not try running the macOS/Linux binary from the ZIP on a different CPU/OS; recompile *inside Alpine*.

## Compile and test

```sh
make clean all
make test
make test-cli
./bin/dots-and-boxes
```

Exit from the game using `q`, then configure automatic startup. Work as root (`su -`) if the terminal is logged in as a normal user.

## Configure tty1 auto-launch

```sh
sh scripts/configure_alpine_autostart.sh
reboot
```

The script uses Alpine's BusyBox getty on `tty1` with the `-n -l` options to invoke the game launcher without asking for username/password. It runs the game under the **unprivileged** `dotsgame` account rather than a root interactive session. A normal login stays available on tty2. Do not use this configuration on a shared or production computer.

### Required proof

1. Power the VM completely off (not suspend).
2. Start the Alpine VM normally.
3. Confirm the first interactive console screen is the game (not a login/password prompt).
4. Take a real screenshot of the running VM; include enough of the VM frame to show it is an Alpine guest.
5. Play several turns, including claiming a box. Take a screenshot of the displayed owner letter and updated scores.
6. Re-run `make test`, `make test-cli`, GDB, and Valgrind **inside the VM** and retain real output.

### Troubleshooting and recovery

- If the game does not appear, access an alternate console: **Ctrl+Alt+F2** inside the guest (UTM may require a VM-specific key combination) to reach tty2.
- If screen stays blank, try an alternate Linux virtual console or boot the Alpine ISO in rescue mode and inspect `/etc/inittab`.
- To restore the original login behavior: run `sh scripts/restore_alpine_login.sh` as root, then `reboot`.
- If you see errors about `getty` options or input not being read, run `/sbin/getty --help` and compare with your Alpine version; this is an unverified setup path until you test it in your VM.
- If you see “read-only filesystem” after reboot, the OS may be running from a live image; install Alpine to a persistent virtual disk.
- If launching as `dotsgame` fails, check `/opt/dots-and-boxes/bin/dots-and-boxes` is executable and that `id dotsgame` returns a user.

## Security note

This setup bypasses login on the dedicated game console tty1 to meet the assignment's demonstration requirement, so anyone with access to that console can play. It does not remove the password requirement for normal administration on tty2.
