#!/usr/bin/env bash
# Build the Keebio Iris LM-K Rev. 1 Vial firmware (.bin, STM32G431 / STM32 DFU, one file for both halves).
# Never flashes anything. Expects vial-qmk at $QMK_HOME (or $GITHUB_WORKSPACE/vial-qmk) with the
# shawn_lmk_vial keymap copied in. No vial-qmk patch is needed.
set -euo pipefail

QMK_HOME=${QMK_HOME:-$(qmk config user.qmk_home | awk -F= '{print $NF}')}
QMK_HOME=${QMK_HOME:-${GITHUB_WORKSPACE:-.}/vial-qmk}
OUT=${OUT:-$PWD}
KB=keebio/iris_lm/k1
KM=shawn_lmk_vial
BUILT=keebio_iris_lm_k1_${KM}.bin
DEST=$OUT/keebio_iris_lmk_rev1_vial_cyan.bin

# qmk appends a DFU suffix with dfu-suffix (from dfu-util).
command -v dfu-suffix >/dev/null 2>&1 || { apt-get update -qq && apt-get install -y -qq dfu-util; }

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
dfu-suffix -c "$DEST" || true
