// Copyright 2026 cadusk
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Corne (crkbd rev1) keymap derived from keyboards/kinesis/keymaps/cardoc.
// Goal: keep every Kinesis habit that physically fits on 42 keys, and put what
// doesn't fit (number row, bottom row, F-keys) one thumb-hold away, in the same
// columns it lived in on the Kinesis.

#include QMK_KEYBOARD_H

enum corne_layers {
    _BASE,
    _NUM,     // Kinesis number row + Kinesis bottom row     (hold left middle thumb)
    _FN,      // Kinesis Fn layer, minus the F-keys           (hold right outer thumb)
    _ADJUST   // F-keys, media, RGB, boot                     (hold both)
};

#define ___X___ KC_NO

#define CTL_ESC LCTL_T(KC_ESC)        // same as Kinesis
#define HYP_LNG HYPR_T(KC_SPC)        // tap: Ctrl+Opt+Space (next input source), hold: Hyper
#define NUM_BSP LT(_NUM, KC_BSPC)     // tap: Backspace, hold: NUM (tap-then-hold repeats Backspace)
#define OPT_ENT LALT_T(KC_ENT)        // tap: Enter, hold: Option
#define FN_DEL  LT(_FN, KC_DEL)       // same as Kinesis FN_DEL

/****************************************************************************************************
*
* Base (identical to the Kinesis alpha block and outer columns)
*
* ,-----------------------------------------.                ,-----------------------------------------.
* | Tab    |  Q  |  W  |  E  |  R  |  T  |                |  Y  |  U  |  I  |  O  |  P  |  \|    |
* |--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
* |Ctrl/Esc|  A  |  S  |  D  |  F  |  G  |                |  H  |  J  |  K  |  L  |  ;: |  '"    |
* |--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
* | Shift  |  Z  |  X  |  C  |  V  |  B  |                |  N  |  M  |  ,< |  .> |  /? | Shift  |
* `--------------------------+-----+-----+-----.    ,-----+-----+-----+--------------------------'
*                            |Hyper|BkSp | Cmd |    |Enter|Space| Del |
*                            |/Lang|/NUM |     |    |/Opt |     | /FN |
*                            `-----------------'    `-----------------'
*   Hyper/Lang: tap = Ctrl+Opt+Space (input source), hold = Hyper (Raycast)
*   Both Shifts = Caps Lock (same combo as the Kinesis)
*/
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [_BASE] = LAYOUT_split_3x6_3(
    KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                         KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSLS,
    CTL_ESC, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                         KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,                         KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
                                        HYP_LNG, NUM_BSP, KC_LGUI,    OPT_ENT, KC_SPC,  FN_DEL
  ),

/****************************************************************************************************
*
* NUM (hold Backspace): top row = Kinesis number row, bottom row = Kinesis bottom row
*
* ,-----------------------------------------.                ,-----------------------------------------.
* |  `~    |  1  |  2  |  3  |  4  |  5  |                |  6  |  7  |  8  |  9  |  0  |  -_    |
* |--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
* |        |  !  |  @  |  #  |  $  |  %  |                |  ^  |  &  |  *  |  (  |  )  |        |
* |--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
* |        |  =+ |     | Left|Right|     |                |     |  Up |Down |  [{ |  ]} |        |
* `--------------------------+-----+-----+-----.    ,-----+-----+-----+--------------------------'
*                            |     |#####|     |    |     |     |     |
*                            `-----------------'    `-----------------'
*   Shift+digit still gives the symbol, exactly as on the Kinesis; the home row is a shortcut.
*/
  [_NUM] = LAYOUT_split_3x6_3(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                         KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS,
    _______, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,                      KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, _______,
    _______, KC_EQL,  ___X___, KC_LEFT, KC_RGHT, ___X___,                      ___X___, KC_UP,   KC_DOWN, KC_LBRC, KC_RBRC, _______,
                                        _______, _______, _______,    _______, _______, _______
  ),

