#include "DisplayUi.h"
#include "Config.h"
#include <stdio.h>
#include <string.h>

namespace {

byte alphaGlyph[8] = {
  B00000,
  B00000,
  B01101,
  B10010,
  B10010,
  B10010,
  B01101,
  B00000
};

byte omegaGlyph[8] = {
  B00000,
  B01110,
  B10001,
  B10001,
  B10001,
  B01010,
  B11011,
  B00000
};

byte checkGlyph[8] = {
  B00000,
  B00001,
  B00010,
  B10100,
  B01000,
  B00000,
  B00000,
  B00000
};

byte waitGlyph[8] = {
  B11111,
  B10001,
  B01010,
  B00100,
  B01010,
  B10001,
  B11111,
  B00000
};

byte backspaceGlyph[8] = {
  B00000,
  B00100,
  B01100,
  B11111,
  B01100,
  B00100,
  B00000,
  B00000
};
}

DisplayUi::DisplayUi(LiquidCrystal_I2C& lcd,
                     KeyerSettings& settings,
                     MorseDecoder& decoder,
                     Sidetone& sidetone)
  : _lcd(lcd),
    _settings(settings),
    _decoder(decoder),
    _sidetone(sidetone) {
}

void DisplayUi::begin() {

  delay(100);  // LCD rustig laten opstarten

  Wire.begin();
  delay(20);

  _lcd.init();
  _lcd.backlight();

  delay(20);
  _lcd.createChar(1, alphaGlyph);
  _lcd.createChar(2, omegaGlyph);
  _lcd.createChar(3, checkGlyph);
  _lcd.createChar(4, waitGlyph);
  _lcd.createChar(5, backspaceGlyph);

  _lcd.clear();
  delay(2);
  _lcd.clear();
  _lcd.home();

  delay(5);

  _lcd.setCursor(0, 0);
  printPadded("CW Keyer");

  _lcd.setCursor(0, 1);
  printPadded("Arduino Nano");

  _lastUiActivity = millis();
}

void DisplayUi::handleInput(int8_t encoderDelta, bool buttonPressed) {
  if (encoderDelta != 0) {
    _lastUiActivity = millis();
    _showMenu = true;

    if (_editMode) {
      changeValue(encoderDelta);
    } else {
      changeMenuItem(encoderDelta);
    }
  }

  if (buttonPressed) {
    _lastUiActivity = millis();
    _showMenu = true;
    _editMode = !_editMode;

    if (_editMode && _menuItem == MenuItem::TONE && _settings.sidetoneEnabled) {
      _sidetone.preview(350);
    }
  }
}

void DisplayUi::noteKeyingActivity() {
  if (!_editMode) {
    _showMenu = false;
  }
}

void DisplayUi::changeMenuItem(int8_t delta) {
  int value = static_cast<int>(_menuItem) + delta;
  const int count = static_cast<int>(MenuItem::COUNT);

  while (value < 0) {
    value += count;
  }
  while (value >= count) {
    value -= count;
  }

  _menuItem = static_cast<MenuItem>(value);
}

void DisplayUi::changeValue(int8_t delta) {
  switch (_menuItem) {
    case MenuItem::SPEED:
      {
        int value = static_cast<int>(_settings.wpm) + delta;
        value = constrain(value, static_cast<int>(MIN_WPM), static_cast<int>(MAX_WPM));
        _settings.wpm = static_cast<uint8_t>(value);
        break;
      }

    case MenuItem::MODE:
      {
        int value = static_cast<int>(_settings.mode) + delta;

        while (value < 0) {
          value += 3;
        }
        while (value >= 3) {
          value -= 3;
        }

        _settings.mode = static_cast<KeyerMode>(value);
        break;
      }

    case MenuItem::TONE:
      {
        int value =
          static_cast<int>(_settings.sidetoneHz)
          + static_cast<int>(delta) * 10;

        value = constrain(value, static_cast<int>(MIN_TONE_HZ), static_cast<int>(MAX_TONE_HZ));
        _settings.sidetoneHz = static_cast<uint16_t>(value);
        _sidetone.setFrequency(_settings.sidetoneHz);

        if (_settings.sidetoneEnabled) {
          _sidetone.preview(180);
        }
        break;
      }

    case MenuItem::PADDLE:
      _settings.paddleSwap = !_settings.paddleSwap;
      break;

    case MenuItem::SIDETONE:
      _settings.sidetoneEnabled = !_settings.sidetoneEnabled;
      _sidetone.setEnabled(_settings.sidetoneEnabled);

      if (_settings.sidetoneEnabled) {
        _sidetone.preview(250);
      }
      break;

    default:
      break;
  }
}

