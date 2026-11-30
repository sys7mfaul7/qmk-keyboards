#!/usr/bin/env bash
# Sequential left/right QMK builds so EE_HANDS UF2s don't collide in .build/.
# Expected to run after qmk config user.qmk_home / overlay_dir are set, and
# after scripts/apply-lulu-avr-rules-patch.sh has been applied.
set -euo pipefail

QMK_HOME=${QMK_HOME:-$(qmk config user.qmk_home | awk -F= '{print $NF}')}
QMK_HOME=${QMK_HOME:-${GITHUB_WORKSPACE:-.}/qmk_firmware}
OUT=${OUT:-$PWD}
KB=boardsource/lulu/avr
KM=shawn_iris
UF2_NAME=boardsource_lulu_avr_${KM}_blok.uf2

find_uf2() {
    local want=$1
    local p
    for p in "$QMK_HOME/$want" "$OUT/$want" "$PWD/$want"; do
        if [ -f "$p" ]; then
            echo "$p"
            return 0
        fi
    done
    # last resort: shallow search
    find "$QMK_HOME" "$OUT" -maxdepth 2 -type f -name "$want" 2>/dev/null | head -n 1
}

for half in left right; do
    HU=$(printf '%s' "$half" | tr 'a-z' 'A-Z')
    echo "=== QMK $KB:$KM CONVERT_TO=blok SHAWN_OLED=yes INIT_EE_HANDS_$HU ==="
    rm -f "$QMK_HOME/$UF2_NAME" "$OUT/$UF2_NAME" "$PWD/$UF2_NAME"
    qmk compile -c -kb "$KB" -km "$KM" \
        -e CONVERT_TO=blok \
        -e SHAWN_OLED=yes \
        -e "EXTRAFLAGS=-DINIT_EE_HANDS_$HU"
    src=$(find_uf2 "$UF2_NAME")
    if [ -z "$src" ] || [ ! -f "$src" ]; then
        echo "error: expected UF2 $UF2_NAME was not produced" >&2
        find "$QMK_HOME" "$OUT" -maxdepth 2 -name '*.uf2' -o -name '*.hex' -o -name '*.bin' >&2 || true
        exit 1
    fi
    dest="$OUT/lulu_qmk_oled_ssd1306_${half}.uf2"
    mv "$src" "$dest"
    ls -l "$dest"
done

echo "QMK builds complete:"
ls -l "$OUT"/lulu_qmk_oled_ssd1306_*.uf2
