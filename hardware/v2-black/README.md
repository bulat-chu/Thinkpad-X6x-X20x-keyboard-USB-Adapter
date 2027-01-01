# PCB v2 (Black)

Current revision of the adapter.

| File | Contents |
|------|----------|
| `schematic.pdf` | Schematic (2026-10-27) |
| `bom.xlsx` | Bill of materials |
| `gerber.zip` | Gerber and drill files for PCB manufacturing |
| `easyeda/` | EasyEDA Pro project |

## Changes from [v1 (Green)](../v1-green)

1. Added easier way to disable a MIC-MUTE-LED for Xx20/Xx30 or Tx10/Tx20/Tx30 series keyboard (desolder red on the picture).

2. Added easier way to change a POWER button input/output for X220 series keyboard (marked as VOL-LED 1 2 3). 

(pin "1" connected to LED-VOL-MUTE in keyboard connector. pin "2" connected to RP2040 GPIO4. pin "3" connected to PWRSWITCH on keyboard connector and "PWR SW" pad on PCB)

3. Fixed internal +3V3 connection (in the Green version it was fixed with a soldered wire)

4. Added dedicated USB pads

5. Changed RP2040 debug pads to one sided instead of double sided.

## How to

1. Disable a MIC-MUTE-LED for Xx20/Xx30 or Tx10/Tx20/Tx30 series keyboard:
   - desolder Red on the picture
2. Light up Power LED forever when power exists:
   - Make a bridge between lower pin of R10 and the ground. For example, pin4 of SPI-flash (pins are marked Blue on the picture) 
3. Make Power button working if you using keyboard as casual (external) USB keyboard:
   - Make a bridge between pin "2" and pin "3" (marked Green on the picture)
4. Make VOL-MUTE-LED functional. (But if you do it the Power button became unfunctional in casual (external) USB keyboard "mode", Power button will work only if you connect it to laptop's or PC's power button header/pins using "PWR SW" pad on this adapter) 
   - Make a bridge between pin "1" and pin "2" (marked Yellow on the picture)
 
Also you can use pin "2" (between Yellow and Green) as GPIO (GPIO4). For example, connect here lower pin of R10 (Power LED) and control power led on the Xx20/Xx30 or Tx10/Tx20/Tx30 series keyboards. QMK code modification required for it.

<img width="1116" height="1179" alt="IMG_20261127_232023_1_1_1" src="https://github.com/user-attachments/assets/14f19677-1527-4812-8add-b23c57f7f790" />

