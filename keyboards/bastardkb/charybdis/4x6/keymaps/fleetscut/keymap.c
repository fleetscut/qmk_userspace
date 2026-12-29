/**
 * Copyright 2021 Charly Delay <charly@codesink.dev> (@0xcharly)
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

#ifdef CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_ENABLE
#    include "timer.h"
#endif // CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_ENABLE

// enum charybdis_keymap_layers {
//     LAYER_BASE = 0,
//     LAYER_LOWER,
//     LAYER_RAISE,
//     LAYER_POINTER,
// };

enum charybdis_keymap_layers {
    DHM = 0,
    FN,
    NUM,
    SYM,
    NAV,
    MOUSE,
};

enum custom_keycodes {
    DPI_RST = SAFE_RANGE, // reset pointer, sniping and drag-scroll speeds
    MS_BOTH,              // hold left and right mouse buttons together (for CAD)
};

/** \brief Automatically enable sniping-mode on the pointer layer. */
//#define CHARYBDIS_AUTO_SNIPING_ON_LAYER LAYER_POINTER
//#define CHARYBDIS_AUTO_SNIPING_ON_LAYER MOUSE

#ifdef CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_ENABLE
static uint16_t auto_pointer_layer_timer = 0;

#    ifndef CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_TIMEOUT_MS
#        define CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_TIMEOUT_MS 1000
#    endif // CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_TIMEOUT_MS

#    ifndef CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_THRESHOLD
#        define CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_THRESHOLD 8
#    endif // CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_THRESHOLD
#endif     // CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_ENABLE

#define LOWER MO(LAYER_LOWER)
#define RAISE MO(LAYER_RAISE)
// #define PT_Z LT(LAYER_POINTER, KC_Z)
//#define PT_SLSH LT(LAYER_POINTER, KC_SLSH)

#ifndef POINTING_DEVICE_ENABLE
#    define DRGSCRL KC_NO
#    define DPI_MOD KC_NO
#    define S_D_MOD KC_NO
#    define SNIPING KC_NO
#endif // !POINTING_DEVICE_ENABLE


#define SHFT_T LSFT_T(KC_T)
#define CTL_S LCTL_T(KC_S)
#define ALT_R LALT_T(KC_R)
#define GUI_A LGUI_T(KC_A)

#define SHFT_N RSFT_T(KC_N)
#define CTL_E RCTL_T(KC_E)
#define ALT_I RALT_T(KC_I)
#define GUI_O RGUI_T(KC_O)

