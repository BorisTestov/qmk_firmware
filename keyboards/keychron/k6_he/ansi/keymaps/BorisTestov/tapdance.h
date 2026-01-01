#pragma once

enum {
    TD_LCTRL,
    TD_RCTRL,
    TD_EN,
    TD_RU,
    TD_LAYER_MO_OSL
};

// Languages tap dances

void td_en_finished(tap_dance_state_t *state, void *user_data) {
    clear_mods();
    if (state->count == 1) {
        SEND_STRING(SS_LALT(SS_LSFT(SS_TAP(X_8))));
    } else if (state->count == 2) {
        SEND_STRING(SS_LALT(SS_LSFT(SS_TAP(X_7))));
    }
}

void td_ru_finished(tap_dance_state_t *state, void *user_data) {
    clear_mods();
    if (state->count == 1) {
        SEND_STRING(SS_LALT(SS_LSFT(SS_TAP(X_9))));
    } else if (state->count == 2) {
        SEND_STRING(SS_LALT(SS_LSFT(SS_TAP(X_7))));
    }
}

// HE layer switching tap dances
// External variables for RGB control (defined in keymap.c)
extern bool osl_rgb_active;
extern uint32_t osl_rgb_timer;
extern uint8_t saved_rgb_mode;
extern uint8_t saved_rgb_hue;
extern uint8_t saved_rgb_sat;
extern uint8_t saved_rgb_val;

void layer_mo_osl_finished(tap_dance_state_t *state, void *user_data) {
      if (state->count == 1) {
          layer_on(3);  // MO(LAYER_1) - momentary layer on (LAYER_1 = 3)
      } else if (state->count == 2) {
          // Save current RGB state
          saved_rgb_mode = rgb_matrix_get_mode();
          saved_rgb_hue = rgb_matrix_get_hue();
          saved_rgb_sat = rgb_matrix_get_sat();
          saved_rgb_val = rgb_matrix_get_val();

          // Set RGB to solid green
          rgb_matrix_mode(RGB_MATRIX_SOLID_COLOR);
          rgb_matrix_sethsv(85, 255, rgb_matrix_get_val()); // Green: H=85, S=255

          // Start timer for RGB restoration
          osl_rgb_timer = timer_read32();
          osl_rgb_active = true;

          set_oneshot_layer(3, ONESHOT_OTHER_KEY_PRESSED);  // OSL(LAYER_1) - true one-shot layer
      }
  }

  void layer_mo_osl_reset(tap_dance_state_t *state, void *user_data) {
      if (state->count == 1) {
          layer_off(3);  // Release momentary layer (LAYER_1 = 3)
      }
      // OSL handles its own reset
  }

// left ctrl tap dance
// ---- Tracks whether Ctrl is latched after a double-tap ----
static bool rctl_latch_active = false;

// ---- Which keys don’t cancel the latch ----
static bool rctl_is_whitelisted(uint16_t kc) {
    switch (kc) {
        case KC_LEFT:
        case KC_RIGHT:
        case KC_UP:
        case KC_DOWN:
        case KC_DEL:
        case KC_BSPC:
        case KC_LSFT:
        case KC_RSFT:
            return true;
        default:
            return false;
    }
}

// ---- Describe the current tap-dance gesture ----
typedef enum {
    RCTL_DANCE_NONE,
    RCTL_DANCE_SINGLE_TAP,
    RCTL_DANCE_SINGLE_HOLD,
    RCTL_DANCE_DOUBLE_TAP,
} rctl_dance_step_t;

static rctl_dance_step_t rctl_stored_step = RCTL_DANCE_NONE;

static rctl_dance_step_t get_rctl_dance_step(tap_dance_state_t *state) {
    if (state->count == 1) {
        return state->pressed ? RCTL_DANCE_SINGLE_HOLD : RCTL_DANCE_SINGLE_TAP;
    } else if (state->count == 2) {
        return RCTL_DANCE_DOUBLE_TAP;
    }
    return RCTL_DANCE_NONE;
}

// ---- Tap-dance callbacks ----
static void rctl_td_finished(tap_dance_state_t *state, void *user_data) {
    rctl_stored_step = get_rctl_dance_step(state);
    switch (rctl_stored_step) {
        case RCTL_DANCE_SINGLE_TAP:
            tap_code(KC_RCTL);
            break;
        case RCTL_DANCE_SINGLE_HOLD:
            register_code(KC_RCTL);
            break;
        case RCTL_DANCE_DOUBLE_TAP:
            rctl_latch_active = true;
            register_code(KC_RCTL);
            break;
        default:
            break;
    }
}

static void rctl_td_reset(tap_dance_state_t *state, void *user_data) {
    switch (rctl_stored_step) {
        case RCTL_DANCE_SINGLE_HOLD:
            unregister_code(KC_RCTL);
            break;
        case RCTL_DANCE_DOUBLE_TAP:
            // Keep latched; will release in process_record
            break;
        default:
            break;
    }
}

// ---- Hook: release Ctrl when appropriate ----
bool td_rctl_process_record(uint16_t keycode, keyrecord_t *record) {
    if (rctl_latch_active && record->event.pressed) {
        if (keycode != KC_RCTL && !rctl_is_whitelisted(keycode)) {
            unregister_code(KC_RCTL);
            rctl_latch_active = false;
        }
    }
    return true;
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_LCTRL] = ACTION_TAP_DANCE_DOUBLE(KC_LCTL, KC_ESC),
    [TD_RCTRL] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, rctl_td_finished, rctl_td_reset),
    [TD_EN] = ACTION_TAP_DANCE_FN(td_en_finished),
    [TD_RU] = ACTION_TAP_DANCE_FN(td_ru_finished),
    [TD_LAYER_MO_OSL] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, layer_mo_osl_finished, layer_mo_osl_reset),
};

