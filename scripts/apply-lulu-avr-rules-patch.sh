#!/usr/bin/env bash
# Apply the boardsource/lulu/avr rules.mk OLED fix to a QMK or vial-qmk tree.
# Upstream unconditionally compiles lib/oled.c, which fails when OLED is off
# and is only wanted when the OLED driver is enabled.
set -euo pipefail

ROOT=${1:-}
if [ -z "$ROOT" ] || [ ! -d "$ROOT" ]; then
    echo "usage: $0 <qmk_firmware-or-vial-qmk-dir>" >&2
    exit 2
fi

FILE="$ROOT/keyboards/boardsource/lulu/avr/rules.mk"
if [ ! -f "$FILE" ]; then
    echo "error: missing $FILE" >&2
    exit 1
fi

if grep -q 'filter yes,\$(strip \$(OLED_ENABLE))' "$FILE"; then
    echo "already patched: $FILE"
    exit 0
fi

if grep -qx 'SRC += lib/oled.c' "$FILE"; then
    cat > "$FILE" << 'RULES'
# lib/oled.c only builds when the OLED driver is enabled (lazy expansion: OLED_ENABLE is final by then)
SRC += $(if $(filter yes,$(strip $(OLED_ENABLE))),lib/oled.c)
RULES
    echo "patched: $FILE"
    exit 0
fi

echo "error: unexpected contents in $FILE" >&2
echo "-----" >&2
cat "$FILE" >&2
echo "-----" >&2
exit 1