#define NAV_SPC LT(NAV,KC_SPC)
#define SYM_ENT LT(SYM,KC_ENT)
#define NUM_BSPC LT(NUM,KC_BSPC)
#define FN_DEL LT(FN,KC_DEL)
#define MS_Z LT(MOUSE,KC_Z)
#define MS_SLSH LT(MOUSE,KC_SLSH)

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [DHM] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
        SNP_TOG,    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,       KC_6,    KC_7,    KC_8,    KC_9,    KC_0, DRG_TOG,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
        TG(MOUSE),    KC_Q,    KC_W,    KC_F,    KC_P,    KC_B,       KC_J,    KC_L,    KC_U,    KC_Y,    KC_QUOT, TG(MOUSE),
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       KC_DOWN,    GUI_A,    ALT_R,    CTL_S,    SHFT_T,    KC_G,       KC_M,    SHFT_N,    CTL_E,    ALT_I, GUI_O, KC_UP,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       KC_LEFT,    MS_Z,    KC_X,    KC_C,    KC_D,    KC_V,       KC_K,    KC_H, KC_COMM,  KC_DOT, MS_SLSH, KC_RIGHT,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                   KC_ESC, NAV_SPC,   KC_TAB,      SYM_ENT,  NUM_BSPC,
                                           MS_BTN1, MS_BTN2,     FN_DEL
  //                            ╰───────────────────────────╯ ╰──────────────────╯
  ),

 [FN] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
       KC_F12, KC_F1,   KC_F2, KC_F3,  KC_F4, KC_F5,    KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_PSCR,    XXXXXXX,   XXXXXXX,   XXXXXXX,   XXXXXXX, XXXXXXX, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_SCRL,    XXXXXXX,   KC_RSFT,   KC_RCTL,   KC_RALT, KC_RGUI, KC_PEQL,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_PAUSE,    XXXXXXX,   XXXXXXX,   XXXXXXX,   XXXXXXX, XXXXXXX, XXXXXXX,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  QK_BOOT, QK_REBOOT, EE_CLR,    XXXXXXX, _______,
                                           XXXXXXX, XXXXXXX,      XXXXXXX
  //                            ╰───────────────────────────╯ ╰──────────────────╯
  ),

 [NUM] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
       KC_TILD, KC_EXLM,   KC_AT, KC_HASH,  KC_DLR, KC_PERC,    KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_UNDS,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       XXXXXXX, KC_PLUS, KC_7, KC_8, KC_9, KC_EQL,    XXXXXXX,   XXXXXXX,   XXXXXXX,   XXXXXXX, XXXXXXX, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       XXXXXXX, KC_SCLN, KC_4, KC_5, KC_6, KC_COLON,    XXXXXXX,   KC_RSFT,   KC_RCTL,   KC_RALT, KC_RGUI, KC_PEQL,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      XXXXXXX, KC_GRV, KC_1, KC_2, KC_3, KC_BSLS,    XXXXXXX,   XXXXXXX,   XXXXXXX,   XXXXXXX, XXXXXXX, XXXXXXX,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  KC_DOT, KC_0, KC_MINS,    XXXXXXX, _______,
                                           XXXXXXX, XXXXXXX,      KC_P0
  //                            ╰───────────────────────────╯ ╰──────────────────╯
  ),

 [SYM] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
       KC_TILD, KC_EXLM,   KC_AT, KC_HASH,  KC_DLR, KC_PERC,    KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_UNDS,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       XXXXXXX, KC_LCBR, KC_AMPR, KC_ASTR, KC_TILDE, KC_RCBR,    XXXXXXX,   XXXXXXX,   XXXXXXX,   XXXXXXX, XXXXXXX, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       XXXXXXX, KC_LPRN, KC_DLR, KC_PERC, KC_CIRC, KC_RPRN,    XXXXXXX,   KC_RSFT,   KC_RCTL,   KC_RALT, KC_RGUI, KC_PEQL,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      XXXXXXX, KC_LBRC, KC_EXLM, KC_AT, KC_HASH, KC_RBRC,    XXXXXXX,   XXXXXXX,   XXXXXXX,   XXXXXXX, XXXXXXX, XXXXXXX,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  XXXXXXX, KC_PIPE, KC_UNDS,    XXXXXXX, _______,
                                           XXXXXXX, XXXXXXX,      KC_P0
  //                            ╰───────────────────────────╯ ╰──────────────────╯
  ),

 [NAV] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
       KC_TILD, KC_EXLM,   KC_AT, KC_HASH,  KC_DLR, KC_PERC,    KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_UNDS,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX,   XXXXXXX,   XXXXXXX,   XXXXXXX, XXXXXXX, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       XXXXXXX, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX,    KC_CAPS,   KC_LEFT,   KC_DOWN,   KC_UP, KC_RIGHT, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    KC_INS,   KC_HOME,   KC_PGDN,   KC_PGUP, KC_END, XXXXXXX,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, _______,
                                           XXXXXXX, XXXXXXX,      XXXXXXX
  //                            ╰───────────────────────────╯ ╰──────────────────╯
  ),

  [MOUSE] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
       _______,  EE_CLR, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, QK_BOOT,  EE_CLR,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       _______, XXXXXXX, XXXXXXX, DPI_RST, DPI_RMOD, DPI_MOD,    S_D_MOD, DPI_MOD, DPI_RST, XXXXXXX, XXXXXXX, _______,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       XXXXXXX, KC_LGUI, KC_LALT, KC_LCTL, S_D_RMOD, S_D_MOD,    XXXXXXX, KC_RSFT, KC_RCTL, KC_RALT, KC_RGUI, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       XXXXXXX, _______, DRGSCRL, SNIPING, DRG_TOG, SNP_TOG,    SNP_TOG, DRG_TOG, SNIPING, DRGSCRL, _______, XXXXXXX,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  MS_BTN3, MS_BOTH, XXXXXXX,    MS_BTN3, MS_BTN1,
                                           MS_BTN1, MS_BTN2,    MS_BTN2
  //                            ╰───────────────────────────╯ ╰──────────────────╯
  ),

  // [LAYER_RAISE] = LAYOUT(
  // // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
  //       KC_F12,   KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,      KC_F6,   KC_F7,   KC_F8,   KC_F9,  KC_F10,  KC_F11,
  // // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
  //      KC_MNXT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_VOLU,
  // // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
  //      KC_MPLY, KC_LEFT,   KC_UP, KC_DOWN, KC_RGHT, XXXXXXX,    XXXXXXX, KC_RSFT, KC_RCTL, KC_RALT, KC_RGUI, KC_MUTE,
  // // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
  //      KC_MPRV, KC_HOME, KC_PGUP, KC_PGDN,  KC_END, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_VOLD,
  // // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
  //                                 _______, _______, XXXXXXX,    _______, XXXXXXX,
  //                                          _______, _______,    XXXXXXX
  // //                            ╰───────────────────────────╯ ╰──────────────────╯
  // ),
  //
  // [LAYER_POINTER] = LAYOUT(
  // // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
  //      QK_BOOT,  EE_CLR, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, QK_BOOT,  EE_CLR,
  // // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
  //      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, DPI_MOD, S_D_MOD,    S_D_MOD, DPI_MOD, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  // // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
  //      XXXXXXX, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX,    XXXXXXX, KC_RSFT, KC_RCTL, KC_RALT, KC_RGUI, XXXXXXX,
  // // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
  //      XXXXXXX, _______, DRGSCRL, SNIPING, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, SNIPING, DRGSCRL, _______, XXXXXXX,
  // // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
  //                                 KC_BTN2, KC_BTN1, KC_BTN3,    KC_BTN3, KC_BTN1,
  //                                          XXXXXXX, KC_BTN2,    KC_BTN2
  // //                            ╰───────────────────────────╯ ╰──────────────────╯
  // ),
};
// clang-format on

