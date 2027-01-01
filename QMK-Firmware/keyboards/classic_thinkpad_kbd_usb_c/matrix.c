// Copyright 2026 bulat-chu
// SPDX-License-Identifier: GPL-2.0-or-later

/*
 * Custom "lite" matrix for the ThinkPad X6x/X20x keyboard adapter.
 *
 * Rows 0..7 — the keyboard matrix itself (8 SENSE x 16 DRV), scanned exactly
 *             like QMK's stock COL2ROW matrix: a row pin is driven LOW, the
 *             16 column pins (INPUT_PULLUP) are read.
 * Row  8    — keys that are not part of the matrix:
 *               col 0 = Fn    (GP28, active LOW, INPUT_PULLUP)
 *               col 1 = Power (GP4,  active LOW, INPUT_PULLUP)
 *
 * Having Fn and Power in the matrix lets them use normal QMK keycodes
 * (MO(), debounce, wakeup-key suppression) and removes the need to patch
 * QMK's platforms/suspend.c.
 *
 * While the host is suspended only row 8 is reported, so the stock QMK
 * suspend_wakeup_condition() wakes the host by Fn or Power only, the way
 * a ThinkPad does. A key that is still held when suspend starts (e.g. Fn
 * after Fn+F4) must be released before it can wake the host.
 */

#include "quantum.h"
#include "matrix.h"
#include "classic_thinkpad_kbd_usb_c.h"

#define KEY_ROWS 8
#define EXTRA_ROW 8

_Static_assert(MATRIX_ROWS == KEY_ROWS + 1, "matrix_size.rows must be 9");
_Static_assert(MATRIX_COLS == 16, "matrix_size.cols must be 16");

static const pin_t row_pins[KEY_ROWS]    = {GP0, GP1, GP2, GP3, GP5, GP6, GP7, GP8};
static const pin_t col_pins[MATRIX_COLS] = {GP12, GP13, GP14, GP15, GP16, GP17, GP18, GP19,
                                            GP20, GP21, GP22, GP23, GP24, GP25, GP26, GP27};

static volatile bool host_suspended      = false;
static bool          wakeup_needs_release = false;

void tp_matrix_set_suspended(bool suspended) {
    if (suspended && !host_suspended) {
        // Just entered suspend: ignore Fn/Power until they are released once.
        wakeup_needs_release = true;
    }
    host_suspended = suspended;
}

static inline void select_row(uint8_t row) {
    ATOMIC_BLOCK_FORCEON {
        gpio_set_pin_output(row_pins[row]);
        gpio_write_pin_low(row_pins[row]);
    }
}

static inline void unselect_row(uint8_t row) {
    ATOMIC_BLOCK_FORCEON {
        gpio_set_pin_input_high(row_pins[row]);
    }
}

void matrix_init_custom(void) {
    for (uint8_t r = 0; r < KEY_ROWS; r++) {
        unselect_row(r);
    }
    for (uint8_t c = 0; c < MATRIX_COLS; c++) {
        gpio_set_pin_input_high(col_pins[c]);
    }
    gpio_set_pin_input_high(TP_FN_PIN);
    gpio_set_pin_input_high(TP_POWER_PIN);
}

static matrix_row_t read_extra_row(void) {
    matrix_row_t row = 0;
    if (!gpio_read_pin(TP_FN_PIN)) row |= (matrix_row_t)1 << TP_FN_COL;
    if (!gpio_read_pin(TP_POWER_PIN)) row |= (matrix_row_t)1 << TP_POWER_COL;
    return row;
}

bool matrix_scan_custom(matrix_row_t current_matrix[]) {
    bool changed = false;

    for (uint8_t r = 0; r < KEY_ROWS; r++) {
        matrix_row_t value = 0;

        if (!host_suspended) {
            select_row(r);
            matrix_output_select_delay();
            for (uint8_t c = 0; c < MATRIX_COLS; c++) {
                if (!gpio_read_pin(col_pins[c])) {
                    value |= (matrix_row_t)1 << c;
                }
            }
            unselect_row(r);
            matrix_output_unselect_delay(r, value != 0);
        }

        if (current_matrix[r] != value) {
            current_matrix[r] = value;
            changed           = true;
        }
    }

    matrix_row_t extra = read_extra_row();
    if (host_suspended && wakeup_needs_release) {
        if (extra == 0) {
            wakeup_needs_release = false;
        }
        extra = 0;
    }
    if (current_matrix[EXTRA_ROW] != extra) {
        current_matrix[EXTRA_ROW] = extra;
        changed                   = true;
    }

    return changed;
}
