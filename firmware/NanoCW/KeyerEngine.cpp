#include "KeyerEngine.h"

KeyerEngine::KeyerEngine(uint8_t ditPin,
                         uint8_t dahPin,
                         uint8_t keyOutputPin,
                         Sidetone& sidetone,
                         KeyerSettings& settings)
  : _ditPin(ditPin),
    _dahPin(dahPin),
    _keyOutputPin(keyOutputPin),
    _sidetone(sidetone),
    _settings(settings) {
}

void KeyerEngine::begin() {
  pinMode(_ditPin, INPUT_PULLUP);
  pinMode(_dahPin, INPUT_PULLUP);
  pinMode(_keyOutputPin, OUTPUT);
  digitalWrite(_keyOutputPin, LOW);
}

uint32_t KeyerEngine::ditDurationMs() const {
  return 1200UL / _settings.wpm;
}

uint32_t KeyerEngine::elementDurationMs(ElementType element) const {
  return element == ElementType::DAH
           ? 3UL * ditDurationMs()
           : ditDurationMs();
}

bool KeyerEngine::readDit() const {
  const bool left = digitalRead(_ditPin) == LOW;
  const bool right = digitalRead(_dahPin) == LOW;
  return _settings.paddleSwap ? right : left;
}

bool KeyerEngine::readDah() const {
  const bool left = digitalRead(_ditPin) == LOW;
  const bool right = digitalRead(_dahPin) == LOW;
  return _settings.paddleSwap ? left : right;
}

void KeyerEngine::samplePaddles() {
  _previousDitPressed = _ditPressed;
  _previousDahPressed = _dahPressed;

  _ditPressed = readDit();
  _dahPressed = readDah();

  // Only store new button presses in the paddle-memory.
  // Do not continiously store is while the paddle is held.
  if (_ditPressed && !_previousDitPressed) {
    _lastPressedPaddle = ElementType::DIT;
    _ditMemory = true;
  }

  if (_dahPressed && !_previousDahPressed) {
    _lastPressedPaddle = ElementType::DAH;
    _dahMemory = true;
  }

  if (_squeezeSeen && !_ditPressed && !_dahPressed) {
    _releasedAfterSqueeze = true;
  }
}

ElementType KeyerEngine::opposite(ElementType element) const {
  return element == ElementType::DIT
           ? ElementType::DAH
           : ElementType::DIT;
}

ElementType KeyerEngine::chooseNextElement() {
  if (_modeBExtraPending) {
    _modeBExtraPending = false;
    return opposite(_lastElement);
  }

  bool wantDit = _ditPressed || _ditMemory;
  bool wantDah = _dahPressed || _dahMemory;

  if (!wantDit && !wantDah) {
    return ElementType::NONE;
  }

  if (_settings.mode == KeyerMode::ULTIMATIC) {
    if (wantDit && wantDah) {
      return _lastPressedPaddle;
    }
    return wantDit ? ElementType::DIT : ElementType::DAH;
  }

  if (wantDit && wantDah) {
    return opposite(_lastElement);
  }

  return wantDit ? ElementType::DIT : ElementType::DAH;
}

void KeyerEngine::beginElement(ElementType element) {
  _currentElement = element;

  if (element == ElementType::DIT) {
    _ditMemory = false;
  } else {
    _dahMemory = false;
  }

  _squeezeSeen = _ditPressed && _dahPressed;
  _releasedAfterSqueeze = false;

  digitalWrite(_keyOutputPin, HIGH);
  _sidetone.keyDown();

  _deadline = millis() + elementDurationMs(element);
  _state = State::KEY_DOWN;
}

void KeyerEngine::finishElement() {
  digitalWrite(_keyOutputPin, LOW);
  _sidetone.keyUp();

  _lastElement = _currentElement;
  _completedElement = _currentElement;
  _completedElementAvailable = true;
  _lastKeyUpTime = millis();

  // Difference between Iambic A and B:
  // after a fully released squeeze, B adds an opposing element. A stops after the current element.
    if (_squeezeSeen && _releasedAfterSqueeze) {
    _ditMemory = false;
    _dahMemory = false;

    if (_settings.mode == KeyerMode::IAMBIC_B) {
      _modeBExtraPending = true;
    }
  }

  _deadline = _lastKeyUpTime + ditDurationMs();
  _state = State::ELEMENT_GAP;
}

void KeyerEngine::update() {
  samplePaddles();
  const uint32_t now = millis();

  switch (_state) {
    case State::IDLE:
      {
        const ElementType next = chooseNextElement();
        if (next != ElementType::NONE) {
          beginElement(next);
        }
        break;
      }

    case State::KEY_DOWN:
      if (static_cast<int32_t>(now - _deadline) >= 0) {
        finishElement();
      }
      break;

    case State::ELEMENT_GAP:
      if (static_cast<int32_t>(now - _deadline) >= 0) {
        const ElementType next = chooseNextElement();

        if (next == ElementType::NONE) {
          _currentElement = ElementType::NONE;
          _state = State::IDLE;
        } else {
          beginElement(next);
        }
      }
      break;
  }
}

bool KeyerEngine::isBusy() const {
  return _state != State::IDLE || _ditMemory || _dahMemory || _modeBExtraPending;
}

bool KeyerEngine::paddlesPressed() const {
  return _ditPressed || _dahPressed;
}

bool KeyerEngine::takeCompletedElement(ElementType& element) {
  if (!_completedElementAvailable) {
    return false;
  }

  element = _completedElement;
  _completedElementAvailable = false;
  return true;
}

uint32_t KeyerEngine::lastKeyUpTime() const {
  return _lastKeyUpTime;
}
