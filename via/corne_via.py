"""Read / write the Corne keymap over the VIA raw-HID protocol (no flashing).

usage:
  python corne_via.py backup  <file.json>   save current keymap (raw keycodes)
  python corne_via.py restore <file.json>   write a backup back to the keyboard
  python corne_via.py apply                 write the cardoc layout defined below
  python corne_via.py show                  print the current keymap
"""
import json, sys
import hid

VID, PID, ROWS, COLS = 0x4653, 0x0001, 8, 6

# ---- QMK keycodes (v2 encoding, as used by VIA protocol 12) -------------------
K = {"___": 0x00, "_______": 0x01}
for i, c in enumerate("ABCDEFGHIJKLMNOPQRSTUVWXYZ"): K[c] = 0x04 + i
for i, c in enumerate("1234567890"): K[c] = 0x1E + i
K.update(ENT=0x28, ESC=0x29, BSPC=0x2A, TAB=0x2B, SPC=0x2C, MINS=0x2D, EQL=0x2E, LBRC=0x2F,
         RBRC=0x30, BSLS=0x31, SCLN=0x33, QUOT=0x34, GRV=0x35, COMM=0x36, DOT=0x37, SLSH=0x38,
         CAPS=0x39, HOME=0x4A, PGUP=0x4B, DEL=0x4C, END=0x4D, PGDN=0x4E, RGHT=0x4F, LEFT=0x50,
         DOWN=0x51, UP=0x52, MUTE=0xA8, VOLU=0xA9, VOLD=0xAA, MNXT=0xAB, MPRV=0xAC, MPLY=0xAE,
         BRIU=0xBD, BRID=0xBE, LCTL=0xE0, LSFT=0xE1, LALT=0xE2, LGUI=0xE3, RSFT=0xE5,
         RGB_TOG=0x7820, RGB_MOD=0x7821, RGB_RMOD=0x7822, RGB_HUI=0x7823, RGB_HUD=0x7824,
         RGB_SAI=0x7825, RGB_SAD=0x7826, RGB_VAI=0x7827, RGB_VAD=0x7828, RGB_SPI=0x7829,
         RGB_SPD=0x782A, BOOT=0x7C00)
for i in range(12): K[f"F{i+1}"] = 0x3A + i
for i in range(6):  K[f"F{i+13}"] = 0x68 + i
CTL, SFT, ALT, GUI = 1, 2, 4, 8
S   = lambda k: (SFT << 8) | K[k]                     # shifted key
MT  = lambda mods, k: 0x2000 | (mods << 8) | K[k]     # mod-tap
LT  = lambda layer, k: 0x4000 | (layer << 8) | K[k]   # layer-tap
MO  = lambda layer: 0x5220 | layer
BASE, NUM, FN, ADJ = 0, 1, 2, 3

CTL_ESC = MT(CTL, "ESC")
HYP_LNG = MT(CTL | SFT | ALT | GUI, "F18")   # tap: F18 (bind to "next input source" in macOS), hold: Hyper
NUM_BSP = LT(NUM, "BSPC")
OPT_ENT = MT(ALT, "ENT")
FN_DEL  = LT(FN, "DEL")
LANG    = ((CTL | ALT) << 8) | K["SPC"]          # Ctrl+Opt+Space

