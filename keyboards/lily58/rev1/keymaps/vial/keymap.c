/* Copyright 2020 Naoki Katahira
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include QMK_KEYBOARD_H

// ═════════════════════════════════════════════════════════════════
// CHORDAL HOLD — handedness layout
//
// Defines which hand each matrix position belongs to.
// Rules:
//   'L' = left hand   'R' = right hand   '*' = exempt (thumb clusters)
//
// Lily58 split matrix: 10 rows × 6 cols
//   Rows 0–4  → left  half  (rows 0–3 alphas, row 4 thumb cluster)
//   Rows 5–9  → right half  (rows 5–8 alphas, row 9 thumb cluster)
//
// With CHORDAL_HOLD, a mod-tap key is only treated as *held* when the
// next key pressed is on the opposite hand. Same-hand rolls produce the
// tap keycode, preventing accidental modifier activation while typing.
// Thumb cluster keys ('*') are exempt so layer/space combos always work.
// ═════════════════════════════════════════════════════════════════

// clang-format off
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = {
    // col →    0     1     2     3     4     5
    {'L', 'L', 'L', 'L', 'L', 'L'}, // row 0 LEFT  — ESC  1    2    3    4    5
    {'L', 'L', 'L', 'L', 'L', 'L'}, // row 1 LEFT  — TAB  Q    W    E    R    T
    {'L', 'L', 'L', 'L', 'L', 'L'}, // row 2 LEFT  — CTL  A    S    D    F    G
    {'L', 'L', 'L', 'L', 'L', 'L'}, // row 3 LEFT  — SFT  Z    X    C    V    B
    {'*', '*', '*', '*', '*', 'L'}, // row 4 LEFT  — ---  LWR  GUI  ALT  SPC  [
    //                                               ^thumb cluster^      ^alpha^
    {'R', 'R', 'R', 'R', 'R', 'R'}, // row 5 RIGHT — ~    0    9    8    7    6
    {'R', 'R', 'R', 'R', 'R', 'R'}, // row 6 RIGHT — -    P    O    I    U    Y
    {'R', 'R', 'R', 'R', 'R', 'R'}, // row 7 RIGHT — '    ;    L    K    J    H
    {'R', 'R', 'R', 'R', 'R', 'R'}, // row 8 RIGHT — RSF  /    .    ,    M    N
    {'R', '*', '*', '*', '*', 'R'}, // row 9 RIGHT — ]    ENT  BSP  GUI  RSE  ---
    //                                               ^alpha^  ^thumb cluster^
};
// clang-format on

// ═════════════════════════════════════════════════════════════════
// GLOBAL CONSTANTS
// ═════════════════════════════════════════════════════════════════

// ── OLED rows (portrait 270°, 5 cols × 16 rows) ──────────────────
#define ROW_LAYER 0
#define ROW_MOD_SHIFT 2
#define ROW_MOD_CTRL 3
#define ROW_MOD_ALT 4
#define ROW_MOD_GUI 5
#define ROW_MOD_CAPS 6
#define ROW_HINTS 8 // first row of the per-layer cheat sheet

// ═════════════════════════════════════════════════════════════════
// LAYERS
// ═════════════════════════════════════════════════════════════════

enum layer_number { _QWERTY = 0, _LOWER, _RAISE, _ADJUST, _GAMER, _GAMEFN };

#define RAISE MO(_RAISE)
#define LOWER MO(_LOWER)

// ═════════════════════════════════════════════════════════════════
// KEYMAPS
// ═════════════════════════════════════════════════════════════════

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    /* Defaults generated from sebaplaza.vil (same folder). Vial EEPROM overrides them.
     * TD() keys use one plain action here: tap dance config lives only in EEPROM.
     * Home row mods: A=LCTL S=LALT D=LSFT F=LGUI  J=RGUI K=RSFT L=RALT ;=RCTL
     */
    [_QWERTY] = LAYOUT(KC_ESC, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_GRV, KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_MINS, KC_BSPC, LCTL_T(KC_A), LALT_T(KC_S), LSFT_T(KC_D), LGUI_T(KC_F), KC_G, KC_H, RGUI_T(KC_J), RSFT_T(KC_K), RALT_T(KC_L), RCTL_T(KC_SCLN), KC_QUOT, KC_LSFT, KC_Z, KC_X, KC_C, KC_V, KC_B, LT(1, KC_LBRC), LT(1, KC_RBRC), KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_EQL, MO(1), KC_LGUI, KC_LALT, LT(1, KC_SPC), LT(1, KC_SPC), KC_ENT, KC_RALT, MO(2)),

    /* LOWER */
    [_LOWER] = LAYOUT(_______, LSFT(KC_1), LSFT(KC_2), LSFT(KC_3), LSFT(KC_4), LSFT(KC_5), LSFT(KC_6), LSFT(KC_7), LSFT(KC_8), KC_MPRV, KC_MPLY, KC_MNXT, KC_TAB, LSFT(KC_GRV), LSFT(KC_LBRC), LSFT(KC_RBRC), LSFT(KC_BSLS), KC_GRV, KC_HOME, KC_PGDN, KC_PGUP, KC_END, KC_DEL, KC_VOLU, _______, LSFT(KC_BSLS), LSFT(KC_9), LSFT(KC_0), KC_QUOT, LSFT(KC_QUOT), KC_LEFT, KC_DOWN, KC_UP, KC_RGHT, KC_BSPC, KC_VOLD, _______, LSFT(KC_7), KC_LBRC, KC_RBRC, LSFT(KC_COMM), LSFT(KC_DOT), KC_ENT, KC_ENT, _______, _______, _______, _______, KC_BSLS, KC_MUTE, _______, KC_SPC, KC_SPC, KC_ENT, KC_ENT, KC_BSPC, _______, _______),

    /* RAISE */
    [_RAISE] = LAYOUT(_______, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, _______, _______, _______, _______, _______, _______, _______, KC_7, KC_8, KC_9, KC_PAST, KC_F12, _______, _______, _______, _______, _______, _______, XXXXXXX, KC_4, KC_5, KC_6, KC_PPLS, KC_PMNS, _______, _______, _______, _______, _______, _______, KC_ENT, KC_ENT, LSFT(KC_EQL), KC_1, KC_2, KC_3, KC_PSLS, KC_PCMM, _______, _______, _______, _______, _______, _______, KC_P0, _______),

    /* ADJUST — activated automatically with simultaneous LOWER + RAISE. */
    [_ADJUST] = LAYOUT(XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, TG(4), XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_PSCR, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_VOLD, KC_VOLU, XXXXXXX, XXXXXXX, KC_BRID, KC_BRIU, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______, _______, _______, _______, _______, _______, _______, _______),

    /* GAMER — gaming layer, toggled with TG(4); configure via Vial */
    [_GAMER] = LAYOUT(KC_ESC, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_GRV, KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_MINS, KC_LCTL, KC_A, KC_S, KC_D, KC_F, KC_G, KC_H, KC_J, KC_K, KC_L, KC_SCLN, KC_EQL, KC_LSFT, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_ENT, KC_BSPC, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_RSFT, TG(4), KC_SPC, KC_LALT, KC_SPC, KC_SPC, KC_LGUI, KC_RALT, MO(5)),

    /* GAMEFN — held from GAMER. Must stay above GAMER so that _______ falls through to GAMER. */
    [_GAMEFN] = LAYOUT(_______, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, _______, _______, KC_UP, _______, _______, _______, _______, _______, _______, _______, KC_VOLU, KC_F12, _______, KC_LEFT, KC_DOWN, KC_RGHT, _______, _______, _______, _______, _______, _______, KC_VOLD, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______),

};

