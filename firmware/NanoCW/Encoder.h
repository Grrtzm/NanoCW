#pragma once
#include <Arduino.h>

class Encoder {
public:
  Encoder(uint8_t pinA, uint8_t pinB, uint8_t pinSwitch);

  void begin();
  void update();

  int8_t takeDelta();
  bool takeButtonPress();

private:
  static Encoder* _instance;
  static void isrA();
  static void isrB();

  void handleInterrupt();

  uint8_t _pinA;
  uint8_t _pinB;
  uint8_t _pinSwitch;

  volatile uint8_t _previousEncoderState = 0;
  volatile int8_t _encoderAccumulator = 0;
  volatile int16_t _pendingSteps = 0;
  volatile uint32_t _lastInterruptUs = 0;

  int8_t _delta = 0;
  uint32_t _lastStepAt = 0;

  bool _buttonStableState = HIGH;
  bool _buttonPreviousReading = HIGH;
  uint32_t _buttonChangedAt = 0;
  bool _buttonPressEvent = false;
};
