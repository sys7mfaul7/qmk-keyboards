# qmk-keyboards

Personal QMK and Vial firmware for a small set of split keyboards that share one customized layout. The alphas, home-row mods, and layer map stay the same from board to board; only the thumb cluster changes when the hardware has fewer keys.

This is a [QMK userspace](https://github.com/qmk/qmk_userspace) repository: keymaps, a few keyboard patches, Vial layout exports, and CI live here — not a fork of `qmk_firmware`. Pushing to `main` (or a `v*` tag) builds firmware in GitHub Actions and attaches it to a GitHub Release. **CI never flashes a keyboard.**

## Keyboard inventory

| Keyboard | Model / rev | MCU / bootloader | Firmware | Notes | Docs |
|---|---|---|---|---|---|
| Boardsource Lulu | Lily58 / Lulu kit PCB, Pro Micro-footprint RP2040 (treated as a Boardsource Blok) | RP2040, UF2 (`RPI-RP2` drive), USB `4273:7685` | QMK and Vial | 58 keys, 4 thumbs per side, `EE_HANDS` (separate left/right UF2s), I2C SSD1306 OLEDs, Matrix-rain RGB | [README](keyboards/boardsource/lulu/README.md) · [layout export](layouts/lulu/README.md) |
| Keebio Iris | Rev. 6b (black case, grey keys) | ATmega32U4, Atmel DFU, USB `CB10:6456` | Vial | 56 keys, 3 thumbs per side, same layout with the Lulu's outer thumb keys dropped, no OLED, handedness from the PCB, one `.hex` for both halves | [README](keyboards/keebio/iris/README.md) · [layout export](layouts/iris/README.md) |

When a new keyboard is added, add a row here, give it its own README (hardware, flashing, layers), and register it in `scripts/gen-layer-diagrams.py` so each layer gets a diagram.

### In progress (not on `main`)

Firmware for other Iris revisions is on unmerged branches and is **not** built or documented from `main`. Those candidates currently use a **5-layer** trim of this layout (game, game-nav, and RGB/system layers dropped; `QK_BOOT` moved to thumbs). Leave the branches as they are until they are merged.

| Board | Branch | MCU / flash method |
|---|---|---|
| Keebio Iris Rev. 8 | [`iris-rev8-vial-cyan`](https://github.com/sys7mfaul7/qmk-keyboards/tree/iris-rev8-vial-cyan) | RP2040, UF2 |
| Keebio Iris LM-K Rev. 1 | [`lmk-rev1-vial-cyan`](https://github.com/sys7mfaul7/qmk-keyboards/tree/lmk-rev1-vial-cyan) | STM32G431, STM32 DFU (`dfu-util`) |
| Iris Rev. 6b candidates | [`iris-rev6b-qmk-settings-cyan`](https://github.com/sys7mfaul7/qmk-keyboards/tree/iris-rev6b-qmk-settings-cyan), [`iris-rev6b-vial`](https://github.com/sys7mfaul7/qmk-keyboards/tree/iris-rev6b-vial) | ATmega32U4, Atmel DFU |

## Shared layout

The compiled-in default for a fresh flash can differ from the live Vial layout. The live exports under `layouts/` are the source of truth:

- [Lulu `.vil`](layouts/lulu/boardsource_lulu_20261129_smt.vil) — what the Lulu is running after File → Load in Vial
- [Iris Rev. 6b `.vil`](layouts/iris/keebio_iris_rev6b_shawn_20261202.vil) — the same map with the two extra outer thumbs blanked; this is also the compiled Iris default (`keymap_layers.inc`)

Both boards use eight layers (base QWERTY, symbols/numpad, nav/function/clipboard, mouse, volume/scroll, game, game nav, RGB/system/boot). ASCII diagrams for every layer, generated from those files, live in each keyboard's README. Regenerate them with:

```bash
python3 scripts/gen-layer-diagrams.py
```

## What's in the repo

```
keyboards/boardsource/lulu/keymaps/shawn_iris/       # plain QMK keymap
keyboards/boardsource/lulu/keymaps/shawn_iris_vial/  # Vial keymap (vialrgb, 8 layers)
keyboards/keebio/iris/keymaps/shawn_lulu_vial/       # Iris Rev. 6b Vial keymap (Lulu layout)
layouts/lulu/*.vil                                   # live Vial layout export (Lulu source of truth)
layouts/iris/*.vil                                   # Iris export generated from the Lulu .vil
patches/                                             # upstream fixes applied in CI
scripts/                                             # CI, patch helpers, layer-diagram generator
qmk.json                                             # QMK userspace build targets (Lulu QMK halves)
.github/workflows/build_binaries.yaml
```

## CI builds

A push to `main`, a `v*` tag, a pull request, or a manual `workflow_dispatch` runs [`.github/workflows/build_binaries.yaml`](.github/workflows/build_binaries.yaml). Three build jobs, then a release job on `main` and tags:

| Job | Script | Artifacts |
|---|---|---|
| QMK (Lulu) | `scripts/ci-build-qmk.sh` | `lulu_qmk_oled_ssd1306_{left,right}.uf2` |
| Vial (Lulu) | `scripts/ci-build-vial.sh` | `lulu_vial_oled_ssd1306_{left,right}.uf2` |
| Iris Rev. 6b (Vial) | `scripts/ci-build-iris.sh` | `keebio_iris_rev6b_vial_shawn_lulu.hex` |

CI pins:

- QMK Firmware: `7a1bbf37c5c07da4ea0a162bb139083a46ef40a1`
- vial-qmk: `dd43959ae5c08d8a28d38a1acf7b04e86b14a344`

A one-line fix is applied in CI to `keyboards/boardsource/lulu/avr/rules.mk` so `lib/oled.c` compiles only when OLED is enabled. Upstream still adds it unconditionally, which breaks OLED-off builds. The same patch is required for local Lulu builds.

The Iris job applies `patches/vial-qmk-macro-eeprom-min-size.patch` so the 8-layer map (which leaves only 23 bytes for Vial macros) can still compile. See the [Iris README](keyboards/keebio/iris/README.md) for the size trade-offs.

## Flashing

Flashing is always manual, one half at a time. **Never plug or unplug the TRRS cable while USB is connected.**

- **Lulu (RP2040, UF2):** double-tap reset, copy the matching left or right UF2 to the `RPI-RP2` drive. Full steps, Vial unlock, and artifact names: [Lulu README](keyboards/boardsource/lulu/README.md).
- **Iris Rev. 6b (ATmega32U4, Atmel DFU):** enter the bootloader and flash the `.hex` with `dfu-programmer` (same file on both halves). Full steps: [Iris README](keyboards/keebio/iris/README.md).

## Layout: `.vil` vs `keymap.c`

`layouts/lulu/boardsource_lulu_20261129_smt.vil` is the source of truth for the **current** live Lulu layout. It was exported from Vial after on-keyboard edits (tap-hold timings, layer keys, and so on).

The firmware `keymap.c` is the **compiled default** — what you get on a fresh flash, before any Vial File → Load. They may differ. After flashing Vial firmware:

1. Open Vial
2. File → Load
3. Choose the `.vil` in `layouts/lulu/` (or the Iris export in `layouts/iris/` for the Rev. 6b)

To keep Git in sync when you tweak the layout in Vial: File → Save (or Save As) over the `.vil` (or a dated new file in the same folder), commit, and push. No rebuild is required for layout-only changes. Re-run `python3 scripts/gen-layer-diagrams.py` so the README diagrams stay accurate. For the Iris keymap, also regenerate `keymap_layers.inc` with `scripts/iris-vil-to-keymap.py` (usage in the script header).

To change the compiled default (so a fresh flash already matches), edit `keymap.c` (and `config.h` / `rules.mk` / `shawn_oled.c` as needed), commit, wait for CI, and flash the new firmware. Then re-export a `.vil` if you want the file and the firmware to agree.

## Adding another keyboard

1. Put the keymap at `keyboards/<vendor>/<keyboard>/keymaps/<name>/` (the same path QMK would use inside `qmk_firmware`).
2. Add a `keyboards/<vendor>/<keyboard>/README.md` with model/revision, hardware (MCU, bootloader, split connection, OLED/encoders — only facts from the repo), the QMK target, `CONVERT_TO` if any, flashing steps, CI artifact names, and a layer table. Include `<!-- layers:start -->` / `<!-- layers:end -->` markers where the diagrams should go.
3. Add a row to the [keyboard inventory](#keyboard-inventory) above, linking that README.
4. Register the board in `scripts/gen-layer-diagrams.py` (shape, source file, README paths, layer names) and run `python3 scripts/gen-layer-diagrams.py`.
5. For a **QMK** firmware job, add a left and right (or single) target to `qmk.json`. From a machine with QMK set up you can run:
   ```bash
   qmk config user.overlay_dir="$(pwd)"
   qmk userspace-add -kb <keyboard> -km <name>
   ```
   Then edit the new `qmk.json` entry to include `CONVERT_TO`, `EXTRAFLAGS` (`-DINIT_EE_HANDS_LEFT` / `_RIGHT` for split `EE_HANDS` boards), and any extra `-e` flags. Also extend `scripts/ci-build-qmk.sh` so CI produces uniquely named UF2s (the official `qmk userspace-compile` path can collide when two halves share an output name).
6. For a **Vial** firmware job, add `keyboards/.../keymaps/<name>_vial/` (including `vial.json`) and extend the matching `scripts/ci-build-*.sh` plus a job in `.github/workflows/build_binaries.yaml`.
7. Drop a Vial export in `layouts/<keyboard>/` and mention it in that keyboard's README as the live layout source of truth.
8. Push to `main`. CI should publish new artifacts on the `latest` release.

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

Iris Rev. 6b local builds are documented in the [Iris README](keyboards/keebio/iris/README.md).

Optional QMK flags used in earlier local experiments (not built in CI): `-e SHAWN_OLED=yes` plus `-DSHAWN_OLED_SH1106` for 128×64 SH1106 panels, or omit `SHAWN_OLED` for a no-OLED Vial build.

## Releases and artifacts

- Every workflow run uploads `Firmware-QMK`, `Firmware-Vial`, and `Firmware-Iris-rev6b` artifacts.
- A push to `main` updates the moving [`latest` release](https://github.com/sys7mfaul7/qmk-keyboards/releases/tag/latest).
- A push of a `v*` tag creates a versioned release with the same files.

Toolchain hashes will not match a firmware built on another machine; sizes should be close.

## License

Original work in this repository is [GPL-2.0-or-later](LICENSE), Copyright 2026 sys7mfaul7.
