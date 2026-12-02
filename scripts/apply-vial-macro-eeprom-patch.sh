#!/usr/bin/env bash
# Make vial-qmk's "at least 100 bytes of EEPROM left for macros" build check overridable
# (DYNAMIC_KEYMAP_MACRO_EEPROM_MIN_SIZE). Needed by the Iris Rev 6b keymap: 8 layers on an
# ATmega32U4 (1024 B EEPROM) leave 23 B for Vial macros. Default behaviour is unchanged.
set -euo pipefail
ROOT=${1:-}
if [ -z "$ROOT" ] || [ ! -d "$ROOT" ]; then
    echo "usage: $0 <vial-qmk-dir>" >&2
    exit 2
fi
HERE=$(cd "$(dirname "$0")/.." && pwd)
FILE="$ROOT/quantum/nvm/eeprom/nvm_dynamic_keymap.c"
if grep -q DYNAMIC_KEYMAP_MACRO_EEPROM_MIN_SIZE "$FILE"; then
    echo "already patched: $FILE"
    exit 0
fi
if command -v patch >/dev/null 2>&1; then
    patch -p1 -d "$ROOT" < "$HERE/patches/vial-qmk-macro-eeprom-min-size.patch"
else
    (cd "$ROOT" && git apply "$HERE/patches/vial-qmk-macro-eeprom-min-size.patch")
fi
echo "patched: $FILE"
