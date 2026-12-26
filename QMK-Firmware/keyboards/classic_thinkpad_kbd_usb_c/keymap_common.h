#pragma once

// Code shared by all keymaps of this keyboard (Fn, power button, TrackPoint, suspend).
// Include it exactly once, from keymap.c. Only the key tables live in keymaps/*/keymap.c.

#include QMK_KEYBOARD_H
#include "gpio.h"
#include "host.h"

/*
 * ThinkPad X20x keyboard matrix
 * 8 rows (SENSE) x 16 cols (DRV)
 *
 * Layer 0 — main (JP or US ANSI, see keymaps/)
 * Layer 1 — NumPad (toggle via NUM_TOG, follows NumLock state)
 * Layer 2 — Fn (momentary, GP28 active HIGH)
 *
 * GP4  = Power (active LOW, INPUT_PULLUP) — wakes host from suspend
 * GP28 = Fn    (active HIGH, INPUT no pullup)
 * GP29 = TrackPoint RESET (active LOW, OUTPUT)
 * GP10 = TP DATA
 * GP11 = TP CLK
 * GP9  = LED CapsLock
 */

// ---------------------------------------------------------------------------
// Custom keycodes
// ---------------------------------------------------------------------------

static bool suspend_waiting_release = true;
static bool trackpoint_enabled = true;


// ---------------------------------------------------------------------------
// Debounce
// ---------------------------------------------------------------------------

#define TP_DEBOUNCE_MS 50
#define TP_BTN_COUNT   3

static uint8_t  tp_raw  = 0;
static uint8_t  tp_sent = 0;
static uint16_t tp_last_change[TP_BTN_COUNT];

static bool tp_debounce_update(void) {
    bool changed = false;
    for (uint8_t i = 0; i < TP_BTN_COUNT; i++) {
        uint8_t mask = 1 << i;
        if ((tp_raw & mask) != (tp_sent & mask) &&
            timer_elapsed(tp_last_change[i]) >= TP_DEBOUNCE_MS) {
            tp_sent = (tp_sent & ~mask) | (tp_raw & mask);
            tp_last_change[i] = timer_read();
            changed = true;
        }
    }
    return changed;
}
// ---------------------------------------------------------------------------




enum custom_keycodes {
    NUM_TOG = SAFE_RANGE,  // toggle NumLock + layer 1
    CK_SCRSVR,             // XF86ScreenSaver  consumer 0xA0
    CK_BATT,               // XF86Battery      consumer 0xF4
    CK_RFKILL,             // XF86RFKill       consumer 0xF6
    CK_DISP,               // XF86Display      consumer 0xEB
    CK_LNCH1,              // XF86Launch1      consumer 0x9C
    CK_TPDTOG,             // Touchpad Toggle  consumer 0xD4
//    CK_MICMT,              // Mic Mute Toggle  consumer 0xF8
};

// ---------------------------------------------------------------------------
// Initializtion
// ---------------------------------------------------------------------------
void keyboard_pre_init_user(void) {
    gpio_set_pin_output(GP29);
    gpio_write_pin_low(GP29);
    gpio_set_pin_input_high(GP28);
    gpio_set_pin_input_high(GP4);
}

void keyboard_post_init_user(void) {
    debug_enable = true;
    debug_mouse  = true;
}

// ---------------------------------------------------------------------------
// Fn → housekeeping
// ---------------------------------------------------------------------------
void housekeeping_task_user(void) {
    // TrackPoint
    if (tp_raw != tp_sent && tp_debounce_update()) {
        report_mouse_t r = {0};
        r.buttons = tp_sent;
        host_mouse_send(&r);
    }

    // Fn
    bool fn = !gpio_read_pin(GP28);             // active LOW (INPUT_PULLUP)
    if (fn) {
        if (!layer_state_is(2)) layer_on(2);
    } else {
        if (layer_state_is(2)) layer_off(2);
    }

    // Power button — длинное нажатие >1сек = KC_PWR, короткое = ничего
    static uint32_t power_timer = 0;
    static bool power_held = false;
    static bool power_fired = false;

    bool power = !gpio_read_pin(GP4);           // active LOW (INPUT_PULLUP

    if (power && !power_held) {
        power_held = true;
        power_fired = false;
        power_timer = timer_read32();
    } else if (power && power_held && !power_fired) {
        if (timer_elapsed32(power_timer) > 500) {
            // Длинное нажатие — отправляем KC_PWR
            tap_code(KC_PWR);                    //KC_PWR
            power_fired = true;
        }
    } else if (!power && power_held) {
        power_held = false;
        // Короткое нажатие — ничего (или можно добавить действие)
    }
}

// ---------------------------------------------------------------------------
// NumLock → layer 1 sync
// ---------------------------------------------------------------------------
bool led_update_user(led_t led_state) {
    if (led_state.num_lock) {
        layer_on(1);
    } else {
        layer_off(1);
    }
    return true;
}

// ---------------------------------------------------------------------------
// Suspend / wakeup
// ---------------------------------------------------------------------------
bool suspend_wakeup_condition_user(void) {
    bool fn_pressed    = !gpio_read_pin(GP28);
    bool power_pressed = !gpio_read_pin(GP4);

    if (suspend_waiting_release) {
        if (!fn_pressed && !power_pressed) {
            suspend_waiting_release = false;
        }
        return false;
    }

    return fn_pressed || power_pressed;
}

void suspend_wakeup_init_user(void) {
    suspend_waiting_release = true;
    wait_ms(300);
}

void suspend_power_down_user(void) {
    wait_ms(10);
}

// ---------------------------------------------------------------------------
// TrackPoint toggle
// ---------------------------------------------------------------------------
void ps2_mouse_moved_user(report_mouse_t *mouse_report) {
    tp_raw = mouse_report->buttons & 0x07;
    tp_debounce_update();
    mouse_report->buttons = tp_sent;

    if (!trackpoint_enabled) {
        mouse_report->x = 0;
        mouse_report->y = 0;
        mouse_report->v = 0;
        mouse_report->h = 0;
    }
}
// ---------------------------------------------------------------------------
// process_record_user — custom_keycodes + debug
// ---------------------------------------------------------------------------
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case NUM_TOG:
            if (record->event.pressed) tap_code(KC_NUM);
            return false;
        case CK_SCRSVR:
            if (record->event.pressed) host_consumer_send(0xA0);
            else host_consumer_send(0);
            return false;

        case CK_BATT:
            if (record->event.pressed) host_consumer_send(0xF4);
            else host_consumer_send(0);
            return false;

        case CK_RFKILL:
            if (record->event.pressed) host_consumer_send(0xF7);
            else host_consumer_send(0);
            return false;

        case CK_DISP:
            if (record->event.pressed) host_consumer_send(0xEB);
            else host_consumer_send(0);
            return false;

        case CK_LNCH1:
            if (record->event.pressed) host_consumer_send(0x9C);
            else host_consumer_send(0);
            return false;

//        case CK_TPDTOG:               //Toggle touchpad
//            if (record->event.pressed) host_consumer_send(0xD4);
//            else host_consumer_send(0);
//            return false;

        case CK_TPDTOG:                 //Toggle TrackPoint
            if (record->event.pressed) {
                trackpoint_enabled = !trackpoint_enabled;
//                host_consumer_send(0xD4);
//            } else {
//                host_consumer_send(0);
            }
            return false;


        default:
            if (record->event.pressed) {
                uprintf("KEY: row=%u col=%u kc=0x%04X\n",
                        record->event.key.row,
                        record->event.key.col,
                        keycode);
            }
            return true;
    }
}
