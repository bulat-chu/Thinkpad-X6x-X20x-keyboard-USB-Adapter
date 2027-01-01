# Keyboard matrix (X6x / X20x)

Physical position of every key and its place in the QMK matrix (`[row][col]`),
as used in `firmware/keyboards/classic_thinkpad_kbd_usb_c/keymaps/*/keymap.c`.

- Keys are listed row by row, left to right, as on the keyboard.
- **Main** is the JIS label. The US ANSI keymap uses the same positions, except:
  the JIS-only keys listed below are unused in ANSI, and ANSI has `\` at `[7][13]`
  (see the table of row 4).
- **Fn** and **NumPad** show the function printed on the ThinkPad keyboard (empty = none).
  What the firmware actually sends is defined in the keymaps and may differ.
- Fn and Power are not part of the keyboard matrix; the firmware reports them as row 8:
  `[8][0]` = Fn (GP28), `[8][1]` = Power (GP4, the laptop power button).

JP-specific keys: Hankaku/Zenkaku `[1][5]`, Muhenkan `[4][5]`, Henkan `[0][12]`,
Katakana/Hiragana `[4][12]`, Yen `[3][13]`, `]` `[5][10]`, `\` `[4][14]`. ThinkVantage is `[0][8]`.

## Row 1 — Esc, volume, ThinkVantage, PrtSc/ScrLk/Pause, Ins/Home/PgUp

| Matrix | Main | Fn | NumPad |
|--------|------|----|--------|
| `[0][5]` | ESC |  |  |
| `[7][8]` | Mute |  |  |
| `[5][8]` | Mic Mute |  |  |
| `[2][8]` | VolDn |  |  |
| `[3][8]` | VolUp |  |  |
| `[0][8]` | ThinkVantage |  |  |
| `[6][0]` | PrtSc | SysRq |  |
| `[3][0]` | ScrLk | NumLk | NumLk |
| `[5][2]` | Pause | Break |  |
| `[1][6]` | Insert |  |  |
| `[1][2]` | Home | Screen Brightness Up |  |
| `[1][4]` | PgUp | ThinkLight |  |

## Row 2 — F1…F12, Delete/End/PgDn

| Matrix | Main | Fn | NumPad |
|--------|------|----|--------|
| `[1][7]` | F1 |  |  |
| `[1][9]` | F2 | Screen Lock |  |
| `[2][9]` | F3 | Battery |  |
| `[0][9]` | F4 | Sleep |  |
| `[0][13]` | F5 | Airplane Mode on/off |  |
| `[0][14]` | F6 |  |  |
| `[2][12]` | F7 | Display management |  |
| `[1][12]` | F8 | TrackPoint/touchpad |  |
| `[1][13]` | F9 | Media Eject |  |
| `[6][13]` | F10 |  |  |
| `[6][8]` | F11 |  |  |
| `[6][6]` | F12 | Hibernate |  |
| `[1][8]` | Delete |  |  |
| `[6][2]` | End | Screen Brightness Down |  |
| `[6][4]` | PgDn |  |  |

## Row 3 — number row

| Matrix | Main | Fn | NumPad |
|--------|------|----|--------|
| `[1][5]` | Hankaku/Zenkaku |  |  |
| `[6][5]` | 1 |  |  |
| `[6][7]` | 2 |  |  |
| `[6][9]` | 3 |  |  |
| `[6][11]` | 4 |  |  |
| `[1][11]` | 5 |  |  |
| `[1][15]` | 6 |  |  |
| `[6][15]` | 7 |  | NumPad 7 |
| `[6][14]` | 8 |  | NumPad 8 |
| `[6][12]` | 9 |  | NumPad 9 |
| `[6][10]` | 0 |  | NumPad / |
| `[1][10]` | - |  |  |
| `[1][14]` | ^ |  |  |
| `[3][13]` | ¥ |  |  |
| `[2][13]` | Backspace |  |  |

## Row 4 — Tab, QWERTY

| Matrix | Main | Fn | NumPad |
|--------|------|----|--------|
| `[2][5]` | Tab |  |  |
| `[3][5]` | q |  |  |
| `[3][7]` | w |  |  |
| `[3][9]` | e |  |  |
| `[3][11]` | r |  |  |
| `[2][11]` | t |  |  |
| `[2][15]` | y |  |  |
| `[3][15]` | u |  | NumPad 4 |
| `[3][14]` | i |  | NumPad 5 |
| `[3][12]` | o |  | NumPad 6 |
| `[3][10]` | p |  | NumPad * |
| `[2][10]` | @ |  | NumPad Enter |
| `[2][14]` | [ |  |  |
| `[7][13]` | *(ANSI only: `\`)* |  |  |
| `[5][13]` | Enter |  |  |

## Row 5 — CapsLock, ASDF

| Matrix | Main | Fn | NumPad |
|--------|------|----|--------|
| `[2][7]` | CapsLock |  |  |
| `[7][5]` | a |  |  |
| `[7][7]` | s |  |  |
| `[7][9]` | d |  |  |
| `[7][11]` | f |  |  |
| `[0][11]` | g |  |  |
| `[0][15]` | h |  |  |
| `[7][15]` | j |  | NumPad 1 |
| `[7][14]` | k |  | NumPad 2 |
| `[7][12]` | l |  | NumPad 3 |
| `[7][10]` | ; |  | NumPad - |
| `[0][10]` | : |  |  |
| `[5][10]` | ] |  |  |

## Row 6 — Shift, ZXCV

| Matrix | Main | Fn | NumPad |
|--------|------|----|--------|
| `[2][3]` | L_Shift |  |  |
| `[5][5]` | z |  |  |
| `[5][7]` | x |  |  |
| `[5][9]` | c |  |  |
| `[5][11]` | v |  |  |
| `[4][11]` | b |  |  |
| `[4][15]` | n |  |  |
| `[5][15]` | m |  | NumPad 0 |
| `[5][14]` | , |  |  |
| `[5][12]` | . |  | NumPad . |
| `[4][10]` | / |  | NumPad + |
| `[4][14]` | \\ |  |  |
| `[5][3]` | R_Shift |  |  |

## Row 7 — modifiers, space, arrows

| Matrix | Main | Fn | NumPad |
|--------|------|----|--------|
| `[8][0]` | Fn |  |  |
| `[1][1]` | L_Ctrl |  |  |
| `[3][4]` | Windows/Super *(JIS)* |  |  |
| `[2][6]` | Windows/Super *(ANSI)* |  |  |
| `[0][0]` | L_Alt |  |  |
| `[4][5]` | Muhenkan |  |  |
| `[4][13]` | Space | Search |  |
| `[0][12]` | Henkan |  |  |
| `[4][12]` | Katakana/Hiragana/Romaji |  |  |
| `[4][0]` | R_Alt |  |  |
| `[7][4]` | Program (Menu) |  |  |
| `[5][1]` | R_Ctrl |  |  |
| `[5][4]` | Browser Back |  |  |
| `[0][2]` | Up | Media Stop |  |
| `[4][4]` | Browser Forward |  |  |
| `[4][6]` | Right | Media Next |  |
| `[4][8]` | Down | Media Play/Pause |  |
| `[4][2]` | Left | Media Previous |  |
