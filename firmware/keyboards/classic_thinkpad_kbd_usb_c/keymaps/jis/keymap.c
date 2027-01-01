// Copyright 2026 bulat-chu
// SPDX-License-Identifier: GPL-3.0-or-later

// Japanese (JIS) layout
// Only the key tables live here; Fn, Power, TrackPoint, NumLock and suspend
// are handled by the keyboard code (../../classic_thinkpad_kbd_usb_c.c).
//
// Row 8 holds keys outside the matrix: [8][0] = Fn, [8][1] = Power.

#include QMK_KEYBOARD_H
#include "keymap_japanese.h"

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    // Layer 0 — main JP
    [0] = {
    //       0           1           2           3           4           5           6           7           8           9           10          11          12          13          14          15
    /* 0 */ {KC_LALT,    KC_NO,      KC_UP,      KC_NO,      KC_NO,      KC_ESC,     KC_NO,      KC_NO,      KC_NO,      KC_F4,      KC_QUOT,    KC_G,       JP_HENK,    KC_F5,      KC_F6,      KC_H    },
    /* 1 */ {KC_NO,      KC_LCTL,    KC_HOME,    KC_NO,      KC_PGUP,    JP_ZKHK,    KC_INS,     KC_F1,      KC_DEL,     KC_F2,      KC_MINS,    KC_5,       KC_F8,      KC_F9,      JP_CIRC,    KC_6    },
    /* 2 */ {KC_NO,      KC_NO,      KC_NO,      KC_LSFT,    KC_NO,      KC_TAB,     KC_LGUI,    KC_CAPS,    KC_VOLD,    KC_F3,      JP_AT,      KC_T,       KC_F7,      KC_BSPC,    JP_LBRC,    KC_Y    },
    /* 3 */ {KC_SCRL,    KC_NO,      KC_NO,      KC_NO,      KC_LGUI,    KC_Q,       KC_NO,      KC_W,       KC_VOLU,    KC_E,       KC_P,       KC_R,       KC_O,       JP_YEN,     KC_I,       KC_U    },
    /* 4 */ {KC_RALT,    KC_NO,      KC_LEFT,    KC_NO,      KC_WFWD,    JP_MHEN,    KC_RGHT,    KC_NO,      KC_DOWN,    KC_NO,      KC_SLSH,    KC_B,       JP_KANA,    KC_SPC,     JP_BSLS,    KC_N    },
    /* 5 */ {KC_NO,      KC_RCTL,    KC_PAUS,    KC_RSFT,    KC_WBAK,    KC_Z,       KC_NO,      KC_X,       KC_F20,     KC_C,       JP_RBRC,    KC_V,       KC_DOT,     KC_ENT,     KC_COMM,    KC_M    },
    /* 6 */ {KC_PSCR,    KC_NO,      KC_END,     KC_NO,      KC_PGDN,    KC_1,       KC_F12,     KC_2,       KC_F11,     KC_3,       KC_0,       KC_4,       KC_9,       KC_F10,     KC_8,       KC_7    },
    /* 7 */ {KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_APP,     KC_A,       KC_NO,      KC_S,       KC_MUTE,    KC_D,       KC_SCLN,    KC_F,       KC_L,       KC_NO,      KC_K,       KC_J    },
    /* 8 */ {MO(2),      CK_POWER,   KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO   },
    },

    // Layer 1 — NumPad (follows the host NumLock state)
    [1] = {
    //       0           1           2           3           4           5           6           7           8           9           10          11          12          13          14          15
    /* 0 */ {KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS },
    /* 1 */ {KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS },
    /* 2 */ {KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_PENT,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS },
    /* 3 */ {NUM_TOG,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_PAST,    KC_TRNS,    KC_P6,      KC_TRNS,    KC_P5,      KC_P4   },
    /* 4 */ {KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_PPLS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS },
    /* 5 */ {KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_PDOT,    KC_TRNS,    KC_TRNS,    KC_P0   },
    /* 6 */ {KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_PSLS,    KC_TRNS,    KC_P9,      KC_TRNS,    KC_P8,      KC_P7   },
    /* 7 */ {KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_PMNS,    KC_TRNS,    KC_P3,      KC_TRNS,    KC_P2,      KC_P1   },
    /* 8 */ {KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS },
    },

    // Layer 2 — Fn (MO(2) on the Fn key). Keys not defined here fall through
    // to layer 0, so Fn + modifiers and other keys behave like normal keys.
    [2] = {
    //       0           1           2           3           4           5           6           7           8           9           10          11          12          13          14          15
    /* 0 */ {KC_TRNS,    KC_TRNS,    KC_MSTP,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    CK_LNCH1,   KC_SLEP,    KC_TRNS,    KC_TRNS,    KC_TRNS,    CK_RFKILL,  KC_TRNS,    KC_TRNS },
    /* 1 */ {KC_TRNS,    KC_TRNS,    KC_BRIU,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    CK_SCRSVR,  KC_TRNS,    KC_F17,     CK_TPDTOG,  KC_EJCT,    KC_TRNS,    KC_F18  },
    /* 2 */ {KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    CK_BATT,    KC_TRNS,    KC_TRNS,    CK_DISP,    KC_TRNS,    KC_TRNS,    KC_TRNS },
    /* 3 */ {NUM_TOG,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS },
    /* 4 */ {KC_TRNS,    KC_TRNS,    KC_MPRV,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_MNXT,    KC_TRNS,    KC_MPLY,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_WSCH,    KC_TRNS,    KC_TRNS },
    /* 5 */ {KC_TRNS,    KC_TRNS,    KC_BRK,     KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS },
    /* 6 */ {KC_SYRQ,    KC_TRNS,    KC_BRID,    KC_TRNS,    KC_TRNS,    KC_F13,     KC_TRNS,    KC_F14,     KC_TRNS,    KC_F15,     KC_TRNS,    KC_F16,     KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS },
    /* 7 */ {KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_F20,     KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS },
    /* 8 */ {KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS },
    },
};
// clang-format on
