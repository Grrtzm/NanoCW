#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#include "Config.h"
#include "KeyerTypes.h"
#include "Encoder.h"
#include "Sidetone.h"
#include "KeyerEngine.h"
#include "MorseDecoder.h"
#include "DisplayUi.h"
#include "SettingsStore.h"

LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);

KeyerSettings settings;
Encoder encoder(PIN_ENC_A, PIN_ENC_B, PIN_ENC_SW);
Sidetone sidetone(PIN_AUDIO);
KeyerEngine keyer(
  PIN_DIT,
  PIN_DAH,
  PIN_KEY_OUT,
  sidetone,
  settings);
MorseDecoder decoder;
DisplayUi displayUi(lcd, settings, decoder, sidetone);
SettingsStore settingsStore;

void setup() {
  Serial.begin(SERIAL_BAUD);

  // Eerst EEPROM laden, daarna pas de hardware met deze waarden instellen.
  settingsStore.begin(settings);

  encoder.begin();
  sidetone.begin();
  sidetone.setFrequency(settings.sidetoneHz);
  sidetone.setEnabled(settings.sidetoneEnabled);

  keyer.begin();
  displayUi.begin();

  Serial.println(F("CW Keyer ready"));
  Serial.println(F("Serial format: ELEMENT ., CHAR A MORSE .-, SPACE"));
}

void loop() {
  encoder.update();

  const int8_t encoderDelta = encoder.takeDelta();
  const bool buttonPressed = encoder.takeButtonPress();
  displayUi.handleInput(encoderDelta, buttonPressed);

  keyer.update();

  if (keyer.isBusy() || keyer.paddlesPressed()) {
    displayUi.noteKeyingActivity();
  }

  ElementType element;
  while (keyer.takeCompletedElement(element)) {
    decoder.addElement(element, keyer.lastKeyUpTime());

    Serial.print(F("ELEMENT "));
    Serial.println(element == ElementType::DIT ? '.' : '-');
  }

  decoder.update(
    keyer.isBusy(),
    keyer.paddlesPressed(),
    settings.wpm);

  char decodedCharacter;
  char decodedCode[10];

  if (decoder.takeDecodedCharacter(
        decodedCharacter,
        decodedCode,
        sizeof(decodedCode))) {

    switch (static_cast<MorseSpecial>(decodedCharacter)) {
      case MorseSpecial::Start:
        Serial.print(F("PROSIGN START MORSE "));
        Serial.println(decodedCode);
        break;

      case MorseSpecial::End:
        Serial.print(F("PROSIGN END MORSE "));
        Serial.println(decodedCode);
        break;

      case MorseSpecial::Understood:
        Serial.print(F("PROSIGN UNDERSTOOD "));
        Serial.println(decodedCode);
        break;

      case MorseSpecial::Wait:
        Serial.print(F("PROSIGN WAIT "));
        Serial.println(decodedCode);
        break;

      case MorseSpecial::Error:
        Serial.println(F("BACKSPACE"));
        break;

      default:
        break;
    }
  }

  if (decoder.takeWordSpace()) {
    Serial.println(F("SPACE"));
  }

  sidetone.update();
  displayUi.update();
  settingsStore.update(settings);
}
