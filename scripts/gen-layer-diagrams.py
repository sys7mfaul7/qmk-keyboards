#!/usr/bin/env python3
# Copyright 2026 sys7mfaul7
# SPDX-License-Identifier: GPL-2.0-or-later
"""Generate ASCII layer diagrams from keymap sources and insert them into READMEs.

Sources understood (first existing path in each board's `sources` list wins):

  * Vial/VIA ``.vil`` JSON (preferred when it is the live layout)
  * QMK ``keymap.c`` / ``keymap_layers*.inc`` (``LAYOUT(...)`` macros)
  * QMK ``keymap.json`` (Configurator export)
  * Vial ``vial.json`` is the *keyboard definition*, not a keymap, and is ignored
  * ZMK ``.keymap`` files (basic ``bindings = < ... >`` blocks)

Diagrams are written between ``<!-- layers:start -->`` and ``<!-- layers:end -->``
in each README listed for a board. Those markers must already be present.

Usage (from the repo root):

    python3 scripts/gen-layer-diagrams.py              # update READMEs
    python3 scripts/gen-layer-diagrams.py --stdout     # print Markdown
    python3 scripts/gen-layer-diagrams.py --check      # parse only, write nothing
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

START = "<!-- layers:start -->"
END = "<!-- layers:end -->"

# ---------------------------------------------------------------------------
# Board registry
# ---------------------------------------------------------------------------
#
# When you add a keyboard: append an entry, put the markers in its README(s),
# add a row to the inventory table in the top-level README, and re-run this
# script. `shape` selects the physical outline (thumb count, split gap).

LAYERS_SHARED = [
    (0, "Base QWERTY", "default"),
    (1, "F1–F10 / numpad / symbols", "hold left inner thumb `Spc/L1`"),
    (2, "Nav / F1–F10 / clipboard / keypad `+ = -`", "hold right inner thumb `Bspc/L2`"),
    (3, "F11–F20 / mouse", "both inner thumbs, either order: from L1 hold `Bspc/L3`, or from L2 hold `Spc/L3`"),
    (4, "Volume / scroll", "from L2 hold the right home-row `;` key (`MO4`)"),
    (5, "Game (default layer)", "`DF5` on layer 3 (top-left); `DF0` on Esc returns to base"),
    (6, "Game nav", "hold `MO6` on the right home-row outer key of layer 5"),
    (7, "RGB / system / boot", "`MO7` from layer 1, `TG7` from layer 2; `QK_BOOT` on Esc/Enter"),
]

BOARDS = [
    {
        "id": "lulu",
        "shape": "lulu",
        "sources": [
            "layouts/lulu/boardsource_lulu_20261129_smt.vil",
        ],
        "source_note": (
            "the live Vial export [`layouts/lulu/boardsource_lulu_20261129_smt.vil`]"
            "(../../../layouts/lulu/boardsource_lulu_20261129_smt.vil) "
            "(source of truth; the compiled `keymap.c` default can differ)"
        ),
        # layouts/ README uses a shorter relative link; patched per file below
        "readmes": [
            "keyboards/boardsource/lulu/README.md",
            "layouts/lulu/README.md",
        ],
        "layers": LAYERS_SHARED,
        "encoders": True,
        "oled": True,
    },
    {
        "id": "iris",
        "shape": "iris",
        "sources": [
            "layouts/iris/keebio_iris_rev6b_shawn_20261202.vil",
        ],
        "source_note": (
            "the Iris Vial export [`layouts/iris/keebio_iris_rev6b_shawn_20261202.vil`]"
            "(../../../layouts/iris/keebio_iris_rev6b_shawn_20261202.vil), "
            "which matches `keymaps/shawn_lulu_vial/keymap_layers.inc` "
            "(generated from the live Lulu `.vil`, with the two extra outer thumbs dropped)"
        ),
        "readmes": [
            "keyboards/keebio/iris/README.md",
            "layouts/iris/README.md",
        ],
        "layers": LAYERS_SHARED,
        "encoders": False,
        "oled": False,
    },
]

# Relative link to the same .vil is shorter from layouts/*/README.md
SOURCE_NOTE_FOR_LAYOUTS = {
    "layouts/lulu/README.md": (
        "the live Vial export [`boardsource_lulu_20261129_smt.vil`]"
        "(boardsource_lulu_20261129_smt.vil) "
        "(source of truth; the compiled `keymap.c` default can differ)"
    ),
    "layouts/iris/README.md": (
        "the Iris Vial export [`keebio_iris_rev6b_shawn_20261202.vil`]"
        "(keebio_iris_rev6b_shawn_20261202.vil), "
        "which matches `keymaps/shawn_lulu_vial/keymap_layers.inc` "
        "(generated from the live Lulu `.vil`, with the two extra outer thumbs dropped)"
    ),
}


# ---------------------------------------------------------------------------
# Matrix order (matches scripts/iris-vil-to-keymap.py and the QMK LAYOUT macro)
# ---------------------------------------------------------------------------

def lulu_order():
    """58 keys: Iris 56 plus outer thumbs (4,1) and (9,1)."""
    cells = []
    for r in range(4):
        cells += [(r, c) for c in range(6)]
        if r == 3:
            cells += [(4, 5), (9, 5)]  # inner Esc / Enter
        cells += [(r + 5, c) for c in range(5, -1, -1)]
    cells += [(4, 1), (4, 2), (4, 3), (4, 4), (9, 4), (9, 3), (9, 2), (9, 1)]
    assert len(cells) == 58 and len(set(cells)) == 58
    return cells


def iris_order():
    """56 keys: same matrix as Lulu minus the two extra outer thumbs."""
    cells = []
    for r in range(4):
        cells += [(r, c) for c in range(6)]
        if r == 3:
            cells += [(4, 5), (9, 5)]
        cells += [(r + 5, c) for c in range(5, -1, -1)]
    cells += [(4, 2), (4, 3), (4, 4), (9, 4), (9, 3), (9, 2)]
    assert len(cells) == 56 and len(set(cells)) == 56
    return cells


ORDER = {"lulu": lulu_order, "iris": iris_order}
NKEYS = {"lulu": 58, "iris": 56}
NTHUMBS_PER_SIDE = {"lulu": 4, "iris": 3}


# ---------------------------------------------------------------------------
# Keycode → short legend
# ---------------------------------------------------------------------------

PLAIN = {
    "KC_NO": "·",
    "XXXXXXX": "·",
    "KC_TRANSPARENT": "▽",
    "KC_TRNS": "▽",
    "_______": "▽",
    "KC_MINS": "-",
    "KC_MINUS": "-",
    "KC_EQL": "=",
    "KC_EQUAL": "=",
    "KC_TAB": "Tab",
    "KC_SPC": "Spc",
    "KC_SPACE": "Spc",
    "KC_BSPC": "Bspc",
    "KC_BSPACE": "Bspc",
    "KC_BACKSPACE": "Bspc",
    "KC_ENT": "Enter",
    "KC_ENTER": "Enter",
    "KC_ESC": "Esc",
    "KC_ESCAPE": "Esc",
    "KC_DEL": "Del",
    "KC_DELETE": "Del",
    "KC_HOME": "Home",
    "KC_END": "End",
    "KC_PGUP": "PgUp",
    "KC_PGDN": "PgDn",
    "KC_PGDOWN": "PgDn",
    "KC_LEFT": "Left",
    "KC_RGHT": "Rght",
    "KC_RIGHT": "Rght",
    "KC_UP": "Up",
    "KC_DOWN": "Down",
    "KC_LCTL": "LCtl",
    "KC_LCTRL": "LCtl",
    "KC_RCTL": "RCtl",
    "KC_RCTRL": "RCtl",
    "KC_LSFT": "LSft",
    "KC_LSHIFT": "LSft",
    "KC_RSFT": "RSft",
    "KC_RSHIFT": "RSft",
    "KC_LALT": "LAlt",
    "KC_RALT": "RAlt",
    "KC_LGUI": "LGUI",
    "KC_RGUI": "RGUI",
    "KC_LBRC": "[",
    "KC_LBRACKET": "[",
    "KC_RBRC": "]",
    "KC_RBRACKET": "]",
    "KC_LCBR": "{",
    "KC_RCBR": "}",
    "KC_LPRN": "(",
    "KC_RPRN": ")",
    "KC_LT": "<",
    "KC_GT": ">",
    "KC_COMM": ",",
    "KC_COMMA": ",",
    "KC_DOT": ".",
    "KC_SLSH": "/",
    "KC_SLASH": "/",
    "KC_BSLS": "\\",
    "KC_BSLASH": "\\",
    "KC_QUOT": "'",
    "KC_QUOTE": "'",
    "KC_SCLN": ";",
    "KC_SCOLON": ";",
    "KC_GRV": "`",
    "KC_GRAVE": "`",
    "KC_TILD": "~",
    "KC_EXLM": "!",
    "KC_AT": "@",
    "KC_HASH": "#",
    "KC_DLR": "$",
    "KC_PERC": "%",
    "KC_CIRC": "^",
    "KC_AMPR": "&",
    "KC_ASTR": "*",
    "KC_PPLS": "P+",
    "KC_KP_PLUS": "P+",
    "KC_PMNS": "P-",
    "KC_KP_MINUS": "P-",
    "KC_PAST": "P*",
    "KC_KP_ASTERISK": "P*",
    "KC_PSLS": "P/",
    "KC_KP_SLASH": "P/",
    "KC_PEQL": "P=",
    "KC_KP_EQUAL": "P=",
    "KC_PDOT": "P.",
    "KC_KP_DOT": "P.",
    "KC_PSCR": "PScr",
    "KC_PSCREEN": "PScr",
    "KC_NUM": "Num",
    "KC_NUM_LOCK": "Num",
    "KC_MUTE": "Mute",
    "KC_VOLD": "Vol-",
    "KC_VOLU": "Vol+",
    "KC_LSCR": "LSCR",  # KC_LOCKING_SCROLL_LOCK
    "KC_SCRL": "ScrLk",
    "KC_SLCK": "ScrLk",
    "KC_SCROLLLOCK": "ScrLk",
    "QK_BOOT": "BOOT",
    "RESET": "BOOT",
    "QK_RBT": "Reboot",
    "MTRX": "MTRX",
    "USER00": "MTRX",
    "QK_KB_0": "MTRX",
    "RM_TOGG": "RGB",
    "RGB_TOG": "RGB",
    "RM_PREV": "RGB←",
    "RGB_RMOD": "RGB←",
    "RM_NEXT": "RGB→",
    "RGB_MOD": "RGB→",
    "RM_HUEU": "Hue+",
    "RGB_HUI": "Hue+",
    "RM_HUED": "Hue-",
    "RGB_HUD": "Hue-",
    "RM_SATU": "Sat+",
    "RGB_SAI": "Sat+",
    "RM_SATD": "Sat-",
    "RGB_SAD": "Sat-",
    "RM_VALU": "Val+",
    "RGB_VAI": "Val+",
    "RM_VALD": "Val-",
    "RGB_VAD": "Val-",
    "RM_SPDU": "Spd+",
    "RGB_SPI": "Spd+",
    "RM_SPDD": "Spd-",
    "RGB_SPD": "Spd-",
    "MS_WHLL": "WhL",
    "KC_WH_L": "WhL",
    "MS_WHLR": "WhR",
    "KC_WH_R": "WhR",
    "MS_WHLU": "WhU",
    "KC_WH_U": "WhU",
    "MS_WHLD": "WhD",
    "KC_WH_D": "WhD",
    "MS_LEFT": "MsL",
    "KC_MS_L": "MsL",
    "MS_RGHT": "MsR",
    "KC_MS_R": "MsR",
    "MS_UP": "MsU",
    "KC_MS_U": "MsU",
    "MS_DOWN": "MsD",
    "KC_MS_D": "MsD",
    "MS_BTN1": "Btn1",
    "KC_BTN1": "Btn1",
    "MS_BTN2": "Btn2",
    "KC_BTN2": "Btn2",
    "MS_BTN3": "Btn3",
    "KC_BTN3": "Btn3",
    "MS_ACL0": "Acl0",
    "KC_ACL0": "Acl0",
    "MS_ACL1": "Acl1",
    "KC_ACL1": "Acl1",
    "MS_ACL2": "Acl2",
    "KC_ACL2": "Acl2",
    "NK_ON": "NKOn",
    "NK_OFF": "NKOff",
    "NK_TOGG": "NKRO",
    "GU_ON": "GUIOn",
    "GU_OFF": "GUIOff",
    "AG_SWAP": "AGSwp",
    "AG_NORM": "AGNrm",
    "AG_LSWP": "AGLSw",
    "AG_LNRM": "AGLNm",
    "AG_RSWP": "AGRSw",
    "AG_RNRM": "AGRNm",
    "CG_SWAP": "CGSwp",
    "CG_NORM": "CGNrm",
    "CG_LSWP": "CGLSw",
    "CG_LNRM": "CGLNm",
    "CG_RSWP": "CGRSw",
    "CG_RNRM": "CGRNm",
    "EE_CLR": "EEClr",
    "QK_CLEAR_EEPROM": "EEClr",
}

# Letters, digits, and F-keys
for _ch in "ABCDEFGHIJKLMNOPQRSTUVWXYZ":
    PLAIN[f"KC_{_ch}"] = _ch
for _n in range(10):
    PLAIN[f"KC_{_n}"] = str(_n)
    PLAIN[f"KC_P{_n}"] = f"P{_n}"
    PLAIN[f"KC_KP_{_n}"] = f"P{_n}"
for _n in range(1, 25):
    PLAIN[f"KC_F{_n}"] = f"F{_n}"

# Shifted character produced by LSFT(kc)
SHIFT_CHAR = {
    "KC_1": "!",
    "KC_2": "@",
    "KC_3": "#",
    "KC_4": "$",
    "KC_5": "%",
    "KC_6": "^",
    "KC_7": "&",
    "KC_8": "*",
    "KC_9": "(",
    "KC_0": ")",
    "KC_MINS": "_",
    "KC_MINUS": "_",
    "KC_EQL": "+",
    "KC_EQUAL": "+",
    "KC_LBRC": "{",
    "KC_LBRACKET": "{",
    "KC_RBRC": "}",
    "KC_RBRACKET": "}",
    "KC_BSLS": "|",
    "KC_BSLASH": "|",
    "KC_SCLN": ":",
    "KC_SCOLON": ":",
    "KC_QUOT": "\"",
    "KC_QUOTE": "\"",
    "KC_GRV": "~",
    "KC_GRAVE": "~",
    "KC_COMM": "<",
    "KC_COMMA": "<",
    "KC_DOT": ">",
    "KC_SLSH": "?",
    "KC_SLASH": "?",
    "KC_TAB": "STab",
}

MOD_TAP = {
    "LGUI_T": "GUI",
    "RGUI_T": "GUI",
    "LCTL_T": "Ctl",
    "RCTL_T": "Ctl",
    "LSFT_T": "Sft",
    "RSFT_T": "Sft",
    "LALT_T": "Alt",
    "RALT_T": "Alt",
    "LGUI_T": "GUI",
}

FN_CALL = re.compile(r"^([A-Z][A-Z0-9_]*)\((.*)\)$", re.S)


def _split_args(inner: str) -> list[str]:
    """Split a comma-separated argument list, respecting parentheses."""
    args, buf, depth = [], [], 0
    for ch in inner:
        if ch == "(":
            depth += 1
            buf.append(ch)
        elif ch == ")":
            depth -= 1
            buf.append(ch)
        elif ch == "," and depth == 0:
            args.append("".join(buf).strip())
            buf = []
        else:
            buf.append(ch)
    if buf or args:
        args.append("".join(buf).strip())
    return [a for a in args if a]


def legend(code) -> str:
    """Turn a QMK / Vial keycode into a short keycap label."""
    if code is None or code == -1:
        return "·"
    if isinstance(code, int):
        # Raw Vial integers are unusual in these .vil files (they use strings).
        return f"?{code}" if code else "·"
    s = str(code).strip().rstrip(",")
    if not s:
        return "·"
    if s in PLAIN:
        return PLAIN[s]

    m = FN_CALL.match(s)
    if not m:
        # Unknown bare token: strip a KC_ prefix and keep it short
        return s[3:] if s.startswith("KC_") and len(s) <= 10 else s[:8]

    fn, inner = m.group(1), m.group(2).strip()

    # Vial-style LTn(kc) is LT(n, kc)
    m_lt = re.fullmatch(r"LT(\d+)", fn)
    if m_lt:
        tap = legend(inner)
        return f"{tap}/L{m_lt.group(1)}"
    if fn == "LT":
        args = _split_args(inner)
        if len(args) == 2:
            return f"{legend(args[1])}/L{args[0]}"
    if fn in ("MO", "TG", "TO", "OSL", "DF"):
        return f"{fn}{inner.strip()}"
    if fn == "TT":
        return f"TT{inner.strip()}"
    if fn in MOD_TAP:
        return f"{MOD_TAP[fn]}/{legend(inner)}"
    if fn in ("LSFT", "S"):
        if inner in SHIFT_CHAR:
            return SHIFT_CHAR[inner]
        return f"S/{legend(inner)}"
    if fn in ("RSFT",):
        if inner in SHIFT_CHAR:
            return SHIFT_CHAR[inner]
        return f"S/{legend(inner)}"
    if fn in ("LCTL", "RCTL", "C"):
        return f"^{legend(inner)}"
    if fn in ("LALT", "RALT", "A"):
        return f"A/{legend(inner)}"
    if fn in ("LGUI", "RGUI", "G"):
        return f"G/{legend(inner)}"
    if fn in ("LCTL",):
        return f"^{legend(inner)}"
    # MT(mod, kc)
    if fn == "MT":
        args = _split_args(inner)
        if len(args) == 2:
            return f"{legend(args[1])}/M"
    # Chained wrappers
    return f"{fn[:4]}/{legend(inner)}"


# ---------------------------------------------------------------------------
# Parsers
# ---------------------------------------------------------------------------

def parse_vil(path: Path, shape: str) -> tuple[list[list[str]], list | None]:
    data = json.loads(path.read_text())
    if "layout" not in data:
        raise ValueError(f"{path} has no 'layout' (is this a vial.json definition?)")
    cells = ORDER[shape]()
    layers = []
    for layer in data["layout"]:
        keys = []
        for r, c in cells:
            raw = layer[r][c]
            keys.append("·" if raw == -1 else legend(raw))
        layers.append(keys)
    enc = data.get("encoder_layout")
    return layers, enc


def _c_layout_bodies(text: str) -> list[str]:
    """Return the inside of every LAYOUT(...) call, respecting parens and strings."""
    bodies = []
    i = 0
    needle = "LAYOUT("
    while True:
        j = text.find(needle, i)
        if j < 0:
            break
        k = j + len(needle)
        depth = 1
        buf = []
        while k < len(text):
            ch = text[k]
            if ch == "(":
                depth += 1
                buf.append(ch)
            elif ch == ")":
                depth -= 1
                if depth == 0:
                    break
                buf.append(ch)
            else:
                buf.append(ch)
            k += 1
        else:
            raise ValueError("unbalanced LAYOUT( in keymap source")
        bodies.append("".join(buf))
        i = k + 1
    return bodies


def _c_tokens(body: str) -> list[str]:
    """Split a LAYOUT body into keycode tokens (comments stripped, parens kept)."""
    # Strip // and /* */ comments
    body = re.sub(r"/\*.*?\*/", " ", body, flags=re.S)
    cleaned = []
    for line in body.splitlines():
        cleaned.append(re.sub(r"//.*", "", line))
    body = "\n".join(cleaned)
    return _split_args(body)


def parse_keymap_c(path: Path, shape: str) -> list[list[str]]:
    text = path.read_text()
    expect = NKEYS[shape]
    layers = []
    for body in _c_layout_bodies(text):
        toks = _c_tokens(body)
        if len(toks) != expect:
            raise ValueError(
                f"{path} LAYOUT has {len(toks)} keys, expected {expect} for shape {shape}"
            )
        layers.append([legend(t) for t in toks])
    if not layers:
        raise ValueError(f"{path} contains no LAYOUT(...) macros")
    return layers


def parse_keymap_json(path: Path, shape: str) -> list[list[str]]:
    data = json.loads(path.read_text())
    layers_in = data.get("layers")
    if not layers_in:
        raise ValueError(f"{path} has no 'layers'")
    expect = NKEYS[shape]
    layers = []
    for layer in layers_in:
        if len(layer) != expect:
            raise ValueError(
                f"{path} layer has {len(layer)} keys, expected {expect} for shape {shape}"
            )
        layers.append([legend(t) for t in layer])
    return layers


_ZMK_BIND = re.compile(
    r"bindings\s*=\s*<([^>]+)>",
    re.S,
)


def parse_zmk_keymap(path: Path, shape: str) -> list[list[str]]:
    """Best-effort parser for ZMK ``bindings = < &kp Q ... >`` blocks."""
    text = path.read_text()
    expect = NKEYS[shape]
    layers = []
    for m in _ZMK_BIND.finditer(text):
        toks = m.group(1).split()
        # Drop leading & behaviour names glued to keycodes: &kp, &mo, &lt, &trans, &none
        labels = []
        i = 0
        while i < len(toks):
            t = toks[i]
            if t in ("&trans", "&none"):
                labels.append("▽" if t == "&trans" else "·")
                i += 1
            elif t == "&kp" and i + 1 < len(toks):
                labels.append(_zmk_key(toks[i + 1]))
                i += 2
            elif t in ("&mo", "&to", "&tog", "&sl") and i + 1 < len(toks):
                fn = {"&mo": "MO", "&to": "TO", "&tog": "TG", "&sl": "OSL"}[t]
                labels.append(f"{fn}{toks[i + 1]}")
                i += 2
            elif t == "&lt" and i + 2 < len(toks):
                labels.append(f"{_zmk_key(toks[i + 2])}/L{toks[i + 1]}")
                i += 3
            elif t.startswith("&"):
                labels.append(t[1:][:8])
                i += 1
            else:
                labels.append(_zmk_key(t))
                i += 1
        if len(labels) != expect:
            raise ValueError(
                f"{path} bindings block has {len(labels)} keys, expected {expect}"
            )
        layers.append(labels)
    if not layers:
        raise ValueError(f"{path} contains no ZMK bindings blocks")
    return layers


def _zmk_key(tok: str) -> str:
    # N1..N0, F1, COMMA, etc. Map a few; otherwise use the token.
    z = {
        "MINUS": "-",
        "EQUAL": "=",
        "BSPC": "Bspc",
        "BKSP": "Bspc",
        "RET": "Enter",
        "ENTER": "Enter",
        "ESC": "Esc",
        "SPACE": "Spc",
        "TAB": "Tab",
        "COMMA": ",",
        "DOT": ".",
        "SLASH": "/",
        "BSLH": "\\",
        "SEMI": ";",
        "SQT": "'",
        "GRAVE": "`",
        "LBKT": "[",
        "RBKT": "]",
        "LPAR": "(",
        "RPAR": ")",
        "LCTRL": "LCtl",
        "RCTRL": "RCtl",
        "LSHFT": "LSft",
        "RSHFT": "RSft",
        "LALT": "LAlt",
        "RALT": "RAlt",
        "LGUI": "LGUI",
        "RGUI": "RGUI",
    }
    if tok in z:
        return z[tok]
    if re.fullmatch(r"N\d", tok):
        return tok[1]  # N1 -> 1, N0 -> 0
    return tok


def load_layers(board: dict) -> tuple[list[list[str]], Path, list | None]:
    shape = board["shape"]
    last_err = None
    for rel in board["sources"]:
        path = ROOT / rel
        if not path.exists():
            last_err = FileNotFoundError(rel)
            continue
        suffix = path.suffix.lower()
        enc = None
        if suffix == ".vil":
            layers, enc = parse_vil(path, shape)
        elif suffix == ".json":
            # keymap.json vs vial.json: vial.json has matrix/layouts, no layers
            data = json.loads(path.read_text())
            if "layers" in data:
                layers = parse_keymap_json(path, shape)
            elif "layout" in data:
                layers, enc = parse_vil(path, shape)
            else:
                raise ValueError(f"{path} looks like a keyboard definition, not a keymap")
        elif suffix == ".keymap":
            layers = parse_zmk_keymap(path, shape)
        else:
            layers = parse_keymap_c(path, shape)
        expect = NKEYS[shape]
        for i, layer in enumerate(layers):
            if len(layer) != expect:
                raise ValueError(f"{path} layer {i} has {len(layer)} keys, expected {expect}")
        return layers, path, enc
    raise last_err or FileNotFoundError(board["sources"])


# ---------------------------------------------------------------------------
# ASCII board drawing
# ---------------------------------------------------------------------------

def _seg(n: int, w: int, left: str, mid: str, right: str) -> str:
    unit = "─" * w
    return left + mid.join([unit] * n) + right


def _keys(labels: list[str], w: int) -> str:
    return "│" + "│".join(s.center(w) for s in labels) + "│"


GAP = "    "  # between halves; keep short so GitHub code blocks stay readable


def _gap() -> str:
    return GAP


def draw_layer(labels: list[str], shape: str, width: int) -> str:
    """Draw one layer. `labels` is in LAYOUT order."""
    n_thumb = NTHUMBS_PER_SIDE[shape]
    # Indices: three 12-key rows, then 14-key row (6 + inner + inner + 6), then thumbs
    r0, r1, r2 = labels[0:12], labels[12:24], labels[24:36]
    r3 = labels[36:50]  # 14
    thumbs = labels[50:]
    assert len(thumbs) == n_thumb * 2

    def top(n):
        return _seg(n, width, "┌", "┬", "┐")

    def mid(n):
        return _seg(n, width, "├", "┼", "┤")

    def bot(n):
        return _seg(n, width, "└", "┴", "┘")

    def split_row(twelve):
        return twelve[:6], twelve[6:]

    lines = []
    # Rows 0–2: 6 + 6
    for i, row in enumerate((r0, r1, r2)):
        L, R = split_row(row)
        g = _gap()
        if i == 0:
            lines.append(top(6) + g + top(6))
        else:
            lines.append(mid(6) + g + mid(6))
        lines.append(_keys(L, width) + g + _keys(R, width))

    # Row 3: 7 + 7 (inner Esc/Enter included)
    L3, R3 = r3[:7], r3[7:]
    g = _gap()
    # Widen from 6 to 7: attach one more cell towards the center
    # left: 6-col mid becomes 7-col mid by adding ┬───┐ on the right of left half
    # Easier to just draw a 7-col mid independently, connected to the 6-col above
    # on the first 6 cells. The 7th cell is new, so:
    #   ├─┼─┤     becomes  ├─┼─┼─┐   (the old right wall is replaced by ┼ and a new ┐)
    left_join = _seg(6, width, "├", "┼", "┼") + ("─" * width) + "┐"
    right_join = "┌" + ("─" * width) + _seg(6, width, "┼", "┼", "┤")
    lines.append(left_join + g + right_join)
    lines.append(_keys(L3, width) + g + _keys(R3, width))

    # Close the bottoms of the 7-key rows, then draw thumbs indented toward center.
    # Left bottom: first (7 - n_thumb) cells close, then a tee into the thumb row.
    # For iris (3 thumbs): close 4 cells of the 7, tee into 3 thumbs (under V, B, Esc).
    # For lulu (4 thumbs): close 3 cells, tee into 4 thumbs (under C, V, B, Esc).
    close_n = 7 - n_thumb
    # left bottom: └─┴─┘ for close_n, then ┴─┴─┤ waiting? Actually the thumb row
    # sits *below*, so we close the unused left keys and keep the thumb columns open
    # downward:
    #   └─┴─┴─┬─┬─┬─┤     then thumbs under the ┬s  (if thumbs attach at the bottom
    # of row 3). Cleaner and more readable: fully close row 3, then a separate
    # thumb cluster indented underneath — this matches how most firmware READMEs
    # draw Iris/Lily58 boards and avoids ambiguous joins.
    lines.append(bot(7) + g + bot(7))

    cell_w = width + 1  # key body plus the wall to its right
    # A full n-key row is n*cell_w + 1 (the leftmost wall).
    # Indent so the innermost thumb sits under the inner Esc/Enter column:
    # left half is 7 cells; skip `close_n` cells.
    indent = close_n * cell_w
    tL, tR = thumbs[:n_thumb], thumbs[n_thumb:]
    # Right thumbs start at the right half's first cell (Enter).
    right_start = 7 * cell_w + 1 + len(g)

    def place(left_box: str, right_box: str) -> str:
        line = [" "] * (right_start + len(right_box))
        for i, ch in enumerate(left_box):
            line[indent + i] = ch
        for i, ch in enumerate(right_box):
            pos = right_start + i
            if pos >= len(line):
                line.extend([" "] * (pos - len(line) + 1))
            line[pos] = ch
        return "".join(line).rstrip()

    lines.append(place(top(n_thumb), top(n_thumb)))
    lines.append(place(_keys(tL, width), _keys(tR, width)))
    lines.append(place(bot(n_thumb), bot(n_thumb)))
    return "\n".join(lines)


def cell_width(all_layers: list[list[str]]) -> int:
    longest = max(len(s) for layer in all_layers for s in layer)
    # Odd widths center most labels a little more nicely; keep GitHub-friendly.
    w = max(5, min(9, longest))
    if w % 2 == 0:
        w += 1
    return w


def format_encoders(enc, layers_labels: list[tuple[int, str, str]]) -> str | None:
    if not enc:
        return None
    lines = []
    for i, layer_enc in enumerate(enc):
        # layer_enc: list of [ccw, cw] per encoder
        parts = []
        nontrivial = False
        for ei, pair in enumerate(layer_enc):
            a, b = (pair + ["▽", "▽"])[:2]
            la, lb = legend(a), legend(b)
            if la not in {"▽", "·"} or lb not in {"▽", "·"}:
                nontrivial = True
            which = "Left" if ei == 0 else "Right" if ei == 1 else f"Enc{ei}"
            parts.append(f"{which} {la}/{lb}")
        if nontrivial:
            name = layers_labels[i][1] if i < len(layers_labels) else f"layer {i}"
            lines.append(f"- Layer {i} ({name}): " + " · ".join(parts))
    if not lines:
        return None
    return (
        "Encoder map in the Vial layout (the firmware enables the encoder map; "
        "this does not by itself confirm a physical encoder is fitted):\n"
        + "\n".join(lines)
    )


# ---------------------------------------------------------------------------
# Markdown assembly / README insertion
# ---------------------------------------------------------------------------

LEGEND_BLURB = (
    "Legend: `▽` falls through to a lower layer; `·` is no key (blocked or absent). "
    "`Spc/L1` is tap Space, hold layer 1; `GUI/` plus a character is a mod-tap "
    "(hold GUI, tap that character). "
    "`MO7` / `TG7` / `DF5` are momentary, toggle, and default-layer switch; "
    "`^C` is Ctrl+C; `BOOT` is `QK_BOOT`; `MTRX` resets RGB to Matrix green rain; "
    "`LSCR` is locking Scroll Lock."
)


def layer_markdown(
    board: dict,
    layers: list[list[str]],
    source_path: Path,
    enc,
    source_note: str,
    width: int,
) -> str:
    shape = board["shape"]
    oled = board.get("oled", False)
    lines = [
        "## Layer diagrams",
        "",
        f"Generated from {source_note} by [`scripts/gen-layer-diagrams.py`](../../../scripts/gen-layer-diagrams.py). "
        "Do not hand-edit this section; change the source and re-run:",
        "",
        "```bash",
        "python3 scripts/gen-layer-diagrams.py",
        "```",
        "",
        LEGEND_BLURB,
        "",
    ]
    # layouts/* READMEs need a shorter script link
    meta_layers = board["layers"]
    # If the source has more/fewer layers than the table, still draw them all.
    for i, labels in enumerate(layers):
        if i < len(meta_layers):
            num, title, reach = meta_layers[i]
            heading = f"### Layer {num} — {title}"
            reach_line = f"How to reach it: {reach}."
        else:
            heading = f"### Layer {i}"
            reach_line = ""
        lines.append(heading)
        lines.append("")
        if reach_line:
            lines.append(reach_line)
            lines.append("")
        lines.append("```text")
        lines.append(draw_layer(labels, shape, width))
        lines.append("```")
        lines.append("")
        if i == 0 and board.get("oled"):
            lines.append(
                "Each half has an I2C SSD1306 OLED (rotated 270° on this build); "
                "the screens sit in the gap between the halves and are not drawn here."
            )
            lines.append("")
    enc_md = format_encoders(enc, meta_layers) if board.get("encoders") else None
    if enc_md:
        lines.append("### Encoders")
        lines.append("")
        lines.append(enc_md)
        lines.append("")
    return "\n".join(lines).rstrip() + "\n"


def adjust_links_for_readme(md: str, readme: Path) -> str:
    """Fix relative links depending on whether the README sits under keyboards/ or layouts/."""
    rel = readme.resolve().relative_to(ROOT).as_posix()
    if rel.startswith("layouts/"):
        md = md.replace(
            "](../../../scripts/gen-layer-diagrams.py)",
            "](../../scripts/gen-layer-diagrams.py)",
        )
    return md


def insert_into_readme(path: Path, block: str) -> bool:
    text = path.read_text()
    if START not in text or END not in text:
        raise ValueError(f"{path} is missing {START} / {END} markers")
    if text.count(START) != 1 or text.count(END) != 1:
        raise ValueError(f"{path} has duplicated layer markers")
    pre, rest = text.split(START, 1)
    _, post = rest.split(END, 1)
    new = pre + START + "\n\n" + block.rstrip() + "\n\n" + END + post
    if new != text:
        path.write_text(new)
        return True
    return False


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n", 1)[0])
    ap.add_argument("--stdout", action="store_true", help="print Markdown instead of editing READMEs")
    ap.add_argument("--check", action="store_true", help="parse sources and draw, but write nothing")
    args = ap.parse_args(argv)

    any_change = False
    for board in BOARDS:
        layers, src, enc = load_layers(board)
        width = cell_width(layers)
        # sanity: print a short summary
        print(
            f"{board['id']}: {len(layers)} layers × {len(layers[0])} keys "
            f"from {src.relative_to(ROOT)} (cell width {width})",
            file=sys.stderr,
        )
        if args.stdout or args.check:
            note = board["source_note"]
            md = layer_markdown(board, layers, src, enc, note, width)
            if args.stdout:
                print(f"\n<!-- board:{board['id']} -->\n")
                print(md)
            continue
        for rel in board["readmes"]:
            path = ROOT / rel
            note = SOURCE_NOTE_FOR_LAYOUTS.get(rel, board["source_note"])
            md = layer_markdown(board, layers, src, enc, note, width)
            md = adjust_links_for_readme(md, path)
            changed = insert_into_readme(path, md)
            print(f"  {'updated' if changed else 'unchanged'}: {rel}", file=sys.stderr)
            any_change = any_change or changed
    return 0


if __name__ == "__main__":
    sys.exit(main())
