# qmk-keyboards

My personal QMK and Vial keymaps, built in GitHub Actions.

This is a [QMK userspace](https://github.com/qmk/qmk_userspace) repository: only keymaps, a small keyboard patch, layouts, and CI live here — not a fork of `qmk_firmware`. Pushing to `main` (or a `v*` tag) builds left and right UF2s for each firmware flavor and attaches them to a GitHub Release.

**Lulu is first.** The Keebio Iris Rev. 6b and Rev. 8 are built too (Vial, same layout as the Lulu); other Iris boards will be added as layouts are provided. See [keyboards/keebio/iris/README.md](keyboards/keebio/iris/README.md). Iris boards are never flashed by automation: CI only builds files.

## What's in the repo

```
keyboards/boardsource/lulu/keymaps/shawn_iris/       # plain QMK keymap
keyboards/boardsource/lulu/keymaps/shawn_iris_vial/  # Vial keymap (vialrgb, 8 layers)
layouts/lulu/*.vil                                   # live Vial layout export (source of truth)
patches/                                             # upstream fixes applied in CI (Lulu OLED rules.mk, vial-qmk macro EEPROM check)
keyboards/keebio/iris/keymaps/shawn_lulu_vial/       # Iris Rev. 6b Vial keymap (Lulu layout)
scripts/                                             # CI + patch helpers
qmk.json                                             # QMK userspace build targets
.github/workflows/build_binaries.yaml
```

## Firmware flavors (Lulu)

Lulu is a socketed Lily58/Lulu kit PCB with a Pro Micro-footprint RP2040 (treated as a Boardsource Blok). Target: `boardsource/lulu/avr` with `CONVERT_TO=blok`.

| Artifact | What it is |
|---|---|
| `lulu_qmk_oled_ssd1306_left.uf2` / `_right.uf2` | Plain QMK, I2C SSD1306 OLED, Matrix-rain RGB |
| `lulu_vial_oled_ssd1306_left.uf2` / `_right.uf2` | Vial + OLED (the firmware currently on the board) |

Each half has its own UF2 because handedness is written at boot (`EE_HANDS`). The left file goes on the left half, the right file on the right half.

CI pins:

- QMK Firmware: `7a1bbf37c5c07da4ea0a162bb139083a46ef40a1`
- vial-qmk: `dd43959ae5c08d8a28d38a1acf7b04e86b14a344`

A one-line fix is applied in CI to `keyboards/boardsource/lulu/avr/rules.mk` so `lib/oled.c` compiles only when OLED is enabled. Upstream still adds it unconditionally, which breaks OLED-off builds. The same patch is required for local builds.

## Flashing (Lulu)

1. Unplug the other half if you need to. **Never plug or unplug the TRRS cable while USB is connected.**
2. Plug USB into the half you want to flash.
3. Double-tap the reset button. A drive named `RPI-RP2` should appear.
4. Copy **only** the matching UF2:
   - left UF2 → left half
   - right UF2 → right half
5. The drive ejects itself when the flash finishes. Repeat for the other half, still without connecting or disconnecting TRRS while USB is plugged in.

Vial unlock (needed only for bootloader / a few security-sensitive commands; normal remapping works while locked): in Vial click Unlock, then hold the two top-left keys on the left half until the progress bar fills. It stays unlocked until you lock it or unplug the keyboard.

## Layout: `.vil` vs `keymap.c`

`layouts/lulu/boardsource_lulu_20261129_smt.vil` is the source of truth for the **current** live layout. It was exported from Vial after on-keyboard edits (tap-hold timings, layer keys, and so on).

The firmware `keymap.c` is the **compiled default** — what you get on a fresh flash, before any Vial File → Load. They may differ. After flashing Vial firmware:

1. Open Vial
2. File → Load
3. Choose the `.vil` in `layouts/lulu/`

To keep Git in sync when you tweak the layout in Vial: File → Save (or Save As) over the `.vil` (or a dated new file in `layouts/lulu/`), commit, and push. No rebuild is required for layout-only changes.

To change the compiled default (so a fresh flash already matches), edit `keymap.c` (and `config.h` / `rules.mk` / `shawn_oled.c` as needed), commit, wait for CI, and flash the new UF2s. Then re-export a `.vil` if you want the file and the firmware to agree.

## Adding another keyboard

1. Put the keymap at `keyboards/<vendor>/<keyboard>/keymaps/<name>/` (the same path QMK would use inside `qmk_firmware`).
2. Add a `keyboards/<vendor>/<keyboard>/README.md` with hardware notes, the QMK target, `CONVERT_TO` if any, and flashing steps.
3. For a **QMK** firmware job, add a left and right (or single) target to `qmk.json`. From a machine with QMK set up you can run:
   ```bash
   qmk config user.overlay_dir="$(pwd)"
   qmk userspace-add -kb <keyboard> -km <name>
   ```
   Then edit the new `qmk.json` entry to include `CONVERT_TO`, `EXTRAFLAGS` (`-DINIT_EE_HANDS_LEFT` / `_RIGHT` for split `EE_HANDS` boards), and any extra `-e` flags. Also extend `scripts/ci-build-qmk.sh` so CI produces uniquely named UF2s (the official `qmk userspace-compile` path can collide when two halves share an output name).
4. For a **Vial** firmware job, add `keyboards/.../keymaps/<name>_vial/` (including `vial.json`) and extend `scripts/ci-build-vial.sh` plus the Vial job in `.github/workflows/build_binaries.yaml`.
5. Drop a Vial export in `layouts/<keyboard>/` and mention it in that keyboard's README as the live layout source of truth.
6. Push to `main`. CI should publish new artifacts on the `latest` release.

For Keebio Iris boards, CI builds firmware files only and nothing flashes a keyboard; flashing stays manual (see the Iris README).

## Building locally

You still need a QMK (and, for Vial, vial-qmk) checkout. This repo is only the userspace overlay.

```bash
# one-time
qmk setup   # or clone qmk/qmk_firmware yourself
git clone https://github.com/sys7mfaul7/qmk-keyboards.git
cd qmk-keyboards
qmk config user.qmk_home="$HOME/qmk_firmware"
qmk config user.overlay_dir="$(pwd)"
bash scripts/apply-lulu-avr-rules-patch.sh "$HOME/qmk_firmware"

# QMK left + right (writes lulu_qmk_oled_ssd1306_{left,right}.uf2 here)
bash scripts/ci-build-qmk.sh

# Vial: use a vial-qmk clone pinned to dd43959ae5c08d8a28d38a1acf7b04e86b14a344
git clone https://github.com/vial-kb/vial-qmk.git ~/vial-qmk
git -C ~/vial-qmk checkout dd43959ae5c08d8a28d38a1acf7b04e86b14a344
git -C ~/vial-qmk submodule update --init --recursive
bash scripts/apply-lulu-avr-rules-patch.sh ~/vial-qmk
mkdir -p ~/vial-qmk/keyboards/boardsource/lulu/keymaps/shawn_iris_vial
cp -a keyboards/boardsource/lulu/keymaps/shawn_iris_vial/. \
  ~/vial-qmk/keyboards/boardsource/lulu/keymaps/shawn_iris_vial/
qmk config user.qmk_home="$HOME/vial-qmk"
bash scripts/ci-build-vial.sh
```

Optional QMK flags used in earlier local experiments (not built in CI): `-e SHAWN_OLED=yes` plus `-DSHAWN_OLED_SH1106` for 128×64 SH1106 panels, or omit `SHAWN_OLED` for a no-OLED Vial build.

## Releases and artifacts

- Every workflow run uploads `Firmware-QMK` and `Firmware-Vial` artifacts.
- A push to `main` updates the moving [`latest` release](https://github.com/sys7mfaul7/qmk-keyboards/releases/tag/latest).
- A push of a `v*` tag creates a versioned release with the same UF2s.

Toolchain hashes will not match a firmware built on another machine; sizes should be close.

## License

Original work in this repository is [GPL-2.0-or-later](LICENSE), Copyright 2026 sys7mfaul7.