const char* DisplayUi::modeName() const {
  switch (_settings.mode) {
    case KeyerMode::IAMBIC_A:
      return "Iambic A";
    case KeyerMode::IAMBIC_B:
      return "Iambic B";
    case KeyerMode::ULTIMATIC:
      return "Ultimatic";
  }
  return "?";
}

void DisplayUi::printPadded(const char* text) {
  uint8_t count = 0;

  while (*text != '\0' && count < LCD_COLUMNS) {
    uint8_t value = static_cast<uint8_t>(*text++);

    if (value >= 1 && value <= 3) {
      _lcd.write(value);
    } else {
      _lcd.print(static_cast<char>(value));
    }

    ++count;
  }

  while (count < LCD_COLUMNS) {
    _lcd.print(' ');
    ++count;
  }
}

void DisplayUi::drawMenu() {
  char line1[LCD_COLUMNS + 1];
  char line2[LCD_COLUMNS + 1];

  const char* name = "";

  switch (_menuItem) {
    case MenuItem::SPEED: name = "Speed"; break;
    case MenuItem::MODE: name = "Mode"; break;
    case MenuItem::TONE: name = "Tone"; break;
    case MenuItem::PADDLE: name = "Paddle"; break;
    case MenuItem::SIDETONE: name = "Sidetone"; break;
    default: name = "?"; break;
  }

  snprintf(line1, sizeof(line1), "%c%s", _editMode ? '>' : ' ', name);

  switch (_menuItem) {
    case MenuItem::SPEED:
      snprintf(line2, sizeof(line2), "%u WPM", _settings.wpm);
      break;

    case MenuItem::MODE:
      snprintf(line2, sizeof(line2), "%s", modeName());
      break;

    case MenuItem::TONE:
      snprintf(line2, sizeof(line2), "%u Hz", _settings.sidetoneHz);
      break;

    case MenuItem::PADDLE:
      snprintf(line2, sizeof(line2), "%s",
               _settings.paddleSwap ? "Swapped" : "Normal");
      break;

    case MenuItem::SIDETONE:
      snprintf(line2, sizeof(line2), "%s",
               _settings.sidetoneEnabled ? "On" : "Off");
      break;

    default:
      line2[0] = '\0';
      break;
  }

  _lcd.setCursor(0, 0);
  printPadded(line1);
  _lcd.setCursor(0, 1);
  printPadded(line2);
}

void DisplayUi::drawText() {
  char line1[LCD_COLUMNS + 1] = "";
  char line2[LCD_COLUMNS + 1] = "";

  snprintf(line1, sizeof(line1), "%s", _decoder.currentCode());

  const char* text = _decoder.text();
  const size_t length = strlen(text);

  if (length > LCD_COLUMNS) {
    text += length - LCD_COLUMNS;
  }

  snprintf(line2, sizeof(line2), "%s", text);

  _lcd.setCursor(0, 0);
  printPadded(line1);
  _lcd.setCursor(0, 1);
  printPadded(line2);
}

void DisplayUi::update() {
  const uint32_t now = millis();

  if (!_editMode && (now - _lastUiActivity) > MENU_TIMEOUT_MS) {
    _showMenu = false;
  }

  if ((now - _lastDisplayRefresh) < DISPLAY_REFRESH_MS) {
    return;
  }

  _lastDisplayRefresh = now;

  if (_showMenu) {
    drawMenu();
  } else {
    drawText();
  }
}