/****************************************************************************************************
*
* FN (hold Del): same arrows / navigation / volume positions as the Kinesis Fn layer
*
* ,-----------------------------------------.                ,-----------------------------------------.
* |        |     |     |  Up |     |     |                |     |     | PgUp|     |     |        |
* |--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
* |        | Opt | Left| Down|Right|     |                |     | Home| PgDn| End |     |        |
* |--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
* |        |     |     |     |     |     |                |     | Vol-| Mute| Vol+|     |        |
* `--------------------------+-----+-----+-----.    ,-----+-----+-----+--------------------------'
*                            |     |     |     |    |     |     |#####|
*                            `-----------------'    `-----------------'
*   Opt on A (new) so Opt+arrows (word jump) works with the right thumb busy holding FN.
*   Cmd (left thumb), Ctrl and Shift (left pinky) stay available for Cmd/Shift+arrows.
*/
  [_FN] = LAYOUT_split_3x6_3(
    _______, ___X___, ___X___, KC_UP,   ___X___, ___X___,                      ___X___, ___X___, KC_PGUP, ___X___, ___X___, ___X___,
    _______, KC_LALT, KC_LEFT, KC_DOWN, KC_RGHT, ___X___,                      ___X___, KC_HOME, KC_PGDN, KC_END,  ___X___, ___X___,
    _______, ___X___, ___X___, ___X___, ___X___, ___X___,                      ___X___, KC_VOLD, KC_MUTE, KC_VOLU, ___X___, ___X___,
                                        _______, _______, _______,    _______, _______, _______
  ),

/****************************************************************************************************
*
* ADJUST (hold Backspace + Del): top row = Kinesis Fn number row (F-keys)
*
* ,-----------------------------------------.                ,-----------------------------------------.
* |  F12   |  F1 |  F2 |  F3 |  F4 |  F5 |                |  F6 |  F7 |  F8 |  F9 | F10 |  F11   |
* |--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
* | RGB on | Hue+| Sat+| Val+|Spd+ |Mode+|                |Brt+ | Prev| Play| Next|     |        |
* |--------+-----+-----+-----+-----+-----|                |-----+-----+-----+-----+-----+--------|
* |        | Hue-| Sat-| Val-|Spd- |Mode-|                |Brt- |     |     |     |     |  BOOT  |
* `--------------------------+-----+-----+-----.    ,-----+-----+-----+--------------------------'
*                            |     |#####|     |    |     |     |#####|
*                            `-----------------'    `-----------------'
*/
  [_ADJUST] = LAYOUT_split_3x6_3(
    KC_F12,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                        KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
    RM_TOGG, RM_HUEU, RM_SATU, RM_VALU, RM_SPDU, RM_NEXT,                      KC_BRIU, KC_MPRV, KC_MPLY, KC_MNXT, ___X___, ___X___,
    ___X___, RM_HUED, RM_SATD, RM_VALD, RM_SPDD, RM_PREV,                      KC_BRID, ___X___, ___X___, ___X___, ___X___, QK_BOOT,
                                        _______, _______, _______,    _______, _______, _______
  ),
};


/****************************************************************************************************
 * Combos
 */

const uint16_t PROGMEM two_shifts_combo[] = {KC_LSFT, KC_RSFT, COMBO_END};
combo_t key_combos[] = {
    COMBO(two_shifts_combo, KC_CAPS),
};


/****************************************************************************************************
 * Tri-layer: NUM + FN = ADJUST
 */

layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, _NUM, _FN, _ADJUST);
}


/****************************************************************************************************
 * Handle presses individually
 */

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case HYP_LNG: {
            // Mod-taps can only tap basic keycodes, so swap the tap for Ctrl+Opt+Space.
            if (record->tap.count && record->event.pressed) {
                tap_code16(LCTL(LALT(KC_SPC)));
                return false;
            }
            return true;
        }
    }

    return true;
}