// ═════════════════════════════════════════════════════════════════
// LAYER STATE
// ═════════════════════════════════════════════════════════════════

layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, _RAISE, _LOWER, _ADJUST);
}

// ═════════════════════════════════════════════════════════════════
// OLED
//
// Master (left, rotation 270°):
//   Portrait → 32px wide × 128px tall → 5 cols × 16 rows
//   All sections use oled_set_cursor to anchor their row,
//   preventing buffer wrap from overwriting other sections.
//
// Slave (right, rotation 90°):
//   Lily58 logo (tiles 0x80–0xD4 from glcdfont_lily.c)
//
// Row map:
//  0  QWRTY   active layer
//  1  (empty)
//  2  *SFT    shift modifier
//  3  .CTL    ctrl modifier
//  4  .ALT    alt modifier
//  5  .GUI    gui modifier
//  6  .CAP    caps lock (host LED state)
//  7  (empty)
//  8–13       cheat sheet for the active layer
// ═════════════════════════════════════════════════════════════════

#ifdef OLED_ENABLE

// ── Rotation ─────────────────────────────────
oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return is_keyboard_master() ? OLED_ROTATION_270 : OLED_ROTATION_90;
}

// ── Slave: Lily58 logo ────────────────────────
// Tiles 0x80–0xD4 from glcdfont_lily.c, 3 rows of 21 chars.
static void render_logo(void) {
    static const char PROGMEM logo[] = {0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8A, 0x8B, 0x8C, 0x8D, 0x8E, 0x8F, 0x90, 0x91, 0x92, 0x93, 0x94, 0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF, 0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0x00};
    oled_write_P(logo, false);
}

