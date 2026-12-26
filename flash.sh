#!/usr/bin/env bash
# Build the Charybdis 4x6 firmware and flash it to one or both halves.
#
# Usage: ./flash.sh [right|left|both|build]     (default: right)
#
# Keymap-only changes usually need just the right half (the one on USB). Use
# "both" after changing config.h or rules.mk, or updating QMK or the modules.
#
# Override the board or keymap with KB=... or KM=...
set -euo pipefail

# rev1 and rev3 use different wiring between the halves: this must match the board.
KB="${KB:-bastardkb/charybdis/4x6/splinktegrated_rev1}"
KM="${KM:-fleetscut}"

# The RP2040 bootloader drive, found by label because /dev/sdX can change.
DRIVE=/dev/disk/by-label/RPI-RP2

is_mounted() { findmnt --source "$(readlink -f "$DRIVE")" >/dev/null; }

# qmk flash only finds the drive once it is mounted.
mount_drive() {
    echo "Waiting for the RPI-RP2 drive..."
    until [[ -e $DRIVE ]]; do sleep 0.5; done
    sleep 1 # give a desktop automounter the chance to go first
    is_mounted || udisksctl mount -b "$(readlink -f "$DRIVE")" || is_mounted
}

half="${1:-right}"
case "$half" in
    both)       halves=(right left) ;;
    right|left) halves=("$half") ;;
    build)      halves=() ;;
    *)          echo "Usage: $0 [right|left|both|build]" >&2; exit 2 ;;
esac

echo "==> Building $KB:$KM"
qmk compile -c -kb "$KB" -km "$KM"

for half in "${halves[@]}"; do
    echo
    echo "==> ${half^^} half"
    echo "    1. Unplug USB, then disconnect the cable between the halves."
    echo "    2. Plug USB into the $half half."
    echo "    3. Double-tap reset on the $half half. It flashes once the drive appears."
    echo
    mount_drive
    qmk flash -kb "$KB" -km "$KM"
    echo "==> ${half^^} half flashed"
    # The half restarts after flashing; don't mistake its drive for the next half's.
    while [[ -e $DRIVE ]]; do sleep 0.5; done
done

if ((${#halves[@]})); then
    echo
    echo "Done. Unplug USB, reconnect the halves, then plug USB into the RIGHT half."
fi