#ifdef POINTING_DEVICE_ENABLE
#    ifdef CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_ENABLE
report_mouse_t pointing_device_task_user(report_mouse_t mouse_report) {
    if (abs(mouse_report.x) > CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_THRESHOLD || abs(mouse_report.y) > CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_THRESHOLD) {
        if (auto_pointer_layer_timer == 0) {
            layer_on(MOUSE);
#        ifdef RGB_MATRIX_ENABLE
            rgb_matrix_mode_noeeprom(RGB_MATRIX_NONE);
            rgb_matrix_sethsv_noeeprom(HSV_GREEN);
#        endif // RGB_MATRIX_ENABLE
        }
        auto_pointer_layer_timer = timer_read();
    }
    return mouse_report;
}

void matrix_scan_user(void) {
    if (auto_pointer_layer_timer != 0 && TIMER_DIFF_16(timer_read(), auto_pointer_layer_timer) >= CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_TIMEOUT_MS) {
        auto_pointer_layer_timer = 0;
        layer_off(MOUSE);
#        ifdef RGB_MATRIX_ENABLE
        rgb_matrix_mode_noeeprom(RGB_MATRIX_DEFAULT_MODE);
#        endif // RGB_MATRIX_ENABLE
    }
}
#    endif // CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_ENABLE

#    ifdef CHARYBDIS_AUTO_SNIPING_ON_LAYER
layer_state_t layer_state_set_user(layer_state_t state) {
    charybdis_set_pointer_sniping_enabled(layer_state_cmp(state, CHARYBDIS_AUTO_SNIPING_ON_LAYER));
    return state;
}
#    endif // CHARYBDIS_AUTO_SNIPING_ON_LAYER
#endif     // POINTING_DEVICE_ENABLE

#ifdef RGB_MATRIX_ENABLE
// Forward-declare this helper function since it is defined in rgb_matrix.c.
void rgb_matrix_update_pwm_buffers(void);
#endif

bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        // Keycodes that continue Caps Word, with shift applied.
        case KC_A ... KC_Z:
        //case KC_MINS:
            add_weak_mods(MOD_BIT(KC_LSFT));  // Apply shift to next key.
            return true;

        // Keycodes that continue Caps Word, without shifting.
        case KC_1 ... KC_0:
        case KC_BSPC:
        case KC_DEL:
        case KC_UNDS:
        case KC_MINS:
            return true;

        default:
            return false;  // Deactivate Caps Word.
    }
}


// Turn off Flow Tap, which the argos module enables at 150 ms. It makes
// home-row mods and layer-taps act as plain taps during fast typing.
// Delete this function to turn it back on.
bool is_flow_tap_key(uint16_t keycode) {
    return false;
}