// ── Active layer + cheat sheet ────────────────
// Layer name is inverted outside BASE, so a forgotten GAMER toggle is visible.
// Cheat sheet: HINT_ROWS rows of 5 chars. Pad every row: an empty string leaves the old text.
// Keep it in sync with sebaplaza.vil.
#define HINT_ROWS 6
// clang-format off
static const char layer_names[][6] PROGMEM = {"BASE ", "LOWER", "RAISE", "ADJST", "GAMER", "F-KEY"};
static const char layer_hints[][HINT_ROWS][6] PROGMEM = {
    [_QWERTY] = {"2xL= ", "GAMER", "     ", "     ", "     ", "     "}, // double tap left outer thumb
    [_LOWER]  = {"SYM  ", "HJKL=", "ARROW", "MEDIA", "     ", "     "},
    [_RAISE]  = {"F1-12", "NUMPD", "     ", "     ", "     ", "     "},
    [_ADJUST] = {"4=GMR", "P=PSC", "VB=VL", "NM=BR", "     ", "     "},
    [_GAMER]  = {"2xL= ", "EXIT ", "Rth= ", "F-KEY", "     ", "     "}, // left / right outer thumb
    [_GAMEFN] = {"#=F# ", "~=F11", "-=F12", "WASD=", "ARROW", "     "},
};
// clang-format on

static void render_layer(void) {
    // Combine momentary layers (MO, LT) with the default layer (DF)
    // so that DF() changes are reflected even without a momentary layer active.
    uint8_t layer = get_highest_layer(layer_state | default_layer_state);
    if (layer > _GAMEFN) layer = _QWERTY; // DYNAMIC_KEYMAP_LAYER_COUNT is 6, so this never happens

    oled_set_cursor(0, ROW_LAYER);
    oled_write_P(layer_names[layer], layer != _QWERTY);
    for (uint8_t i = 0; i < HINT_ROWS; i++) {
        oled_set_cursor(0, ROW_HINTS + i);
        oled_write_P(layer_hints[layer][i], false);
    }
}

// ── Active modifiers ──────────────────────────
// One modifier per row: '*' + name if active (inverted), '.' + name if inactive.
// Rows: ROW_MOD_SHIFT, ROW_MOD_CTRL, ROW_MOD_ALT, ROW_MOD_GUI, ROW_MOD_CAPS.
// Order: CTRL, ALT, SHIFT, GUI, CAPS.
static void render_mods(void) {
    uint8_t mods = get_mods();

    static const struct {
        uint8_t mask;
        uint8_t row;
        char    name[4];
    } mod_list[4] = {
        {MOD_MASK_CTRL, ROW_MOD_SHIFT, "CTL"},
        {MOD_MASK_ALT, ROW_MOD_CTRL, "ALT"},
        {MOD_MASK_SHIFT, ROW_MOD_ALT, "SFT"},
        {MOD_MASK_GUI, ROW_MOD_GUI, "GUI"},
    };

    for (uint8_t i = 0; i < 4; i++) {
        bool active  = (mods & mod_list[i].mask) != 0;
        char line[6] = {active ? '*' : '.', mod_list[i].name[0], mod_list[i].name[1], mod_list[i].name[2], ' ', '\0'};
        oled_set_cursor(0, mod_list[i].row);
        oled_write(line, active);
    }

    // Caps Lock — read from host LED state (not a modifier bit)
    bool caps = host_keyboard_led_state().caps_lock;
    oled_set_cursor(0, ROW_MOD_CAPS);
    oled_write_P(caps ? PSTR("*CAP ") : PSTR(".CAP "), caps);
}

// ── Main compositor ───────────────────────────
static void render_status(void) {
    render_layer();
    render_mods();
}

// ── OLED driver entry point ───────────────────
bool oled_task_user(void) {
    if (is_keyboard_master())
        render_status();
    else
        render_logo();
    return false;
}

#endif // OLED_ENABLE
