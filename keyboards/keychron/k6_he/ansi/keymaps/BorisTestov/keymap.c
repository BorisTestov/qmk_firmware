/* Copyright 2025 @ Keychron (https://www.keychron.com)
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
#include "keychron_common.h"
#include "tapdance.h"
#include "hall_effect_utilities.h"
#include "autocorrect_override.h"

#undef TAPPING_TOGGLE
#define TAPPING_TOGGLE 2

enum layers {
    MAC_BASE,
    MAC_FN1,
    WIN_BASE,
    LAYER_1,
};

enum custom_keycodes {
    TASK_MGR = SAFE_RANGE,
    MD_BOOT,
    COPY,
    PASTE,
    ENTER_LPM,        // Manual sleep mode
    TOGGLE_AUTO_LPM,  // Toggle auto-sleep on/off
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [MAC_BASE] = LAYOUT_ansi_68(
        KC_GRAVE,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,  KC_DEL,
        KC_TAB,   KC_Q,     LS_UP,    KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS,  COPY,
        TD(TD_LCTRL),  LS_LEFT,  LS_DOWN,  LS_RGHT,   KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,            KC_ENT,   PASTE ,
        KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT,  KC_UP,    TD(TD_LAYER_MO_OSL),
        TD(TD_EN),  KC_LGUI,  KC_LALT,                                KC_SPC,                       KC_RALT,  TD(TD_RCTRL),  TD(TD_RU),  KC_LEFT,  KC_DOWN,  KC_RGHT),

    [WIN_BASE] = LAYOUT_ansi_68(
        KC_GRAVE,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,  KC_DEL,
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS,  COPY,
        TD(TD_LCTRL),  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,            KC_ENT,   PASTE ,
        KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT,  KC_UP,    TD(TD_LAYER_MO_OSL),
        TD(TD_EN),  KC_LGUI,  KC_LALT,                                KC_SPC,                       KC_RALT,  TD(TD_RCTRL),  TD(TD_RU),  KC_LEFT,  KC_DOWN,  KC_RGHT),

    [LAYER_1] = LAYOUT_ansi_68(
        _______,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   _______,  _______,
        _______,  BT_HST1,  BT_HST2,  BT_HST3,  P2P4G,  _______, _______, _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  AC_TOGG,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______,
        _______,            _______,  _______,  _______,  _______,  MD_BOOT,  _______,  _______,  _______,  _______,  _______,  _______,  KC_PGUP,  _______,
        _______,  _______,  _______,                                _______,                      _______,  _______,  _______,  KC_HOME,  KC_PGDN,  KC_END)
};

// RGB state tracking for one-shot layer indication
bool osl_rgb_active = false;
uint32_t osl_rgb_timer = 0;
uint8_t saved_rgb_mode;
uint8_t saved_rgb_hue;
uint8_t saved_rgb_sat;
uint8_t saved_rgb_val;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    static bool up_held = false;
    static uint32_t key_timer;

    // --- First, let the RCTL tap-dance hook see the event ---
    td_rctl_process_record(keycode, record);

    if(!process_record_keychron_common(keycode, record)) {
        return false;
    }

    // Handle HE profile switching
    switch (keycode) {
        case MD_BOOT:
            if (record->event.pressed) {
                key_timer = timer_read32();
            } else {
                if (timer_elapsed32(key_timer) >= 500) {
                    reset_keyboard();
                }
            }
            return false;
        case KC_UP:
            if (record->event.pressed) {
                up_held = true;
                register_code(KC_UP);
            }
            else {
                unregister_code(KC_UP);
                up_held = false;
            }
            return false;
        case KC_ENT:
            if (record->event.pressed) {
                if (up_held) {
                    tap_code16(C(KC_ENT));
                } else {
                    tap_code(KC_ENT);
                }
            }
            return false;
        case TASK_MGR:
            if (record->event.pressed) {
                tap_code16(C(S(KC_ESC)));
            }
            return false;
        case COPY:
            if (record->event.pressed) {
                tap_code16(C(KC_INS));
            }
            return false;
        case PASTE:
            if (record->event.pressed) {
                tap_code16(S(KC_INS));
            }
            return false;
        case LS_UP:
            return false;
        case LS_LEFT:
        case LS_RGHT:
        case LS_DOWN:
        {
            uint8_t r = record->event.key.row;
            uint8_t c = record->event.key.col;
            if ((r == 2 && c == 1) || (r == 2 && c == 2) || (r == 2 && c == 3))
                return false;
            return true;
        }
    }
    return true;
}

void matrix_scan_user(void) {
    // Handle OSL RGB indication timeout
    if (osl_rgb_active && timer_elapsed32(osl_rgb_timer) >= 100) {
        // Restore previous RGB settings
        rgb_matrix_mode(saved_rgb_mode);
        rgb_matrix_sethsv(saved_rgb_hue, saved_rgb_sat, saved_rgb_val);
        osl_rgb_active = false;
    }
}

void keyboard_post_init_user(void) {
    uint8_t original_profile = get_current_he_profile();
    uint8_t DEEP_ACTUATION_POINT     = 30;
    uint8_t RAPID_TRIGGER_PRESS_SENS = 3;
    uint8_t RAPID_TRIGGER_RELEASE_SENS = 3;

    for (uint8_t p = 0; p < 2; p++) {
        switch_he_profile(p);

        set_key_actuation_point(1, 0, DEEP_ACTUATION_POINT);  // Tab
        set_key_actuation_point(2, 0, DEEP_ACTUATION_POINT);  // Caps
        set_key_actuation_point(3, 0, DEEP_ACTUATION_POINT);  // Lshift
        set_key_actuation_point(4, 0, DEEP_ACTUATION_POINT);  // Lctrl
        set_key_actuation_point(4, 1, DEEP_ACTUATION_POINT);  // LWin
        set_key_actuation_point(4, 2, DEEP_ACTUATION_POINT);  // Lalt
        set_key_actuation_point(4, 9, DEEP_ACTUATION_POINT);  // Ralt
        set_key_actuation_point(4, 10, DEEP_ACTUATION_POINT); // RWin
        set_key_actuation_point(4, 11, DEEP_ACTUATION_POINT); // Rctrl
        set_key_actuation_point(3, 12, DEEP_ACTUATION_POINT); // Rshift
        set_key_actuation_point(2, 13, DEEP_ACTUATION_POINT); // Enter

        set_key_rapid_trigger(0, 13, RAPID_TRIGGER_PRESS_SENS, RAPID_TRIGGER_RELEASE_SENS);  // Backspace
        set_key_rapid_trigger(3, 13, RAPID_TRIGGER_PRESS_SENS, RAPID_TRIGGER_RELEASE_SENS);  // Arrow up
        set_key_rapid_trigger(4, 12, RAPID_TRIGGER_PRESS_SENS, RAPID_TRIGGER_RELEASE_SENS);  // Arrow left
        set_key_rapid_trigger(4, 13, RAPID_TRIGGER_PRESS_SENS, RAPID_TRIGGER_RELEASE_SENS);  // Arrow down
        set_key_rapid_trigger(4, 14, RAPID_TRIGGER_PRESS_SENS, RAPID_TRIGGER_RELEASE_SENS);  // Arrow right
    }

    switch_he_profile(0);
    set_key_game_controller(1, 2, LS_UP);
    set_key_game_controller(2, 1, LS_LEFT);
    set_key_game_controller(2, 2, LS_DOWN);
    set_key_game_controller(2, 3, LS_RGHT);

    switch_he_profile(original_profile);
}

layer_state_t default_layer_state_set_user(layer_state_t state) {
    if (get_highest_layer(state) == MAC_BASE) {
        switch_he_profile(0);
    } else if (get_highest_layer(state) == WIN_BASE) {
        switch_he_profile(1);
    }
    return state;
}
