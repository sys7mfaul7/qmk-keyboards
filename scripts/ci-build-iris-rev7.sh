#!/usr/bin/env bash
# Build the Keebio Iris Rev. 7 Vial firmware (.hex, ATmega32U4 / Atmel DFU, one file for both halves). Never flashes anything.
# Expects vial-qmk at $QMK_HOME (or $GITHUB_WORKSPACE/vial-qmk) with the shawn_rev7_vial keymap copied in
# and scripts/apply-vial-macro-eeprom-patch.sh applied (same as the Rev. 6b build).
set -euo pipefail

QMK_HOME=${QMK_HOME:-$(qmk config user.qmk_home | awk -F= '{print $NF}')}
QMK_HOME=${QMK_HOME:-${GITHUB_WORKSPACE:-.}/vial-qmk}
OUT=${OUT:-$PWD}
KB=keebio/iris/rev7
KM=shawn_rev7_vial
BUILT=keebio_iris_rev7_${KM}.hex
DEST=$OUT/keebio_iris_rev7_vial_cyan.hex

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

# Report size against the 28672-byte Atmel DFU limit (qmk compile already fails if it is exceeded).
python3 - "$DEST" <<'PY'
import sys
end = 0
base = 0
for line in open(sys.argv[1]):
    line = line.strip()
    n, a, t = int(line[1:3], 16), int(line[3:7], 16), int(line[7:9], 16)
    if t == 0:
        end = max(end, base + a + n)
    elif t == 4:
        base = int(line[9:13], 16) << 16
print(f"firmware size: {end}/28672 bytes ({28672 - end} free)")
PY
