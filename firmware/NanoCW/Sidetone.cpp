#include "Sidetone.h"

Sidetone::Sidetone(uint8_t pin) : _pin(pin) {
}

void Sidetone::begin() {
  pinMode(_pin, OUTPUT);
  noTone(_pin);
}

void Sidetone::setFrequency(uint16_t frequencyHz) {
  _frequencyHz = frequencyHz;
  apply();
}

void Sidetone::setEnabled(bool enabled) {
  _enabled = enabled;
  apply();
}

void Sidetone::keyDown() {
  _keyDown = true;
  apply();
}

void Sidetone::keyUp() {
  _keyDown = false;
  apply();
}

void Sidetone::preview(uint16_t durationMs) {
  _previewUntil = millis() + durationMs;
  apply();
}

void Sidetone::update() {
  apply();
}

void Sidetone::apply() {
  const bool previewActive =
      static_cast<int32_t>(_previewUntil - millis()) > 0;

  const bool shouldRun = _enabled && (_keyDown || previewActive);

  if (shouldRun) {
    tone(_pin, _frequencyHz);
    _toneRunning = true;
  } else if (_toneRunning) {
    noTone(_pin);
    _toneRunning = false;
  }
}
