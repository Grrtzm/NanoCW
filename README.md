# NanoCW

**An open-source Arduino Nano based electronic CW keyer and trainer**

![NanoCW front view](pictures/01_nanocw_front.png)

NanoCW is a compact electronic CW keyer and Morse trainer built around an Arduino Nano 3.0, a 16×2 I²C LCD, a rotary encoder and a passive electromagnetic buzzer.

The project supports Iambic A, Iambic B and Ultimatic keying. It generates correctly timed DIT and DAH elements, provides an adjustable sidetone and decodes the generated Morse code to text on the LCD and over USB serial.

The current hardware is intended for training and experimentation. A transmitter keying interface is not yet fitted.

## Features

- Curtis Iambic A
- Curtis Iambic B
- Ultimatic
- Adjustable speed from 5 to 45 WPM
- Adjustable sidetone from 300 to 1200 Hz
- 16×2 LCD with PCF8574 I²C interface
- EC11 rotary encoder with push switch
- Paddle swap
- Morse decoding to the LCD
- USB serial output at 115200 baud
- Automatic word spacing
- EEPROM storage of settings
- Support for letters, digits, punctuation and selected prosigns
- Parametric OpenSCAD enclosure

## Why an Arduino Nano?

The Arduino Nano was selected mainly for practical reasons:

- several boards were already available;
- it operates at 5 V, like the LCD module;
- it provides sufficient I/O for the project;
- it is inexpensive and easy to replace;
- it is widely supported by the Arduino ecosystem.

It is not claimed to be the only or technically optimal controller for a CW keyer, but it is a convenient and reproducible choice.

## Hardware

![NanoCW internal construction](pictures/02_nanocw_inside.jpg)

### Bill of materials

| Quantity | Component | Specification / notes |
|---:|---|---|
| 1 | Microcontroller | Arduino Nano 3.0 compatible board, ATmega328P, Micro-USB |
| 1 | Display | LCD1602 with PCF8574T I²C backpack |
| 1 | Rotary encoder | EC11S-20CC-12.5F, 20 detents, integrated push switch |
| 1 | Encoder knob | 6 mm shaft, approximately 15 × 17 mm |
| 1 | Passive buzzer | Electromagnetic type, approximately 12 × 8.5 mm, 8 Ω or 16 Ω |
| 1 | Series resistor | Approximately 100 Ω for the buzzer |
| 1 | Paddle connector | PJ-324M-compatible 3.5 mm TRS PCB socket |
| 1 | Dual-lever paddle | External paddle; see attribution below |
| 1 set | Enclosure | 3D printed from the included OpenSCAD design |
| as required | Wiring and fasteners | Jumper wire, screws, nuts and washers |

The component descriptions are generic. Supplier links are deliberately omitted because equivalent parts are available from many vendors.

### Pin assignment

| Arduino Nano pin | Function |
|---|---|
| D2 | Encoder A |
| D3 | Encoder B |
| D4 | DIT paddle |
| D5 | DAH paddle |
| D6 | Encoder push switch |
| D9 | Sidetone output |
| D13 | Reserved key output |
| A4 | LCD SDA |
| A5 | LCD SCL |
| 5V | LCD supply |
| GND | LCD, encoder, buzzer and paddle common |

The 3.5 mm TRS paddle input uses:

| TRS contact | Function |
|---|---|
| Tip | DIT |
| Ring | DAH |
| Sleeve | Common / GND |

DIT and DAH can be exchanged in the menu.

## User interface

Rotate the encoder to select a menu item. Press the encoder to enter or leave edit mode.

Available settings:

- Speed
- Keyer mode
- Sidetone frequency
- Paddle orientation
- Sidetone on/off

After a short period without menu activity, the LCD returns to decoder mode.

## EEPROM

The following settings are restored after power-up:

- WPM
- Keyer mode
- Sidetone frequency
- Paddle orientation
- Sidetone state

Writes are delayed until approximately 1.5 seconds after the last change to reduce EEPROM wear.

## Morse decoder

The first LCD line shows the current sequence of dots and dashes. The second line shows decoded text.

A character is decoded after a three-DIT character gap. A space is inserted after a seven-DIT word gap.

### Supported punctuation

| Character | Morse |
|---|---|
| `.` | `.-.-.-` |
| `,` | `--..--` |
| `?` | `..--..` |
| `'` | `.----.` |
| `/` | `-..-.` |
| `:` | `---...` |
| `;` | `-.-.-.` |
| `+` | `.-.-.` |
| `-` | `-....-` |
| `=` | `-...-` |
| `@` | `.--.-.` |

### Supported prosigns

| Function | Morse | LCD action |
|---|---|---|
| Starting signal | `-.-.-` | Displays α |
| End of work | `...-.-` | Displays Ω |
| Error | `........` | Removes the previously decoded character |

## Serial output

The serial interface uses **115200 baud, 8N1**.

Example:

```text
ELEMENT -
ELEMENT .
ELEMENT -
ELEMENT .
CHAR C MORSE -.-.
SPACE
PROSIGN END
```

## Firmware

The Arduino sketch is located in:

```text
firmware/NanoCW/
```

Open `firmware/NanoCW/NanoCW.ino` in the Arduino IDE.

Required library:

- `LiquidCrystal_I2C`

The Arduino `EEPROM` and `Wire` libraries are supplied with the AVR core.

## Enclosure

The NanoCW enclosure was designed in OpenSCAD. The source files are located in:

```text
enclosure/OpenSCAD/
```

The design includes mounting features for the LCD, Arduino Nano, encoder, buzzer and paddle socket. Component dimensions can be adjusted in the source files.

STL files can be generated with OpenSCAD and placed in:

```text
enclosure/STL/
```

![NanoCW and paddle](pictures/03_nanocw_complete.jpg)

## Paddle attribution

![Dual-lever paddle](pictures/04_paddle.jpg)

The paddle shown in the photographs is **not an original NanoCW design**.

It is based on:

- **CW morse key**
- Designed by **Gazzzza**
- Thingiverse: <https://www.thingiverse.com/thing:6952007>

The paddle files are not redistributed in this repository. Download them from the original Thingiverse page and observe the license specified there.

## Current limitations

- No isolated transmitter keying interface is fitted.
- D13 is reserved in the firmware but should not be connected directly to a transmitter without a suitable transistor or optocoupler interface.
- NanoCW currently functions primarily as a keyer, sidetone generator and training decoder.

## Repository structure

```text
NanoCW/
├── README.md
├── LICENSE
├── CHANGELOG.md
├── CONTRIBUTING.md
├── .gitignore
├── firmware/
│   └── NanoCW/
├── enclosure/
│   ├── OpenSCAD/
│   └── STL/
├── pictures/
└── docs/
    ├── Assembly.md
    ├── BOM.md
    ├── DeveloperGuide.md
    └── UserGuide.md
```

## License

The NanoCW firmware, documentation and original enclosure source files are released under the MIT License.

Third-party designs, including the external paddle, remain subject to their own licenses and are not relicensed by this repository.

## Repository

<https://github.com/Grrtzm/NanoCW>