# Each layer: 3 rows of 12 keys as seen on the board (left->right), then 6 thumbs (left->right).
LAYERS = [
    # BASE
    [["TAB", "Q", "W", "E", "R", "T",          "Y", "U", "I", "O", "P", "BSLS"],
     [CTL_ESC, "A", "S", "D", "F", "G",        "H", "J", "K", "L", "SCLN", "QUOT"],
     ["LSFT", "Z", "X", "C", "V", "B",         "N", "M", "COMM", "DOT", "SLSH", "RSFT"],
     [HYP_LNG, NUM_BSP, "LGUI",                OPT_ENT, "SPC", FN_DEL]],
    # NUM  (hold Backspace)
    [["GRV", "1", "2", "3", "4", "5",          "6", "7", "8", "9", "0", "MINS"],
     ["_______", S("1"), S("2"), S("3"), S("4"), S("5"),  S("6"), S("7"), S("8"), S("9"), S("0"), "_______"],
     ["_______", "EQL", "___", "LEFT", "RGHT", "___",     "___", "UP", "DOWN", "LBRC", "RBRC", "_______"],
     ["_______", "_______", "_______",         "_______", "_______", MO(ADJ)]],
    # FN  (hold Del)
    [["_______", "___", "___", "UP", "___", "___",        "___", "___", "PGUP", "___", "___", "___"],
     ["_______", "LALT", "LEFT", "DOWN", "RGHT", "___",   "___", "HOME", "PGDN", "END", "___", "___"],
     ["_______", "___", "___", "___", "___", "___",       "___", "VOLD", "MUTE", "VOLU", "___", "___"],
     [LANG, MO(ADJ), "_______",                "_______", "_______", "_______"]],
    # ADJUST  (hold Backspace + Del)
    [["F12", "F1", "F2", "F3", "F4", "F5",     "F6", "F7", "F8", "F9", "F10", "F11"],
     ["RGB_TOG", "RGB_HUI", "RGB_SAI", "RGB_VAI", "RGB_SPI", "RGB_MOD",  "BRIU", "MPRV", "MPLY", "MNXT", "___", "___"],
     ["CAPS", "RGB_HUD", "RGB_SAD", "RGB_VAD", "RGB_SPD", "RGB_RMOD",    "BRID", "___", "___", "___", "___", "BOOT"],
     ["_______", "_______", "_______",         "_______", "_______", "_______"]],
]

def code(k): return k if isinstance(k, int) else K[k]

def to_matrix(layer):
    """Visual layout -> crkbd rev1 matrix. Right half rows 4-7, its col 0 is the outermost key."""
    m = [[0] * COLS for _ in range(ROWS)]
    for r in range(3):
        for i, k in enumerate(layer[r][:6]): m[r][i] = code(k)
        for i, k in enumerate(layer[r][6:]): m[r + 4][5 - i] = code(k)
    for i, k in enumerate(layer[3][:3]): m[3][3 + i] = code(k)
    for i, k in enumerate(layer[3][3:]): m[7][5 - i] = code(k)
    return m

# ---- VIA raw HID --------------------------------------------------------------
def open_dev():
    d = next(d for d in hid.enumerate(VID, PID) if d["usage_page"] == 0xFF60 and d["usage"] == 0x61)
    h = hid.device(); h.open_path(d["path"]); return h

def cmd(h, *b):
    h.write(bytes([0]) + bytes(b) + bytes(32 - len(b)))
    r = h.read(32, 1000)
    if not r or r[0] == 0xFF: raise RuntimeError(f"command {b[:4]} failed: {r[:4]}")
    return r

def read_all(h):
    layers = cmd(h, 0x11)[1]
    out = []
    for l in range(layers):
        out.append([[ (lambda r: r[4] << 8 | r[5])(cmd(h, 0x04, l, r, c)) for c in range(COLS)] for r in range(ROWS)])
    return out

def write_all(h, data):
    for l, m in enumerate(data):
        for r in range(ROWS):
            for c in range(COLS):
                kc = m[r][c]
                cmd(h, 0x05, l, r, c, kc >> 8, kc & 0xFF)

def main():
    action = sys.argv[1] if len(sys.argv) > 1 else "show"
    h = open_dev()
    try:
        if action == "backup":
            json.dump(read_all(h), open(sys.argv[2], "w"))
            print("saved", sys.argv[2])
        elif action in ("restore", "apply"):
            data = json.load(open(sys.argv[2])) if action == "restore" else [to_matrix(l) for l in LAYERS]
            write_all(h, data)
            ok = read_all(h)[:len(data)] == data
            print("written and verified" if ok else "MISMATCH after write")
            sys.exit(0 if ok else 1)
        else:
            for l, m in enumerate(read_all(h)):
                print(f"--- layer {l}")
                for r in range(4):
                    print(" ".join(f"{x:04x}" for x in m[r]), " | ", " ".join(f"{x:04x}" for x in reversed(m[r + 4])))
    finally:
        h.close()

if __name__ == "__main__":
    main()
