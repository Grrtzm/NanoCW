#include "Encoder.h"
#include "Config.h"

namespace {
const int8_t ENCODER_TABLE[16] = {
  0, -1, 1, 0,
  1, 0, 0, -1,
  -1, 0, 0, 1,
  0, 1, -1, 0
};
}

Encoder* Encoder::_instance = nullptr;

Encoder::Encoder(uint8_t pinA, uint8_t pinB, uint8_t pinSwitch)
  : _pinA(pinA), _pinB(pinB), _pinSwitch(pinSwitch) {
}

void Encoder::begin() {
  pinMode(_pinA, INPUT_PULLUP);
  pinMode(_pinB, INPUT_PULLUP);
  pinMode(_pinSwitch, INPUT_PULLUP);

  _previousEncoderState =
    (static_cast<uint8_t>(digitalRead(_pinA)) << 1)
    | static_cast<uint8_t>(digitalRead(_pinB));

  _buttonStableState = digitalRead(_pinSwitch);
  _buttonPreviousReading = _buttonStableState;

  _instance = this;

  const int interruptA = digitalPinToInterrupt(_pinA);
  const int interruptB = digitalPinToInterrupt(_pinB);

  if (interruptA != NOT_AN_INTERRUPT) {
    attachInterrupt(interruptA, Encoder::isrA, CHANGE);
  }

  if (interruptB != NOT_AN_INTERRUPT) {
    attachInterrupt(interruptB, Encoder::isrB, CHANGE);
  }
}

void Encoder::isrA() {
  if (_instance != nullptr) {
    _instance->handleInterrupt();
  }
}

void Encoder::isrB() {
  if (_instance != nullptr) {
    _instance->handleInterrupt();
  }
}

void Encoder::handleInterrupt() {
  const uint32_t nowUs = micros();

  // Short glitch filter. The Gray-code table below takes care of
  // switch contact bounce by ignoring invalid encode sequences.
  if (ENCODER_DEBOUNCE_US > 0 && static_cast<uint32_t>(nowUs - _lastInterruptUs) < ENCODER_DEBOUNCE_US) {
    return;
  }

  _lastInterruptUs = nowUs;

  const uint8_t currentState =
    (static_cast<uint8_t>(digitalRead(_pinA)) << 1)
    | static_cast<uint8_t>(digitalRead(_pinB));

  const uint8_t transition =
    static_cast<uint8_t>((_previousEncoderState << 2) | currentState);

  _previousEncoderState = currentState;
  _encoderAccumulator += ENCODER_TABLE[transition];

  if (_encoderAccumulator >= ENCODER_TRANSITIONS_PER_STEP) {
    ++_delta;
    _encoderAccumulator -= ENCODER_TRANSITIONS_PER_STEP;
  } else if (_encoderAccumulator <= -ENCODER_TRANSITIONS_PER_STEP) {
    --_delta;
    _encoderAccumulator += ENCODER_TRANSITIONS_PER_STEP;
  }
}

void Encoder::update() {
  const uint32_t now = millis();

  int16_t pendingSteps;

  noInterrupts();
  pendingSteps = _pendingSteps;
  _pendingSteps = 0;
  interrupts();

  if (pendingSteps != 0) {
    const uint32_t elapsed = now - _lastStepAt;
    int8_t multiplier = 1;

    if (_lastStepAt != 0) {
      if (elapsed <= ENCODER_FAST_MS) {
        multiplier = ENCODER_FAST_MULTIPLIER;
      } else if (elapsed <= ENCODER_MEDIUM_MS) {
        multiplier = ENCODER_MEDIUM_MULTIPLIER;
      }
    }

    const int16_t newDelta =
      static_cast<int16_t>(_delta)
      + pendingSteps * multiplier;

    _delta = static_cast<int8_t>(constrain(newDelta, -100, 100));
    _lastStepAt = now;
  }

  // Switch debounce is time based in the main loop.
  const bool reading = digitalRead(_pinSwitch);

  if (reading != _buttonPreviousReading) {
    _buttonPreviousReading = reading;
    _buttonChangedAt = now;
  }

  if ((now - _buttonChangedAt) >= BUTTON_DEBOUNCE_MS && reading != _buttonStableState) {
    _buttonStableState = reading;

    if (_buttonStableState == LOW) {
      _buttonPressEvent = true;
    }
  }
}

int8_t Encoder::takeDelta() {
  const int8_t result = _delta;
  _delta = 0;
  return result;
}

bool Encoder::takeButtonPress() {
  const bool result = _buttonPressEvent;
  _buttonPressEvent = false;
  return result;
}
