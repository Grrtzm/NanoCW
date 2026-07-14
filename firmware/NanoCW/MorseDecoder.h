#pragma once
#include <Arduino.h>
#include "KeyerTypes.h"

constexpr char MORSE_START = '\x01';
constexpr char MORSE_END   = '\x02';
constexpr char MORSE_ERROR = '\x03';

class MorseDecoder {
public:
  void addElement(ElementType element, uint32_t atTimeMs);
  void update(bool keyerBusy, bool paddlesPressed, uint8_t wpm);

  const char* currentCode() const;
  const char* text() const;

  bool takeDecodedCharacter(char& character, char* codeCopy, size_t codeCopySize);
  bool takeWordSpace();

private:
  static char decode(const char* code);
  void appendText(char character);
  bool textEndsWithSpace() const;

  static constexpr uint8_t CODE_BUFFER_SIZE = 10;
  static constexpr uint8_t TEXT_BUFFER_SIZE = 33;

  char _code[CODE_BUFFER_SIZE] = "";
  uint8_t _codeLength = 0;

  char _text[TEXT_BUFFER_SIZE] = "";

  uint32_t _lastElementAt = 0;
  bool _letterPending = false;
  bool _wordSpaceAdded = true;

  bool _decodedCharacterAvailable = false;
  char _decodedCharacter = '\0';
  char _decodedCode[CODE_BUFFER_SIZE] = "";

  bool _wordSpaceEvent = false;

  void removeLastCharacter();
};
