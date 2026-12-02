#!/usr/bin/env bash
# Build the Keebio Iris Rev. 8 Vial firmware (one UF2 for both halves, RP2040). Never flashes anything.
# Expects vial-qmk at $QMK_HOME (or $GITHUB_WORKSPACE/vial-qmk) with the shawn_rev8_vial keymap copied in.
# No vial-qmk patch is needed: the macro-EEPROM check passes on RP2040.
set -euo pipefail

QMK_HOME=${QMK_HOME:-$(qmk config user.qmk_home | awk -F= '{print $NF}')}
QMK_HOME=${QMK_HOME:-${GITHUB_WORKSPACE:-.}/vial-qmk}
OUT=${OUT:-$PWD}
KB=keebio/iris/rev8
KM=shawn_rev8_vial
BUILT=keebio_iris_rev8_${KM}.uf2
DEST=$OUT/keebio_iris_rev8_vial_cyan.uf2

rm -f "$QMK_HOME/$BUILT" "$OUT/$BUILT" "$DEST"
echo "=== Vial $KB:$KM ==="
qmk compile -c -kb "$KB" -km "$KM"
src=""
for p in "$QMK_HOME/$BUILT" "$OUT/$BUILT" "$PWD/$BUILT"; do
    if [ -f "$p" ]; then src=$p; break; fi
done
if [ -z "$src" ]; then
    echo "error: $BUILT was not produced" >&2
    exit 1
fi
cp "$src" "$DEST"
ls -l "$DEST"
sha256sum "$DEST"
