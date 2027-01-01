# Classic ThinkPad Keyboard Adapter (X6x X20x X220) — QMK Firmware

A custom keyboard adapter based on the RP2040.

---

## Pin Mapping

### Keyboard Matrix X6x X20x

| QMK row | GPIO | Connector Signal |
|---------|------|------------------|
| 0       | GP0  | SENSE5           |
| 1       | GP1  | SENSE0           |
| 2       | GP2  | SENSE3           |
| 3       | GP3  | SENSE2           |
| 4       | GP5  | SENSE7           |
| 5       | GP6  | SENSE6           |
| 6       | GP7  | SENSE1           |
| 7       | GP8  | SENSE4           |

| QMK col | GPIO | Connector Signal |
|---------|------|------------------|
| 0       | GP12 | DRV13            |
| 1       | GP13 | DRV15            |
| 2       | GP14 | DRV12            |
| 3       | GP15 | DRV14            |
| 4       | GP16 | DRV11            |
| 5       | GP17 | DRV0             |
| 6       | GP18 | DRV9             |
| 7       | GP19 | DRV1             |
| 8       | GP20 | DRV10            |
| 9       | GP21 | DRV2             |
| 10      | GP22 | DRV7             |
| 11      | GP23 | DRV3             |
| 12      | GP24 | DRV6             |
| 13      | GP25 | DRV8             |
| 14      | GP26 | DRV5             |
| 15      | GP27 | DRV4             |

### Keys outside the matrix (matrix row 8, see `matrix.c`)

| Matrix | GPIO | Signal    | Notes                      |
|--------|------|-----------|----------------------------|
| [8][0] | GP28 | HOTKEY    | Fn, active LOW, pull-up    |
| [8][1] | GP4  | PWRSWITCH | Power, active LOW, pull-up |

Only these two keys wake the host from suspend, like on a ThinkPad.
This is done in `matrix.c`; QMK itself does not need to be patched.

### TrackPoint (PS/2 Bit-Banging)

| GPIO | Signal        |
|------|---------------|
| GP10 | TP4-DATA-3V3  |
| GP11 | TP4-CLK-3V3   |
| GP29 | TP4-RESET-3V3 (active HIGH, pulsed at start-up) |

### Other Connections

| GPIO | Function                        |
|------|---------------------------------|
| GP9  | LED-CAPS-LOCK (OUTPUT, active LOW) |

---

## Code layout

| File | Contents |
|------|----------|
| `keyboard.json` | USB IDs, pins, layout, custom keycodes (`NUM_TOG`, `CK_POWER`, `CK_SCRSVR`, ...) |
| `matrix.c` | Matrix scan, Fn/Power as row 8, wakeup only by Fn/Power |
| `classic_thinkpad_kbd_usb_c.c` | TrackPoint, Power long press, NumLock layer, Fn consumer keys, suspend |
| `keymaps/jis`, `keymaps/ansi` | Key tables only |

Custom keycodes are keyboard-level (`QK_KB_0`...), so they also work in VIA
(the VIA file lists them under *Custom*).

## Building

Built and tested against QMK `master` at commit `6edd6171` (2026-12-25).
Only this keyboard folder is needed: QMK itself is not modified.

### 1. Install QMK

```bash
python3 -m pip install --user qmk
qmk setup          # clones qmk_firmware to ~/qmk_firmware and installs the toolchain
qmk doctor
```

If QMK is already installed, update it:

```bash
cd ~/qmk_firmware
git pull
qmk git-submodule
```

### 2. Make sure QMK is clean

Older versions of this project replaced `platforms/suspend.c` inside QMK.
That is no longer needed: restore the original file and remove an old copy
of the keyboard folder (it may still hold `keymaps/default` and `keymap_common.h`).

```bash
cd ~/qmk_firmware
git checkout platforms/suspend.c
git status         # platforms/ must show no changes
rm -rf keyboards/classic_thinkpad_kbd_usb_c
```

### 3. Copy the keyboard folder, compile, flash

```bash
# From QMK-Firmware/keyboards/ of this repository
cp -r classic_thinkpad_kbd_usb_c ~/qmk_firmware/keyboards/

# Compile: Japanese (JIS) layout
qmk compile -kb classic_thinkpad_kbd_usb_c -km jis

# Compile: US ANSI layout (VIA enabled)
qmk compile -kb classic_thinkpad_kbd_usb_c -km ansi

# Optional check
qmk lint -kb classic_thinkpad_kbd_usb_c -km jis

# Flash (RP2040 in BOOTSEL mode), use -km ansi for US ANSI
qmk flash -kb classic_thinkpad_kbd_usb_c -km jis
```

The `.uf2` file is written to `~/qmk_firmware`. Instead of `qmk flash` you can
copy it to the `RPI-RP2` drive (see the main README).

After flashing a new US ANSI firmware, load `VIA/US_ANSI_Thinkpad-via-layout.json`
in VIA again (Settings → Show Design tab, then Design → Load). VIA key
remaps are reset when the firmware layout changes.

### Debug build

The default build has no HID console. To see key presses and TrackPoint
debug output with `qmk console`, build with the console enabled:

```bash
qmk compile -kb classic_thinkpad_kbd_usb_c -km jis -e CONSOLE_ENABLE=yes
```

The debug build logs every key press (row, column, keycode) to the console,
so do not use it as everyday firmware.

---
