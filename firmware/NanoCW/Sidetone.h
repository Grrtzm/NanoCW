#pragma once
#include <Arduino.h>

class Sidetone {
public:
  explicit Sidetone(uint8_t pin);

  void begin();
  void setFrequency(uint16_t frequencyHz);
  void setEnabled(bool enabled);

  void keyDown();
  void keyUp();
  void preview(uint16_t durationMs);
  void update();

private:
  void apply();

  uint8_t _pin;
  uint16_t _frequencyHz = 700;
  bool _enabled = true;
  bool _keyDown = false;
  uint32_t _previewUntil = 0;
  bool _toneRunning = false;
};
