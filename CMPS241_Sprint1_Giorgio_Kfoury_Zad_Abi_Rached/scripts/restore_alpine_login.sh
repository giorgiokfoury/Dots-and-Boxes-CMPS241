#!/bin/sh
set -eu
if [ "$(id -u)" != 0 ]; then
    echo 'Run as root inside the Alpine VM.' >&2
    exit 1
fi
if [ ! -f /etc/inittab.dots-and-boxes.original ]; then
    echo 'No original /etc/inittab backup was found.' >&2
    exit 1
fi
cp /etc/inittab.dots-and-boxes.original /etc/inittab
echo 'Original /etc/inittab restored. Reboot the VM to restore normal login.'
