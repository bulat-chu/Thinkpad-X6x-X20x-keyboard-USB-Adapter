# Classic ThinkPad Keyboard Adapter (X6x X20x) — QMK Firmware

A custom keyboard adapter based on the RP2040.

---

## Pin Mapping

See [`docs/pinout.md`](https://github.com/bulat-chu/Thinkpad-X6x-X20x-keyboard-USB-Adapter/blob/main/docs/pinout.md)
and the key matrix in [`docs/matrix.md`](https://github.com/bulat-chu/Thinkpad-X6x-X20x-keyboard-USB-Adapter/blob/main/docs/matrix.md).
Fn and Power are matrix row 8: `[8][0]` = Fn (GP28), `[8][1]` = Power (GP4).

## Code layout

| File | Contents |
|------|----------|
| `keyboard.json` | USB IDs, pins, layout, custom keycodes (`NUM_TOG`, `CK_POWER`, `CK_SCRSVR`, ...) |
| `matrix.c` | Matrix scan, Fn/Power as row 8, wakeup only by Fn/Power |
| `classic_thinkpad_kbd_usb_c.c` | TrackPoint, Power long press, NumLock layer, Fn consumer keys, suspend |
| `keymaps/jis`, `keymaps/ansi` | Key tables only |

Custom keycodes are keyboard-level (`QK_KB_0`...), so they also work in VIA
(the VIA files list them under *Custom*).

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
# From firmware/keyboards/ of this repository
cp -r classic_thinkpad_kbd_usb_c ~/qmk_firmware/keyboards/

# Compile: Japanese (JIS) layout (VIA enabled)
qmk compile -kb classic_thinkpad_kbd_usb_c -km jis

# Compile: US ANSI layout (VIA enabled)
qmk compile -kb classic_thinkpad_kbd_usb_c -km ansi

# Optional check
qmk lint -kb classic_thinkpad_kbd_usb_c -km jis

# Flash (RP2040 in BOOTSEL mode), use -km ansi for US ANSI
qmk flash -kb classic_thinkpad_kbd_usb_c -km jis
```

The `.uf2` file is written to `~/qmk_firmware`. To get the same file names as
on the Releases page, add `-e TARGET=...`:

```bash
qmk compile -kb classic_thinkpad_kbd_usb_c -km jis  -e TARGET=Thinkpad-X6x-X20x-keyboard-USB-Adapter-JIS
qmk compile -kb classic_thinkpad_kbd_usb_c -km ansi -e TARGET=Thinkpad-X6x-X20x-keyboard-USB-Adapter-ANSI
``` Instead of `qmk flash` you can
copy it to the `RPI-RP2` drive (see the main README).

After flashing a new firmware, load the matching VIA file in VIA again
(Settings → Show Design tab, then Design → Load):
`firmware/via/JIS_Thinkpad-via-layout.json` or
`firmware/via/US_ANSI_Thinkpad-via-layout.json`. VIA key remaps are reset
when the firmware layout changes.

Notes on VIA:

- Both firmwares have the same USB ID, and VIA keeps one definition per ID:
  loading the JIS file replaces the ANSI one and vice versa.
- The VIA files use `"vendorId": "0x0FEED"` on purpose. VIA refuses the
  placeholder ID `0xFEED` by name, while `0x0FEED` is parsed as the same
  number, so the file still matches the firmware. Do not "fix" it to `0xFEED`.
- VIA keeps the keymap in EEPROM and resets it only when the firmware build
  *date* changes. After flashing a firmware built on the same day as the
  previous one, the old keymap stays. To reset the EEPROM, hold the key at
  matrix `[0][0]` (Left Alt) while plugging the adapter in (Bootmagic); the
  adapter then also enters the bootloader (`RPI-RP2` drive), so unplug it and
  plug it in again.

### Debug build

The default build has no HID console. To see key presses and TrackPoint
debug output with `qmk console`, build with the console enabled:

```bash
qmk compile -kb classic_thinkpad_kbd_usb_c -km jis -e CONSOLE_ENABLE=yes
```

The debug build logs every key press (row, column, keycode) to the console,
so do not use it as everyday firmware.

---
