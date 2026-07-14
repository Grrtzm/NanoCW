# Developer Guide

## Firmware modules

- `NanoCW.ino` — application setup and main loop
- `Config.h` — hardware pins and compile-time configuration
- `Encoder.*` — interrupt-driven rotary encoder and button input
- `KeyerEngine.*` — non-blocking keyer state machine
- `MorseDecoder.*` — Morse table, text buffer and word spacing
- `DisplayUi.*` — LCD menu and decoder display
- `SettingsStore.*` — EEPROM persistence
- `Sidetone.*` — audible sidetone control
- `KeyerTypes.h` — shared keyer types and settings

## Timing

The duration of one DIT is calculated as:

```text
DIT duration in milliseconds = 1200 / WPM
```

A DAH is three DIT periods. The element gap is one DIT, the character gap is
three DITs and the word gap is seven DITs.

## Serial protocol

Current output is intended for diagnostics rather than as a stable machine
protocol. Applications should not assume that the text format will remain
unchanged between firmware versions.

## Adding Morse characters

Extend `MORSE_TABLE` in `MorseDecoder.cpp`. Ensure that
`CODE_BUFFER_SIZE` is large enough for the longest sequence plus the null
terminator.
