#pragma once
#include <Arduino.h>

enum class KeyerMode : uint8_t {
  IAMBIC_A = 0,
  IAMBIC_B = 1,
  ULTIMATIC = 2
};

enum class ElementType : uint8_t {
  NONE = 0,
  DIT,
  DAH
};

struct KeyerSettings {
  uint8_t wpm = 18;
  uint16_t sidetoneHz = 700;
  KeyerMode mode = KeyerMode::IAMBIC_B;
  bool paddleSwap = false;
  bool sidetoneEnabled = true;
};
