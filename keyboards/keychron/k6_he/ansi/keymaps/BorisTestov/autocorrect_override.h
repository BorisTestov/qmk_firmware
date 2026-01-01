#include "quantum.h"

bool apply_autocorrect(uint8_t backspaces, const char *str, char *typo, char *correct) {
    // Save current modifier state
    uint8_t saved_mods    = get_mods();
    uint8_t saved_os_mods = get_oneshot_mods();

    // Remove Shift only, so injected text won't be capitalized
    del_mods(MOD_MASK_SHIFT);
    clear_oneshot_mods();        // clear one-shot Shift too
    send_keyboard_report();

    // Erase the typo
    for (uint8_t i = 0; i < backspaces; ++i) {
        tap_code(KC_BSPC);
    }

    // Send the correction (ASCII only; reads from PROGMEM)
    send_string_P(str);

    // Restore modifiers
    set_mods(saved_mods);
    set_oneshot_mods(saved_os_mods);
    send_keyboard_report();

    // We handled the output; skip the default handler
    return false;
}
