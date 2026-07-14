#pragma once
#include <Arduino.h>
#include "KeyerTypes.h"
#include "Sidetone.h"

class KeyerEngine {
public:
  KeyerEngine(uint8_t ditPin,
              uint8_t dahPin,
              uint8_t keyOutputPin,
              Sidetone& sidetone,
              KeyerSettings& settings);

  void begin();
  void update();

  bool isBusy() const;
  bool paddlesPressed() const;

  bool takeCompletedElement(ElementType& element);
  uint32_t lastKeyUpTime() const;

private:
  enum class State : uint8_t {
    IDLE,
    KEY_DOWN,
    ELEMENT_GAP
  };

  bool readDit() const;
  bool readDah() const;
  void samplePaddles();

  ElementType chooseNextElement();
  ElementType opposite(ElementType element) const;

  void beginElement(ElementType element);
  void finishElement();

  uint32_t ditDurationMs() const;
  uint32_t elementDurationMs(ElementType element) const;

  uint8_t _ditPin;
  uint8_t _dahPin;
  uint8_t _keyOutputPin;

  Sidetone& _sidetone;
  KeyerSettings& _settings;

  State _state = State::IDLE;
  ElementType _currentElement = ElementType::NONE;
  ElementType _lastElement = ElementType::DAH;
  ElementType _lastPressedPaddle = ElementType::DIT;

  bool _ditPressed = false;
  bool _dahPressed = false;
  bool _previousDitPressed = false;
  bool _previousDahPressed = false;

  bool _ditMemory = false;
  bool _dahMemory = false;

  bool _squeezeSeen = false;
  bool _releasedAfterSqueeze = false;
  bool _modeBExtraPending = false;

  uint32_t _deadline = 0;
  uint32_t _lastKeyUpTime = 0;

  bool _completedElementAvailable = false;
  ElementType _completedElement = ElementType::NONE;
};
