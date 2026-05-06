#include QMK_KEYBOARD_H
#include "quantum/keymap_extras/keymap_german.h"

enum layers {
  _BASE,
  _SHIFT,
  _NUM,
  _NAV,
};

enum custom_keycodes {
  HLD_S = SAFE_RANGE,
  HLD_K,
  HLD_C,
  HLD_COMMA,
  HLD_SLSH,
  NUM_TOG,
  ALT_TAB,
};

enum tap_dances {
  TD_SPC_DOT,
};

#define SHIFT_L MO(_SHIFT)
#define NAV_TOG TG(_NAV)
#define TD_SPACE TD(TD_SPC_DOT)

static bool hold_active;
static bool hold_shifted;
static bool num_toggled;
static uint16_t hold_timer;
static uint16_t hold_keycode;

tap_dance_action_t tap_dance_actions[] = {
    [TD_SPC_DOT] = ACTION_TAP_DANCE_DOUBLE(KC_SPC, DE_DOT),
};

static void begin_hold_key(uint16_t held_keycode, bool shifted) {
  hold_active = true;
  hold_shifted = shifted;
  hold_keycode = held_keycode;
  hold_timer = timer_read();
}

static void finish_hold_key(uint16_t tap_keycode) {
  if (hold_active) {
    if (timer_elapsed(hold_timer) >= TAPPING_TERM) {
      tap_code16(hold_keycode);
    } else {
      tap_code16(tap_keycode);
    }
  }

  hold_active = false;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
  case HLD_S:
    if (record->event.pressed) {
      begin_hold_key(layer_state_is(_SHIFT) ? S(DE_SS) : DE_SS,
                     layer_state_is(_SHIFT));
    } else {
      finish_hold_key(hold_shifted ? S(DE_S) : DE_S);
    }
    return false;

  case HLD_K:
    if (record->event.pressed) {
      begin_hold_key(layer_state_is(_SHIFT) ? S(DE_Q) : DE_Q,
                     layer_state_is(_SHIFT));
    } else {
      finish_hold_key(hold_shifted ? S(DE_K) : DE_K);
    }
    return false;

  case HLD_C:
    if (record->event.pressed) {
      hold_active = true;
      hold_timer = timer_read();
      hold_keycode = HLD_C;
    } else {
      if (timer_elapsed(hold_timer) < TAPPING_TERM) {
        tap_code16(layer_state_is(_SHIFT) ? S(DE_C) : DE_C);
      } else if (!num_toggled) {
        layer_off(_NUM);
      }

      hold_active = false;
    }
    return false;

  case HLD_COMMA:
    if (record->event.pressed) {
      begin_hold_key(DE_SCLN, false);
    } else {
      finish_hold_key(DE_COMM);
    }
    return false;

  case HLD_SLSH:
    if (record->event.pressed) {
      begin_hold_key(DE_BSLS, false);
    } else {
      finish_hold_key(DE_SLSH);
    }
    return false;

  case NUM_TOG:
    if (record->event.pressed) {
      num_toggled = !num_toggled;
      if (num_toggled) {
        layer_on(_NUM);
      } else {
        layer_off(_NUM);
      }
    }
    return false;

  case ALT_TAB:
    if (record->event.pressed) {
      register_code(KC_LALT);
      tap_code(KC_TAB);
    } else {
      unregister_code(KC_LALT);
    }
    return false;
  }

  return true;
}

void matrix_scan_user(void) {
  if (hold_active && timer_elapsed(hold_timer) >= TAPPING_TERM) {
    switch (hold_keycode) {
    case HLD_C:
      layer_on(_NUM);
      break;
    }
  }
}

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [_BASE] = LAYOUT_ortho_4x12(
    DE_J,    DE_D,    DE_U,    DE_A,    DE_X,    KC_NO,   KC_NO,   DE_P,    DE_H,    DE_L,      DE_M,      DE_W,
    HLD_C,   DE_T,    DE_I,    DE_E,    DE_O,    KC_NO,   KC_NO,   DE_B,    DE_N,    DE_R,      HLD_S,     DE_G,
    DE_F,    DE_V,    DE_UDIA, DE_ADIA, DE_ODIA, KC_NO,   KC_NO,   DE_Y,    DE_Z,    SHIFT_L,   HLD_COMMA, HLD_K,
    KC_LCTL, KC_NO,   KC_NO,   KC_TAB,  SHIFT_L, NAV_TOG, KC_BSPC, TD_SPACE, KC_ENT, KC_NO,     KC_NO,     DE_DQUO
  ),

  [_SHIFT] = LAYOUT_ortho_4x12(
    S(DE_J), S(DE_D), S(DE_U),    S(DE_A),    S(DE_X),    KC_NO, KC_NO, S(DE_P), S(DE_H), S(DE_L), S(DE_M), S(DE_W),
    HLD_C,   S(DE_T), S(DE_I),    S(DE_E),    S(DE_O),    KC_NO, KC_NO, S(DE_B), S(DE_N), S(DE_R), HLD_S,   S(DE_G),
    S(DE_F), S(DE_V), S(DE_UDIA), S(DE_ADIA), S(DE_ODIA), KC_NO, KC_NO, S(DE_Y), S(DE_Z), KC_NO,   KC_NO,   HLD_K,
    KC_NO,   KC_NO,   KC_NO,      S(KC_TAB),  KC_NO,      KC_NO, KC_NO, KC_NO,   S(KC_ENT), KC_NO, KC_NO,   KC_NO
  ),

  [_NUM] = LAYOUT_ortho_4x12(
    KC_AUDIO_VOL_UP, DE_UNDS, DE_LBRC, DE_RBRC, DE_7,    DE_8, DE_9,    DE_EXLM, DE_LABK, DE_RABK, DE_EQL,  DE_AMPR,
    KC_NO,           HLD_SLSH, DE_LCBR, DE_RCBR, DE_4,    DE_5, DE_6,    DE_QUES, DE_LPRN, DE_RPRN, DE_MINS, DE_COLN,
    KC_AUDIO_VOL_DOWN, DE_HASH, DE_DLR, DE_PIPE, DE_1,    DE_2, DE_3,    DE_PLUS, DE_PERC, DE_ASTR, DE_QUOT, DE_AT,
    NUM_TOG,         KC_NO,   ALT_TAB, KC_TAB,  DE_TILD, DE_0, KC_BSPC, KC_SPC,  KC_ENT,  DE_CIRC, DE_SECT, DE_EURO
  ),

  [_NAV] = LAYOUT_ortho_4x12(
    KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
    KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
    KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
    KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO
  ),
};
// clang-format on
