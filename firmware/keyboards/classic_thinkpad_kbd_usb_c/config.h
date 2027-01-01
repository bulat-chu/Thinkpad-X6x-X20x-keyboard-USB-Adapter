// Copyright 2026 bulat-chu
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

// TrackPoint
#define TP_RESET_PIN GP29 // TP4-RESET, active HIGH
#define TP_RESET_PULSE_MS 20
#define PS2_MOUSE_INIT_DELAY 1000
#define PS2_MOUSE_USE_REMOTE_MODE
// #define PS2_MOUSE_SCROLL_BTN_MASK 0

#define USB_POLLING_INTERVAL_MS 1
#define TAPPING_TERM 200

// Debug build: add `-e CONSOLE_ENABLE=yes` to qmk compile (see readme.md).
// Raw PS/2 and HID dumps are very chatty; enable only if needed.
#ifdef CONSOLE_ENABLE
// #    define PS2_MOUSE_DEBUG_RAW
// #    define PS2_MOUSE_DEBUG_HID
#endif
