/* Copyright 2025 @ BorisTestov
 *
 * Custom low power mode configuration
 * Enables wake-up on any key press instead of just space bar
 */

#include "quantum.h"

#ifdef LK_WIRELESS_ENABLE

extern pin_t pins_row[MATRIX_ROWS];
extern pin_t pins_col[MATRIX_COLS];

// Override matrix_lpm to enable wake-up on all keys
void matrix_lpm(void) {
    // Stop ADC
    adcStop(&ADCD1);

#ifdef HC164_DS
    setPinInputLow(HC164_DS);
#endif
#ifdef HC164_CP
    setPinInputLow(HC164_CP);
#endif
#ifdef HC164_MR
    setPinInputLow(HC164_MR);
#endif

#ifdef ANALOG_MATRIX_POWER_PIN
    writePin(ANALOG_MATRIX_POWER_PIN, !ANALOG_MATRIX_POWER_ENABLE_LEVEL);
#endif

#ifdef ANALOG_MATRIX_WAKEUP_PIN
    palEnableLineEvent(ANALOG_MATRIX_WAKEUP_PIN, PAL_EVENT_MODE_FALLING_EDGE);
#endif

    // Enable all matrix row pins as wake-up sources (any key can wake)
    pin_t pins_row_local[MATRIX_ROWS] = MATRIX_ROW_PINS;
    for (uint8_t x = 0; x < MATRIX_ROWS; x++) {
        if (pins_row_local[x] != NO_PIN) {
            palEnableLineEvent(pins_row_local[x], PAL_EVENT_MODE_BOTH_EDGES);
        }
    }

    // Pull all columns low to detect any key press
    pin_t pins_col_local[MATRIX_COLS] = MATRIX_COL_PINS;
    for (uint8_t i = 0; i < MATRIX_COLS; i++) {
        if (pins_col_local[i] != NO_PIN) {
            setPinOutput(pins_col_local[i]);
            writePinLow(pins_col_local[i]);
        }
    }
}

#endif // LK_WIRELESS_ENABLE