#ifdef COMMUNITY_MODULE_BK_POINTING_DEVICE_ENABLE
// TODO: WORKAROUND - check whether this block can go after updating
// modules/bastardkb.
//
// Works around sniping and drag-scroll bugs in the bk_pointing_device module,
// last seen in Bastardkb/qmk_modules commit 3092023 (checked 2026-12-28):
//   1. Toggling sniping off with SNP_TOG leaves the pointer at half speed.
//      bkpd_mode_toggle_active() calls bkpd_mode_set_active(MODE_NORMAL), which
//      treats normal mode as a mode combined with sniping and sets
//      sniping_modifier_active.
//   2. Changing layers turns off drag-scroll, and leaves sniping at half speed
//      as above, because layer_state_set_bk_pointing_device() also sets
//      MODE_NORMAL. In the older firmware both stayed on across layers.
//   3. Not a bug, but the default sniping speed (500) is close to normal (700).
//
// To check if it is fixed:
//   - In bk_pointing_modes.c, see if bkpd_mode_set_active(MODE_NORMAL) still
//     sets sniping_modifier_active = true when the active mode is MODE_SNIPING.
//   - Or remove the SNP_TOG part of process_record_user() and all of
//     layer_state_set_user() below, flash, and press SNP_TOG twice. Then press
//     it once and tap a layer key. The pointer should return to full speed the
//     first time, and keep sniping the second time. Then turn on DRG_TOG and
//     change layers. It should keep scrolling.
// If all of that works, those two parts, mode_before_key, sniping_before_key
// and sniping_toggle() can go. Keep keyboard_post_init_user() if you still want
// the slower sniping speed, and everything related to DPI_RST and MS_BOTH.
#    include "bk_pointing_device.h"

#    define MODULE_SNIPING_DPI 500 // the module's default, close to its normal 700
#    define SNIPING_DPI 200        // what the older Charybdis firmware used

// Speeds that DPI_RST goes back to, along with SNIPING_DPI.
#    define NORMAL_DPI 700
#    define DRAGSCROLL_DPI 500

extern bool   sniping_modifier_active;        // from bk_pointing_modes.c
extern int8_t changing_dpi_settings_for_mode; // from bk_pointing_device.c

static void dpi_reset(void) {
    bkpd_mode_change_dpi(MODE_NORMAL, NORMAL_DPI);
    bkpd_mode_change_dpi(MODE_SNIPING, SNIPING_DPI);
    bkpd_mode_change_dpi(MODE_DRAGSCROLL, DRAGSCROLL_DPI);
    changing_dpi_settings_for_mode = MODE_NORMAL; // show the DPI bar on the LEDs
}

static void sniping_toggle(void) {
    if (bkpd_mode_is_sniping()) {
        bkpd_mode_release(MODE_SNIPING);
    } else {
        bkpd_mode_set_active(MODE_SNIPING);
    }
}

// Send both buttons in one report, so they go down and up at the same moment.
static void mouse_both_buttons(bool pressed) {
    const uint8_t  both   = MOUSE_BTN1 | MOUSE_BTN2;
    report_mouse_t report = pointing_device_get_report();
    if (pressed) {
        mousekey_on(MS_BTN1);
        mousekey_on(MS_BTN2);
        report.buttons |= both;
    } else {
        mousekey_off(MS_BTN1);
        mousekey_off(MS_BTN2);
        report.buttons &= ~both;
    }
    pointing_device_set_report(report);
    pointing_device_send();
}

// The mode in use when the latest key event started, for layer_state_set_user().
static uint8_t mode_before_key    = MODE_NORMAL;
static bool    sniping_before_key = false;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // This runs before the key can change the layer.
    mode_before_key    = bkpd_mode_get_active_id();
    sniping_before_key = sniping_modifier_active;

    if (keycode == MS_BOTH) {
        mouse_both_buttons(record->event.pressed);
        return false;
    }
    if (keycode == SNP_TOG) {
        if (record->event.pressed) {
            sniping_toggle();
        }
        return false; // skip the module's own toggle
    }
    if (keycode == DPI_RST) {
        if (record->event.pressed) {
            dpi_reset();
        }
        return false;
    }
    return true;
}

// The module drops to normal mode on every layer change. Go back to the mode
// that was on, such as drag-scroll or sniping, whether held or toggled.
layer_state_t layer_state_set_user(layer_state_t state) {
    if (bkpd_mode_get_active_id() == MODE_NORMAL) {
        sniping_modifier_active = false;
        bkpd_mode_set_active(mode_before_key);
        sniping_modifier_active = sniping_before_key;
        bkpd_mode_apply_dpi(mode_before_key);
    }
    return state;
}

// Replace the module's default sniping speed. Other values, set with
// S_D_MOD / S_D_RMOD, are kept.
void keyboard_post_init_user(void) {
    if (bkpd_mode_get_dpi(MODE_SNIPING) == MODULE_SNIPING_DPI) {
        bkpd_mode_change_dpi(MODE_SNIPING, SNIPING_DPI);
    }
}
#endif // COMMUNITY_MODULE_BK_POINTING_DEVICE_ENABLE
