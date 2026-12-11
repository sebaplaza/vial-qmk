"""Rewrite the LAYOUT() default layers of keymap.c from a Vial .vil file."""
import json, re, sys

vil, kbjson, keymap = sys.argv[1:4]
d = json.load(open(vil))
order = [tuple(k["matrix"]) for k in json.load(open(kbjson))["layouts"]["LAYOUT"]["layout"]]
names = ["_QWERTY", "_LOWER", "_RAISE", "_ADJUST", "_GAMER", "_GAMEFN"]

# Legacy Vial names -> current QMK names.
LEGACY = {
    "KC_LSHIFT": "KC_LSFT", "KC_RSHIFT": "KC_RSFT", "KC_BSPACE": "KC_BSPC", "KC_SCOLON": "KC_SCLN", "KC_LBRACKET": "KC_LBRC",
    "KC_RBRACKET": "KC_RBRC", "KC_BSLASH": "KC_BSLS", "KC_PGDOWN": "KC_PGDN", "KC_PSCREEN": "KC_PSCR",
    "KC_KP_ASTERISK": "KC_PAST", "KC_KP_SLASH": "KC_PSLS", "KC_KP_MINUS": "KC_PMNS", "KC_KP_PLUS": "KC_PPLS",
    "KC_KP_COMMA": "KC_PCMM", "KC_KP_0": "KC_P0", "KC_LCTRL": "KC_LCTL", "KC_ESCAPE": "KC_ESC",
    "KC_ENTER": "KC_ENT", "KC_SPACE": "KC_SPC", "KC_GRAVE": "KC_GRV", "KC_MINUS": "KC_MINS",
    "KC_EQUAL": "KC_EQL", "KC_QUOTE": "KC_QUOT", "KC_SLASH": "KC_SLSH", "KC_COMMA": "KC_COMM",
    "KC_DELETE": "KC_DEL", "KC_RIGHT": "KC_RGHT", "KC_TRNS": "_______", "KC_NO": "XXXXXXX",
}


def tap_dance_fallback(n, layer):
    # Vial tap dance config lives in EEPROM only; after an EEPROM reset TD(n) does nothing.
    # Use the most useful single action so the board still works with the defaults.
    td = d["tap_dance"][n]
    if td[2].startswith("TG("):
        return td[1] if layer == 0 else td[2]
    return td[0] if td[0] != "KC_NO" else td[1]


def conv(kc, layer):
    m = re.fullmatch(r"TD\((\d+)\)", kc)
    if m:
        kc = tap_dance_fallback(int(m.group(1)), layer)
    kc = re.sub(r"LT(\d+)\(", r"LT(\1, ", kc)
    return re.sub(r"KC_\w+", lambda t: LEGACY.get(t.group(0), t.group(0)), LEGACY.get(kc, kc))


src = open(keymap).read()
for i, name in enumerate(names):
    keys = ", ".join(conv(d["layout"][i][r][c], i) for r, c in order)
    # Each layer sits on one line in keymap.c, so replace the whole line.
    src, n = re.subn(rf"(?m)^(\s*)\[{name}\] = LAYOUT\(.*$", rf"\1[{name}] = LAYOUT({keys}),", src)
    assert n == 1, f"{name}: {n} matches"
open(keymap, "w").write(src)
print("ok")
