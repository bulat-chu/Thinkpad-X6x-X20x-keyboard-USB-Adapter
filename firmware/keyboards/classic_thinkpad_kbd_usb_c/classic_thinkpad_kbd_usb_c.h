// Copyright 2026 bulat-chu
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <stdbool.h>

/*
 * Shared by all keymaps (keymaps/jis, keymaps/ansi). The keymaps hold only
 * the key tables; Fn, Power, TrackPoint, NumLock and suspend handling live
 * in classic_thinkpad_kbd_usb_c.c and matrix.c.
 *
 * Custom keycodes (NUM_TOG, CK_POWER, CK_SCRSVR, ...) are declared in
 * keyboard.json, so they are QK_KB_0... and VIA can show them by name.
 *
 * Layers expected by the keyboard code:
 *   0 — main layout
 *   1 — NumPad, follows the host NumLock state
 *   2 — Fn, MO(2) on the Fn key [8][0]
 */

#define TP_LAYER_NUMPAD 1
#define TP_LAYER_FN 2

// Keys outside the matrix, reported as matrix row 8 (see matrix.c)
#define TP_FN_PIN GP28    // HOTKEY, active LOW, INPUT_PULLUP
#define TP_POWER_PIN GP4  // PWRSWITCH, active LOW, INPUT_PULLUP
#define TP_FN_COL 0
#define TP_POWER_COL 1

// Tell the matrix scanner whether the host is suspended.
// While suspended only Fn / Power are scanned (they wake the host).
void tp_matrix_set_suspended(bool suspended);
