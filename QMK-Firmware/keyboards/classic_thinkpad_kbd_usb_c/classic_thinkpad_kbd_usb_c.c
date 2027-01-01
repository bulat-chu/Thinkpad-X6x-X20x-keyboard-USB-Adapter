// Copyright 2026 bulat-chu
// SPDX-License-Identifier: GPL-2.0-or-later

/*
 * Keyboard-level code shared by all keymaps:
 *   - TrackPoint reset, button debounce and on/off toggle
 *   - Power key (long press = KC_PWR)
 *   - NumLock -> NumPad layer
 *   - custom Consumer keys for the ThinkPad Fn keys
 *   - suspend / wakeup (together with matrix.c)
 *
 * Keymaps can still add their own *_user() hooks, except
 * ps2_mouse_moved_user(), which QMK offers at user level only and is used here.
 */

#include QMK_KEYBOARD_H
#include "host.h"

// Power key: hold longer than this to send KC_PWR; a short press does nothing.
#ifndef POWER_HOLD_MS
#    define POWER_HOLD_MS 500
#endif

// TrackPoint buttons
#define TP_DEBOUNCE_MS 50
#define TP_BTN_COUNT 3
#define TP_BTN_MASK 0x07

// ---------------------------------------------------------------------------
// Init
// ---------------------------------------------------------------------------

void keyboard_pre_init_kb(void) {
    // TrackPoint RESET is active HIGH (GP29 -> BSS138 level shifter -> TP RESET).
    // Give the TrackPoint a reset pulse, then release it; QMK initialises the
    // PS/2 mouse after PS2_MOUSE_INIT_DELAY.
    gpio_set_pin_output(TP_RESET_PIN);
    gpio_write_pin_high(TP_RESET_PIN);
    wait_ms(TP_RESET_PULSE_MS);
    gpio_write_pin_low(TP_RESET_PIN);

    keyboard_pre_init_user();
}

void keyboard_post_init_kb(void) {
#ifdef CONSOLE_ENABLE
    debug_enable = true;
    debug_mouse  = true;
#endif
    keyboard_post_init_user();
}

// ---------------------------------------------------------------------------
// TrackPoint: button debounce + on/off toggle
// ---------------------------------------------------------------------------

static bool     trackpoint_enabled = true;
static uint8_t  tp_raw             = 0;
static uint8_t  tp_sent            = 0;
static uint32_t tp_last_change[TP_BTN_COUNT];

// A button change is accepted at once, but no sooner than TP_DEBOUNCE_MS
// after the previous accepted change of that button. A change that came too
// early is sent later by housekeeping_task_kb().
static bool tp_debounce_update(void) {
    bool changed = false;
    for (uint8_t i = 0; i < TP_BTN_COUNT; i++) {
        uint8_t mask = 1 << i;
        if ((tp_raw & mask) != (tp_sent & mask) && timer_elapsed32(tp_last_change[i]) >= TP_DEBOUNCE_MS) {
            tp_sent           = (tp_sent & ~mask) | (tp_raw & mask);
            tp_last_change[i] = timer_read32();
            changed           = true;
        }
    }
    return changed;
}

void ps2_mouse_moved_user(report_mouse_t *mouse_report) {
    tp_raw = mouse_report->buttons & TP_BTN_MASK;
    tp_debounce_update();
    mouse_report->buttons = (mouse_report->buttons & ~TP_BTN_MASK) | tp_sent;

    if (!trackpoint_enabled) {
        mouse_report->x = 0;
        mouse_report->y = 0;
        mouse_report->v = 0;
        mouse_report->h = 0;
    }
}

// ---------------------------------------------------------------------------
// Power key
// ---------------------------------------------------------------------------

static bool     power_held  = false;
static bool     power_fired = false;
static uint32_t power_timer = 0;

// ---------------------------------------------------------------------------
// Housekeeping: delayed TrackPoint button changes, Power long press
// ---------------------------------------------------------------------------

void housekeeping_task_kb(void) {
    if (tp_raw != tp_sent && tp_debounce_update()) {
        report_mouse_t r = {0};
        r.buttons        = tp_sent;
        host_mouse_send(&r);
    }

    if (power_held && !power_fired && timer_elapsed32(power_timer) > POWER_HOLD_MS) {
        tap_code(KC_PWR);
        power_fired = true;
    }

    housekeeping_task_user();
}

// ---------------------------------------------------------------------------
// NumLock -> NumPad layer
// ---------------------------------------------------------------------------

bool led_update_kb(led_t led_state) {
    if (led_state.num_lock) {
        layer_on(TP_LAYER_NUMPAD);
    } else {
        layer_off(TP_LAYER_NUMPAD);
    }

    bool res = led_update_user(led_state);
    if (res) {
        led_update_ports(led_state); // CapsLock LED from keyboard.json
    }
    return res;
}

// ---------------------------------------------------------------------------
// Suspend / wakeup
// ---------------------------------------------------------------------------

void suspend_power_down_kb(void) {
    // Called repeatedly while the host is suspended.
    tp_matrix_set_suspended(true);
    suspend_power_down_user();
}

void suspend_wakeup_init_kb(void) {
    tp_matrix_set_suspended(false);

    // QMK ignores both the press and the release of the key that woke the
    // host. If Fn or Power was already held when the host went to sleep
    // (Fn+F4, a long Power press), its release is never seen: reset them.
    layer_off(TP_LAYER_FN);
    power_held  = false;
    power_fired = false;

    suspend_wakeup_init_user();
}

// ---------------------------------------------------------------------------
// Custom keycodes (declared in keyboard.json)
// ---------------------------------------------------------------------------

// Send a Consumer usage that QMK has no keycode for. On release, clear the
// report only if it still holds our usage, so a consumer key pressed in the
// meantime (e.g. volume) is not cut off.
static void consumer_key(uint16_t usage, bool pressed) {
    if (pressed) {
        host_consumer_send(usage);
    } else if (host_last_consumer_usage() == usage) {
        host_consumer_send(0);
    }
}

bool process_record_kb(uint16_t keycode, keyrecord_t *record) {
    bool pressed = record->event.pressed;

#ifdef CONSOLE_ENABLE
    if (pressed) {
        uprintf("KEY: row=%u col=%u kc=0x%04X\n", record->event.key.row, record->event.key.col, keycode);
    }
#endif

    if (!process_record_user(keycode, record)) {
        return false;
    }

    switch (keycode) {
        case NUM_TOG:
            if (pressed) tap_code(KC_NUM);
            return false;

        case CK_POWER:
            power_held = pressed;
            if (pressed) {
                power_fired = false;
                power_timer = timer_read32();
            }
            return false;

        case CK_SCRSVR: // XF86ScreenSaver
            consumer_key(0x0A0, pressed);
            return false;
        case CK_BATT: // XF86Battery
            consumer_key(0x0F4, pressed);
            return false;
        case CK_RFKILL: // XF86RFKill
            consumer_key(0x0F7, pressed);
            return false;
        case CK_DISP: // XF86Display
            consumer_key(0x0EB, pressed);
            return false;
        case CK_LNCH1: // XF86Launch1 (ThinkVantage)
            consumer_key(0x09C, pressed);
            return false;

        case CK_TPDTOG:
            if (pressed) trackpoint_enabled = !trackpoint_enabled;
            return false;

        default:
            return true;
    }
}
