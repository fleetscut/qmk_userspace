# QMK keymaps

My keymaps for all QMK keyboards. The firmware code lives in separate repos.

## Repos

| Folder | What it is |
|---|---|
| `qmk_userspace` | This repo: keymaps, `flash.sh`, and Bastard Keyboards' modules (submodule) |
| `bastardkb-qmk` | Bastard Keyboards' QMK. Used for the Charybdis |
| `qmk_firmware` | Standard QMK. Used for everything else |

`qmk` always takes keymaps from this repo. The firmware depends on where you run it:

- inside `qmk_firmware`: standard QMK
- anywhere else: Bastard Keyboards' QMK

## Flash the Charybdis

The board is a **4x6 splinktegrated rev1**. With rev3 firmware, only the half plugged into USB works.

```sh
cd ~/repos/qmk_userspace
./flash.sh          # right half only
./flash.sh both     # right, then left
./flash.sh left     # left half only
./flash.sh build    # build only
```

The script says when to plug in each half, then waits for the `RPI-RP2` drive, mounts it and flashes.

- Keymap changes usually only need the right half.
- Flash **both** after changing `config.h` or `rules.mk`, or updating QMK or the modules.
- Never connect or disconnect the cable between the halves while USB is plugged in.
- In normal use, plug USB into the **right** half.

### Flashing mode

Plug USB into the half you want to flash, then either:

- double-tap its reset button, or
- unplug USB, hold the outer top corner key (left of `1` or right of `0`), and plug it back in. This also clears saved settings.

## Flash any other keyboard

```sh
cd ~/repos/qmk_firmware
qmk new-keymap -kb planck/rev7 -km fleetscut   # first time only
qmk flash -kb planck/rev7 -km fleetscut
```

## Charybdis keymap notes

The keymap is in `keyboards/bastardkb/charybdis/4x6/keymaps/fleetscut`.

- `keymap.json` turns on two modules. `bk_pointing_device` provides sniping, drag-scroll and DPI keys. It needs `argos`, which needs VIA, so keep `VIA_ENABLE = yes`.
- The tapping term is 150 ms, set in `config.h`.
- Argos turns on Flow Tap, which makes home-row mods act as plain letters during fast typing. `is_flow_tap_key()` at the end of `keymap.c` turns it off.
- `DPI_RST` (`F` or `U` on the `MOUSE` layer) resets the speeds to 700 normal, 200 sniping and 500 drag-scroll.
- `MS_BOTH` (`Space` thumb key on the `MOUSE` layer) holds the left and right mouse buttons together, for CAD.
- `AUTO_MOUSE_DEFAULT_LAYER` in `config.h` must match the number of the `MOUSE` layer (5).

## Update

Standard QMK:

```sh
cd ~/repos/qmk_firmware
git pull
git submodule update --init --recursive
```

Bastard Keyboards' QMK and modules (update them together, then run `./flash.sh both`):

```sh
cd ~/repos/bastardkb-qmk
git pull
git submodule update --init --recursive

cd ~/repos/qmk_userspace
git submodule update --remote modules/bastardkb
```

If the new version works, commit the `modules/bastardkb` change here.

## Set up a new computer

Install the `qmk` command first, then:

```sh
cd ~/repos
git clone --recurse-submodules git@github.com:fleetscut/qmk_userspace.git
git clone --recurse-submodules https://github.com/bastardkb/bastardkb-qmk.git
git clone --recurse-submodules https://github.com/qmk/qmk_firmware.git

qmk config user.overlay_dir="$HOME/repos/qmk_userspace"
qmk config user.qmk_home="$HOME/repos/bastardkb-qmk"
```

## Troubleshooting

- **Only one half works:** check that both halves have rev1 firmware, USB is in the right half, and the cable between them is fully seated.
- **A key change doesn't show up after flashing:** VIA only reloads the layout when the firmware's build date changes, so a second flash on the same day keeps the old layout. Clear the saved settings (next point).
- **Odd behaviour after flashing:** clear the saved settings. Hold the `Del` thumb key (`FN` layer) and press the `Tab` thumb key (`EE_CLR`). This also resets the DPI.
- **Stuck on "Waiting for the RPI-RP2 drive":** the half isn't in flashing mode. Double-tap reset again.
- **`modules/bastardkb` is empty:** run `git submodule update --init`.
- **Undeclared keycode errors after an update:** a keycode was probably renamed. Compare with the `vendor` keymap in [Bastard Keyboards' userspace](https://github.com/Bastardkb/qmk_userspace).

## GitHub build

GitHub builds the keyboards listed in `qmk.json` on every push, all with Bastard Keyboards' QMK. The old Corne, Dactyl Manuform and Skeletyl keymaps don't currently compile. The first two are in `qmk.json`, so the build may show as failed.

General help: [QMK userspace template](https://github.com/qmk/qmk_userspace) and [QMK docs](https://docs.qmk.fm/).
