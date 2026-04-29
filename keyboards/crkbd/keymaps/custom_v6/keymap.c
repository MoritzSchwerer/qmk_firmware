#include QMK_KEYBOARD_H

#ifdef CONSOLE_ENABLE
#include "print.h"
#endif

#define _BASE 0
#define _NUMBER 1
#define _SYMBOL 2


enum custom_keycodes {
    BASE = SAFE_RANGE,
    NUMBER,
    SYMBOL,
};

// -----------------------------------------
// Keymaps (Corne v4.1, 46 keys)
// -----------------------------------------
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

[_BASE] = LAYOUT_split_3x6_3_ex2(
  //,--------------------------------------------------------------.        ,--------------------------------------------------------------.
       KC_NO,    KC_QUOT, KC_COMM, KC_DOT,  KC_P,   KC_Y,   KC_NO,             KC_NO,   KC_F,   KC_G,   KC_C,   KC_R,   KC_L,   KC_NO,
  //|--------+--------+--------+--------+--------+--------+--------|        |--------+--------+--------+--------+--------+--------+--------|
       KC_NO,    KC_A,    KC_O,    KC_E,    KC_U,   KC_I,   KC_NO,             KC_NO,   KC_D,   KC_H,   KC_T,   KC_N,   KC_S,   KC_NO,
  //|--------+--------+--------+--------+--------+--------|                          |--------+--------+--------+--------+--------+--------|
       KC_NO, KC_SCLN, LALT_T(KC_Q), LCTL_T(KC_J), LSFT_T(KC_K), KC_X,         KC_B, RSFT_T(KC_M), RCTL_T(KC_W), RALT_T(KC_V), KC_Z, KC_NO,
  //|--------+--------+--------+--------+--------+--------+--------|        |--------+--------+--------+--------+--------+--------+--------|
                                          KC_NO, MO(NUMBER), KC_BSPC,         KC_SPC,  MO(SYMBOL) , KC_NO
                                      //`--------------------------'        `--------------------------'
),

[_NUMBER] = LAYOUT_split_3x6_3_ex2(
  //,--------------------------------------------------------------.        ,--------------------------------------------------------------.
       KC_NO,  KC_TRNS, KC_TRNS, KC_TRNS,  KC_NO,   KC_NO,   KC_NO,          KC_NO,   KC_NO, KC_NO,   KC_NO,   KC_NO,   KC_NO, KC_NO,
  //|--------+--------+--------+--------+--------+--------+--------|        |--------+--------+--------+--------+--------+--------+--------|
       KC_NO,    KC_1,    KC_2,    KC_3,    KC_4,   KC_5,     KC_NO,          KC_NO,   KC_6,    KC_7,   KC_8,   KC_9,   KC_0,    KC_NO,
  //|--------+--------+--------+--------+--------+--------|                          |--------+--------+--------+--------+--------+--------|
       KC_NO,    KC_NO, KC_LALT,   KC_LEFT, KC_RGHT,  KC_NO,                             KC_NO,   KC_UP,   KC_DOWN,   KC_LALT, KC_NO,  KC_NO,
  //|--------+--------+--------+--------+--------+--------+--------|        |--------+--------+--------+--------+--------+--------+--------|
                                          KC_NO,   KC_TRNS, KC_BSPC,         KC_SPC,  KC_TRNS,  KC_NO
                                      //`--------------------------'        `--------------------------'
),

[_SYMBOL] = LAYOUT_split_3x6_3_ex2(
  //,--------------------------------------------------------------.        ,---------------------------------------------------------------------.
       KC_NO,    KC_CIRC, KC_PIPE, KC_ASTR, KC_PLUS, KC_NO,   KC_NO,          KC_NO,   KC_NO,   KC_MINS, KC_SLSH, KC_AMPR, KC_TILD, KC_NO,
  //|--------+--------+--------+--------+--------+--------+--------|        |--------+--------+--------+--------+--------+--------+--------|
       KC_NO,    KC_UNDS, KC_EQL,  KC_LBRC, KC_LPRN, KC_LCBR, KC_NO,          KC_NO,   KC_RCBR, KC_RPRN, KC_RBRC, KC_PERC, KC_DLR,  KC_NO,
  //|--------+--------+--------+--------+--------+--------|                          |--------+--------+--------+--------+--------+--------|
       KC_NO,    KC_GRV,  KC_AT,   KC_HASH, KC_QUES, KC_EXLM,                          KC_NO,   KC_NO,   KC_BSLS,   KC_NO,   KC_NO,   KC_NO,
  //|--------+--------+--------+--------+--------+--------+--------|        |--------+--------+--------+--------+--------+--------+--------|
                                         KC_NO, KC_TRNS, KC_BSPC,          KC_SPC, KC_TRNS,  KC_NO
                                      //`--------------------------'        `--------------------------'
)
};

// --------------------------------------------
// Combos: ESC, TAB, ENTER, Caps Word toggle
// --------------------------------------------
enum combo_events {
    COMBO_ESC,
    COMBO_TAB,
    COMBO_ENTER,
    COMBO_CAPSWORD,
    COMBO_NUM_LAYER,
    COMBO_LENGTH
};
uint16_t COMBO_LEN = COMBO_LENGTH;

const uint16_t PROGMEM esc_combo[]      = { KC_COMM, KC_DOT, COMBO_END };   // , + . → ESC
const uint16_t PROGMEM tab_combo[]      = { KC_DOT,  KC_P,   COMBO_END };   // . + P → TAB
const uint16_t PROGMEM enter_combo[]    = { KC_G,    KC_C,   COMBO_END };   // G + C → ENTER
const uint16_t PROGMEM capsword_combo[] = { KC_C,    KC_R,   COMBO_END };   // C + R → Caps Word toggle

combo_t key_combos[] = {
    [COMBO_ESC]      = COMBO(esc_combo, KC_ESC),
    [COMBO_TAB]      = COMBO(tab_combo, KC_TAB),
    [COMBO_ENTER]    = COMBO(enter_combo, KC_ENT),
    [COMBO_CAPSWORD] = COMBO(capsword_combo, CW_TOGG),
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    #ifdef CONSOLE_ENABLE
        const bool is_combo = record->event.type == COMBO_EVENT;
        uprintf("0x%04X,%u,%u,%u,%u,0x%02X,0x%02X,%u\n",
             keycode,
             is_combo ? 254 : record->event.key.row,
             is_combo ? 254 : record->event.key.col,
             get_highest_layer(layer_state),
             record->event.pressed,
             get_mods(),
             get_oneshot_mods(),
             record->tap.count
             );
    #endif
    return true;
}
