#!/bin/sh
# Execute inside the Alpine VM as root AFTER installing it to a persistent disk.
# This replaces only tty1's login prompt with a game launcher. tty2 is preserved.
set -eu

if [ "$(id -u)" != 0 ]; then
    echo 'Run this script as root inside the Alpine VM: su -' >&2
    exit 1
fi
if [ ! -f /etc/alpine-release ]; then
    echo 'This script is intended for a standard Alpine Linux VM only.' >&2
    exit 1
fi
if [ ! -f /etc/inittab ]; then
    echo 'Could not find /etc/inittab. Check which init system this VM uses.' >&2
    exit 1
fi
if ! command -v make >/dev/null 2>&1 || ! command -v cc >/dev/null 2>&1; then
    apk add --no-cache build-base
fi

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
PROJECT_DIR=$(dirname "$SCRIPT_DIR")
make -C "$PROJECT_DIR" all test

mkdir -p /opt/dots-and-boxes/bin
cp "$PROJECT_DIR/bin/dots-and-boxes" /opt/dots-and-boxes/bin/dots-and-boxes
chmod 755 /opt/dots-and-boxes/bin/dots-and-boxes

if ! id dotsgame >/dev/null 2>&1; then
    adduser -D -H -s /bin/sh dotsgame
fi

cat > /usr/local/bin/dots-and-boxes-launch <<'LAUNCHER'
#!/bin/sh
# Invoked by BusyBox getty on tty1; run the game as an unprivileged user.
while :; do
    printf '\033[2J\033[H'
    echo "1. Human vs Human | 2. Human vs Bot"
    read -r mode
    [ "$mode" = 2 ] && opt=--bot || opt=""
    su -s /bin/sh -c "/opt/dots-and-boxes/bin/dots-and-boxes $opt" dotsgame
    printf '\nPress Enter to start a new game (or Ctrl+C to stop here): '
    IFS= read -r answer || sleep 2
 done
LAUNCHER
chmod 755 /usr/local/bin/dots-and-boxes-launch

if [ ! -f /etc/inittab.dots-and-boxes.original ]; then
    cp /etc/inittab /etc/inittab.dots-and-boxes.original
fi

# Preserve the rest of Alpine's system and ensure an admin login on tty2.
tmpfile=$(mktemp /etc/inittab.dots.XXXXXX)
awk '!/^tty1::/' /etc/inittab > "$tmpfile"
if ! grep -q '^tty2::' "$tmpfile"; then
    printf '%s\n' 'tty2::respawn:/sbin/getty 38400 tty2' >> "$tmpfile"
fi
printf '%s\n' 'tty1::respawn:/sbin/getty -n -i -l /usr/local/bin/dots-and-boxes-launch 38400 tty1' >> "$tmpfile"
chmod 644 "$tmpfile"
cat "$tmpfile" > /etc/inittab
rm -f "$tmpfile"

echo 'Installed the game and configured tty1 to launch automatically after boot.'
echo 'IMPORTANT: Test in the VM. Reboot using: reboot'
echo 'For admin login, press Ctrl+Alt+F2 (or use your VM console switch) for tty2.'
echo 'To undo: run scripts/restore_alpine_login.sh as root, then reboot.'
