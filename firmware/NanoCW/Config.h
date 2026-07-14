#pragma once
#include <Arduino.h>

// ---------------- Hardware ----------------
constexpr uint8_t PIN_DIT     = 4;
constexpr uint8_t PIN_DAH     = 5;
constexpr uint8_t PIN_ENC_A   = 2;
constexpr uint8_t PIN_ENC_B   = 3;
constexpr uint8_t PIN_ENC_SW  = 6;
constexpr uint8_t PIN_AUDIO   = 9;
constexpr uint8_t PIN_KEY_OUT = 13;

// Veel 16x2 I2C-modules gebruiken 0x27; soms is dit 0x3F.
constexpr uint8_t LCD_ADDRESS = 0x27;
constexpr uint8_t LCD_COLUMNS = 16;
constexpr uint8_t LCD_ROWS    = 2;

constexpr uint32_t SERIAL_BAUD = 115200;

// ---------------- UI ----------------
constexpr uint16_t DISPLAY_REFRESH_MS = 50;
constexpr uint16_t MENU_TIMEOUT_MS    = 3000;
constexpr uint16_t BUTTON_DEBOUNCE_MS = 50;

// ---------------- Keyer ----------------
constexpr uint8_t MIN_WPM = 5;
constexpr uint8_t MAX_WPM = 45;
constexpr uint16_t MIN_TONE_HZ = 300;
constexpr uint16_t MAX_TONE_HZ = 1200;

// ---------------- Encoder ----------------
// Korte interrupt-glitchfilter; Gray-code validatie doet de rest.
constexpr uint16_t ENCODER_DEBOUNCE_US = 30;
constexpr int8_t ENCODER_TRANSITIONS_PER_STEP = 4;
constexpr uint16_t ENCODER_FAST_MS = 80;
constexpr uint16_t ENCODER_MEDIUM_MS = 180;
constexpr int8_t ENCODER_FAST_MULTIPLIER = 1;
constexpr int8_t ENCODER_MEDIUM_MULTIPLIER = 1;

