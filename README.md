### ThinkPad X6x/X20x Keyboard USB-C Adapter

This adapter is based on the RP2040 microcontroller and supports QMK firmware.

JIS and US ANSI layouts are supported.

Available to purchase on [`tindie`](https://www.tindie.com/products/43186)


**1. Firmware**

Ready-to-flash firmware is on the [**Releases**](https://github.com/bulat-chu/Thinkpad-X6x-X20x-keyboard-USB-Adapter/releases/latest) page:

* [`Thinkpad-X6x-X20x-keyboard-USB-Adapter-JIS.uf2`](https://github.com/bulat-chu/Thinkpad-X6x-X20x-keyboard-USB-Adapter/releases/latest/download/Thinkpad-X6x-X20x-keyboard-USB-Adapter-JIS.uf2) — Japanese (JIS) layout
* [`Thinkpad-X6x-X20x-keyboard-USB-Adapter-ANSI.uf2`](https://github.com/bulat-chu/Thinkpad-X6x-X20x-keyboard-USB-Adapter/releases/latest/download/Thinkpad-X6x-X20x-keyboard-USB-Adapter-ANSI.uf2) — US ANSI layout, VIA enabled, with its [`VIA layout file`](firmware/via/US_ANSI_Thinkpad-via-layout.json)
* `…-debug.uf2` — the same with a debug console (see [Hints](#2-flashing-new-qmk-firmware))

ThinkPad-like wakeup (only Fn or Power wake the computer) is built into the keyboard code; QMK itself does not need to be patched.

QMK source: [`firmware/keyboards/classic_thinkpad_kbd_usb_c`](firmware/keyboards/classic_thinkpad_kbd_usb_c). To build it yourself in a clean QMK, see the [firmware readme](firmware/keyboards/classic_thinkpad_kbd_usb_c/readme.md#building).

To create your own keyboard layout, edit `keymaps/jis/keymap.c` or `keymaps/ansi/keymap.c`: they hold only the key tables. The position of every key in the matrix is listed in [`docs/matrix.md`](docs/matrix.md), the RP2040 pins in [`docs/pinout.md`](docs/pinout.md). Matrix row 8 holds the keys outside the matrix: `[8][0]` = Fn, `[8][1]` = Power.

**2. Schematics and PCB files (Gerber + BOM + EasyEDA)**

[`hardware/`](hardware/): [`v2-black`](hardware/v2-black) (current) and [`v1-green`](hardware/v1-green).


## Repository layout

| Folder | Contents |
|--------|----------|
| [`firmware/keyboards/`](firmware/keyboards) | QMK keyboard folder, copied into `qmk_firmware/keyboards/` |
| [`firmware/via/`](firmware/via) | VIA layout file for the US ANSI firmware |
| [`hardware/`](hardware) | Schematics, BOM and Gerber files of each PCB revision |
| [`docs/`](docs) | Pin mapping, key matrix, photos |
| [`host/linux/`](host/linux) | hwdb file for Linux |

Firmware binaries (`.uf2`) are not stored in the repository: they are attached to [Releases](https://github.com/bulat-chu/Thinkpad-X6x-X20x-keyboard-USB-Adapter/releases).


## Photos

<img width="3323" height="2467" alt="IMG_20261026_195923_1" src="https://github.com/user-attachments/assets/77983ad7-2e72-4ed1-8c8a-e2a483acea3c" />
<img width="3938" height="2141" alt="IMG_20261026_201020_1" src="https://github.com/user-attachments/assets/010f44a9-ec19-4114-89ca-d163ca009c7b" />

More photos: [`docs/images/`](docs/images).


## Hints

### 1. If HID keys not working

Linux:

1. Download [`Linux-HWDB file`](host/linux/99-thinkpad-x20x-kbd-usb-c.hwdb)

2. And put it into `/etc/udev/hwdb.d/`

3. Update hwdb:
`sudo systemd-hwdb update`
`sudo udevadm trigger`

Windows:
?

### 2. Flashing new QMK firmware

To flash a new firmware (`.uf2` file from [Releases](https://github.com/bulat-chu/Thinkpad-X6x-X20x-keyboard-USB-Adapter/releases/latest)):

1. Unplug the adapter from USB.
2. Press and hold the **CS# (Flash)** button on the adapter.
3. Plug the adapter into a USB port.
4. Release the button.
5. Copy the `.uf2` file to the `RPI-RP2` drive that appears. The firmware will be flashed automatically, and the adapter will reboot.
6. To check which key sends what, flash the `…-debug.uf2` firmware (or a [debug build](firmware/keyboards/classic_thinkpad_kbd_usb_c/readme.md#debug-build)), run and press any button:

```bash
qmk console
```

The release firmware has no console: it would log every key press.

### 3. Direct USB cable connection

You can connect a USB cable directly to the board using the following pads:

* `D-`
* `D+`
* `PWR (+5V)`
* `GND`

On Green PCB these pads are marked with arrows on the PCB.

On Black PCB these pads are marked on the back side of the PCB.

### 4. Direct power button connection

Connect the laptop's power button cable to the `PWR SW` and `GND` pads.

On Green PCB these pads are marked with arrows on the PCB.

On Black PCB these pads are marked on the back side of the PCB.

**Note:** `PWR SW` is **active low**. Pressing the keyboard power button shorts the `PWR SW` pad to `GND`.

Depending on the laptop model, the `PWR SW` pad may have approximately 3.3 V present even when the adapter is connected and the button is not pressed.
If required, you can replace the 0 Ω resistor next to the PWR SW pad with a resistor of a different value.

### 5. Other connection features

for [Black PCB](hardware/v2-black)
