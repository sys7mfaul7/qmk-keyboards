# Keebio Iris Rev. 7 (white keys, gray case): Vial build (build only, not flashed)

Keymap: `keyboards/keebio/iris/keymaps/shawn_rev7_vial`. CI target: `keebio/iris/rev7` (vial-qmk `dd43959a`),
artifact `keebio_iris_rev7_vial_cyan.hex` built by `scripts/ci-build-iris-rev7.sh`.

## Which revision this board is
The board on C-3PO's USB bus enumerates as `cb10:7256  Keebio Iris Rev. 7` (stock firmware), so it is a Rev. 7, not a Rev. 8.
- Rev. 7: ATmega32U4, Atmel DFU, USB PID `0x7256`. Same flash and EEPROM limits as the Rev. 6b.
- Rev. 8: RP2040, UF2 (`RPI-RP2` drive), USB PID `0x8256`.
The earlier `iris-rev8-vial-cyan` UF2 was built for an RP2040 and does not run on this board. Do not flash it here.

## Same as the Rev. 6b 5-layer build
- 5 layers, QMK Settings tab, NKRO on, mouse keys on layer 3, Num Lock forced on once per boot, default solid cyan, underglow off, encoders off.
- Layer 1 (hold left inner thumb) number row is F1-F10; layer 2 (hold right inner thumb) is F1-F10; layer 3 (both inner thumbs, either order) is F11-F20.
- `QK_BOOT` on layer 1 left-outer thumb (matrix 4,2, base Alt) and layer 2 right-outer thumb (matrix 9,2, base Alt).
- One hex for both halves (handedness from the PCB, pin D5).

## Getting into the bootloader (Atmel DFU)
- Stock firmware on the board: press the reset button on the PCB of the half that has USB plugged in (a hole in the bottom plate); or use a `QK_BOOT` key if the stock keymap has one.
- After this firmware: hold Space, then left Alt (layer 1), or hold Backspace, then right Alt (layer 2). It resets the half that USB is plugged into.
- Check with `lsusb`: the half shows up as `03eb:2ff4 Atmel Corp. ATmega32U4 DFU bootloader`.
- One half at a time. Never plug or unplug the TRRS cable while USB is connected.
```bash
dfu-programmer atmega32u4 erase --force
dfu-programmer atmega32u4 flash keebio_iris_rev7_vial_cyan.hex
dfu-programmer atmega32u4 reset
```
Repeat on the other half. Afterwards optionally load the layout in Vial (File > Load). Vial unlock: hold the two top-left keys of the left half.
