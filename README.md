# Corne keyboard setup

Setup and keymap for my Corne (crkbd rev1), adapted from my
[Kinesis keymap](https://github.com/cadusk/qmk_firmware/tree/cadusk/keyboards/kinesis/keymaps/cardoc)
so moving between the two keyboards is as painless as possible.

The keymap is applied **through VIA**, so the keyboard does not need to be flashed.

## The keyboard

| | |
|---|---|
| Board | foostan Corne / crkbd rev1, 3x6 + 3 thumb keys per side (42 keys) |
| Controller | Pro Micro (ATmega32u4), about 28 KB of flash |
| USB ID | VID `0x4653`, PID `0x0001` |
| Firmware | Gift firmware: QMK with VIA (protocol 12), 4 layers, **RGB Matrix** lighting |

## Files

| File | What it is |
|---|---|
| `corne-rgb-matrix.via_design.json` | VIA keyboard definition with the RGB Matrix lighting menu. **Load this into VIA** (see below). |
| `corne-rgb-matrix.via_layout.json` | VIA *Save* export of the **original gift keymap**, including its macros. It can be loaded back from VIA. |
| `via/corne_via.py` | Script that reads, writes, backs up and restores the keymap directly over USB (VIA protocol). The layout lives at the top of this file. |
| `via/gift-keymap-backup.json` | Raw backup of the original gift keymap, taken by the script. Used by `restore`. |
| `keymaps/cardoc/` | Optional QMK firmware version of the same layout. **Not flashed or compiled**; see [QMK firmware](#optional-qmk-firmware-version). |

## 1. Make VIA work (fixes "Receiving incorrect response for command")

VIA's official Corne definition declares the **RGB Light** lighting menu, but this keyboard's
firmware uses **RGB Matrix**. When VIA asks for RGB Light values (`CUSTOM_MENU_GET_VALUE`,
command `8 2 1`), the keyboard answers `255` ("unhandled"), and VIA reports
*Loading lighting/menu data failed*.

`corne-rgb-matrix.via_design.json` is the official definition with the menu changed to
`qmk_rgb_matrix`. To use it:

1. Open [usevia.app](https://usevia.app), go to **Settings** and turn on **Show Design tab**.
2. In the **Design** tab, click **Load Draft Definition** and pick `corne-rgb-matrix.via_design.json`.
3. Authorize / reconnect the Corne. The Lighting tab now shows RGB Matrix controls.

The draft definition is stored in that browser only. Load it again after clearing site
data or when using another browser or computer.

## 2. The layout

Everything that fits on 42 keys is where it was on the Kinesis. What doesn't fit (number row,
bottom row, F-keys) is one thumb-hold away, in the same columns as on the Kinesis.

### Base

```
,--------------------------------------.                ,--------------------------------------.
| Tab    |  Q  |  W  |  E  |  R  |  T  |                |  Y  |  U  |  I  |  O  |  P  |  \|    |
|--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
|Ctrl/Esc|  A  |  S  |  D  |  F  |  G  |                |  H  |  J  |  K  |  L  |  ;: |  '"    |
|--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
| Shift  |  Z  |  X  |  C  |  V  |  B  |                |  N  |  M  |  ,< |  .> |  /? | Shift  |
`--------------------------+-----+-----+-----.    ,-----+-----+-----+--------------------------'
                           |Hyper|BkSp | Cmd |    |Enter|Space| Del |
                           | /F18|/NUM |     |    |/Opt |     | /FN |
                           `-----------------'    `-----------------'
```

| Thumb key | Tap | Hold |
|---|---|---|
| Left outer | F18 → next input language ([needs a one-time macOS setting](#3-one-time-macos-setting)) | Hyper (Ctrl+Shift+Opt+Cmd), for Raycast |
| Left middle | Backspace (tap then hold to repeat) | NUM layer |
| Left inner | Cmd | Cmd |
| Right inner | Enter | Option |
| Right middle | Space | Space |
| Right outer | Delete | FN layer |

Ctrl/Esc on the left pinky works as on the Kinesis: tap for Esc, hold for Ctrl.

### NUM (hold Backspace)

The top row is the Kinesis number row and the bottom row is the Kinesis bottom row.
Shift+digit still gives the symbol, like on the Kinesis; the home row is a shortcut.

```
,--------------------------------------.                ,--------------------------------------.
|  `~    |  1  |  2  |  3  |  4  |  5  |                |  6  |  7  |  8  |  9  |  0  |  -_    |
|--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
|        |  !  |  @  |  #  |  $  |  %  |                |  ^  |  &  |  *  |  (  |  )  |        |
|--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
|        |  =+ |     | Left|Right|     |                |     |  Up |Down |  [{ |  ]} |        |
`--------------------------+-----+-----+-----.    ,-----+-----+-----+--------------------------'
                           |     |#####|     |    |     |     |ADJST|
                           `-----------------'    `-----------------'
```

### FN (hold Del)

Same arrow, navigation and volume positions as the Kinesis Fn layer. Option on `A` makes
Option+arrows (move by word) work while the right thumb holds FN.

```
,--------------------------------------.                ,--------------------------------------.
|        |     |     |  Up |     |     |                |     |     | PgUp|     |     |        |
|--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
|        | Opt | Left| Down|Right|     |                |     | Home| PgDn| End |     |        |
|--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
|        |     |     |     |     |     |                |     | Vol-| Mute| Vol+|     |        |
`--------------------------+-----+-----+-----.    ,-----+-----+-----+--------------------------'
                           |Lang |ADJST|     |    |     |     |#####|
                           `-----------------'    `-----------------'
```

`Lang` sends Ctrl+Opt+Space, so you can switch the input language even before you do the macOS setting.

### ADJUST (hold Backspace + Del, in either order)

The F-keys are in the same order as the Kinesis Fn number row.

```
,--------------------------------------.                ,--------------------------------------.
|  F12   |  F1 |  F2 |  F3 |  F4 |  F5 |                |  F6 |  F7 |  F8 |  F9 | F10 |  F11   |
|--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
| RGB on | Hue+| Sat+| Val+|Spd+ |Mode+|                |Brt+ | Prev| Play| Next|     |        |
|--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
|CapsLock| Hue-| Sat-| Val-|Spd- |Mode-|                |Brt- |     |     |     |     |  BOOT  |
`--------------------------+-----+-----+-----.    ,-----+-----+-----+--------------------------'
                           |     |#####|     |    |     |     |#####|
                           `-----------------'    `-----------------'
```

`Brt` is screen brightness. `BOOT` puts the half connected to USB into bootloader mode; you
only need it for flashing firmware.

### Differences from the Kinesis

- **Caps Lock** is on ADJUST. VIA can't do the "both Shifts = Caps Lock" combo.
- **Holding Backspace to repeat** needs a quick tap first, then hold. A plain hold switches to NUM.
- **Ctrl and Alt are no longer on the thumbs.** Ctrl is the pinky Ctrl/Esc, and Option is a held
  Enter or `A` on the FN layer.
- **Hyper is only on the left side**, so Raycast shortcuts work with the right hand on the mouse.

## 3. One-time macOS setting

Tapping the left outer thumb key sends **F18**. To make it switch the input language:

1. Open **System Settings → Keyboard → Keyboard Shortcuts… → Input Sources**.
2. Click the shortcut for **Select next source in Input menu** and tap the left outer thumb key.
   It should record `F18`.

## 4. Changing the keymap

There are two ways to change the keymap.

- **For small tweaks, use VIA.** Load the design definition (step 1), then change keys in the
  Configure tab. Changes are saved on the keyboard right away.
- **To rewrite the whole layout, use the script.** Edit the `LAYERS` list near the top of
  `via/corne_via.py`, then write it to the keyboard. The script reads the keymap back to verify it.

Running the script needs [uv](https://docs.astral.sh/uv/), which downloads the `hidapi` package
on first use:

```sh
cd via
uv run --with hidapi python corne_via.py show                  # print the current keymap (hex keycodes)
uv run --with hidapi python corne_via.py backup  my-backup.json  # save the current keymap
uv run --with hidapi python corne_via.py apply                 # write the layout defined in LAYERS
uv run --with hidapi python corne_via.py restore my-backup.json  # write a saved keymap back
```

Running `apply` overwrites your VIA edits. If you change keys in VIA and want to keep the change,
copy it into `LAYERS` too, or run `backup` first.

After any write, **reload usevia.app** so it shows the new keymap.

## 5. Going back to the gift keymap

Either of these works:

- **With the script**, which restores keys only:
  ```sh
  cd via
  uv run --with hidapi python corne_via.py restore gift-keymap-backup.json
  ```
- **With VIA**, which restores keys and the gift macros: in VIA, open **Configure → Save + Load**,
  click **Load** and pick `corne-rgb-matrix.via_layout.json`.

## Optional: QMK firmware version

`keymaps/cardoc/` has the same layout as QMK firmware source. It adds what VIA can't do:

- Tapping the Hyper key sends Ctrl+Opt+Space directly, so the macOS F18 setting isn't needed.
- Both Shifts = Caps Lock.
- A proper tri-layer: NUM + FN = ADJUST.

It has **not been compiled or flashed**. The main risk is size, because VIA + RGB Matrix + OLED
has to fit in the ATmega32u4's ~28 KB. To try it, copy the folder into a QMK checkout at
`keyboards/crkbd/keymaps/cardoc/`, then:

```sh
qmk compile -kb crkbd/rev1 -km cardoc
qmk flash   -kb crkbd/rev1 -km cardoc   # once per half, with USB plugged into that half
```

To put a half into bootloader mode by hand, hold **Q** (left half) or **P** (right half) while
plugging it in.

After flashing, the keymap comes from `keymap.c` and VIA edits start from there.
