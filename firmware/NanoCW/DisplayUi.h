#pragma once
#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include "KeyerTypes.h"
#include "MorseDecoder.h"
#include "Sidetone.h"

class DisplayUi {
public:
  DisplayUi(LiquidCrystal_I2C& lcd,
            KeyerSettings& settings,
            MorseDecoder& decoder,
            Sidetone& sidetone);

  void begin();
  void handleInput(int8_t encoderDelta, bool buttonPressed);
  void noteKeyingActivity();
  void update();

private:
  enum class MenuItem : uint8_t {
    SPEED = 0,
    MODE,
    TONE,
    PADDLE,
    SIDETONE,
    COUNT
  };

  void changeMenuItem(int8_t delta);
  void changeValue(int8_t delta);
  void drawMenu();
  void drawText();
  void printPadded(const char* text);
  const char* modeName() const;

  LiquidCrystal_I2C& _lcd;
  KeyerSettings& _settings;
  MorseDecoder& _decoder;
  Sidetone& _sidetone;

  MenuItem _menuItem = MenuItem::SPEED;
  bool _editMode = false;
  bool _showMenu = true;

  uint32_t _lastUiActivity = 0;
  uint32_t _lastDisplayRefresh = 0;
};
