#include "MorseDecoder.h"
#include <string.h>

namespace {
struct MorseEntry {
  const char* code;
  char character;
};

const MorseEntry MORSE_TABLE[] = {
  // according to https://www.itu.int/rec/R-REC-M.1677-1-200910-I/
  { ".-", 'A' },
  { "-...", 'B' },
  { "-.-.", 'C' },
  { "-..", 'D' },
  { ".", 'E' },
  { "..-.", 'F' },
  { "--.", 'G' },
  { "....", 'H' },
  { "..", 'I' },
  { ".---", 'J' },
  { "-.-", 'K' },
  { ".-..", 'L' },
  { "--", 'M' },
  { "-.", 'N' },
  { "---", 'O' },
  { ".--.", 'P' },
  { "--.-", 'Q' },
  { ".-.", 'R' },
  { "...", 'S' },
  { "-", 'T' },
  { "..-", 'U' },
  { "...-", 'V' },
  { ".--", 'W' },
  { "-..-", 'X' },
  { "-.--", 'Y' },
  { "--..", 'Z' },

  { "-----", '0' },
  { ".----", '1' },
  { "..---", '2' },
  { "...--", '3' },
  { "....-", '4' },
  { ".....", '5' },
  { "-....", '6' },
  { "--...", '7' },
  { "---..", '8' },
  { "----.", '9' },

  // other characters
  { ".-.-.-", '.' },
  { "--..--", ',' },
  { "..--..", '?' },
  { ".----.", '\'' },
  { "-..-.", '/' },
  { "---...", ':' },
  { "-.-.-.", ';' },
  { ".-.-.", '+' },
  { "-....-", '-' },
  { "-...-", '=' },
  { ".--.-.", '@' },
  { "-.--.", '(' },
  { "-.--.-", ')' },
  
  // Prosigns
  { "-.-.-", static_cast<char>(MorseSpecial::Start) },       // KA
  { "...-.-", static_cast<char>(MorseSpecial::End) },        // SH
  { "........", static_cast<char>(MorseSpecial::Error) },    // HH
  { "...-.", static_cast<char>(MorseSpecial::Understood) },  // VE
  { ".-...", static_cast<char>(MorseSpecial::Wait) }         // AS
};

constexpr size_t MORSE_TABLE_SIZE =
  sizeof(MORSE_TABLE) / sizeof(MORSE_TABLE[0]);
}

void MorseDecoder::addElement(ElementType element, uint32_t atTimeMs) {
  if (_codeLength < CODE_BUFFER_SIZE - 1) {
    _code[_codeLength++] =
      element == ElementType::DIT ? '.' : '-';
    _code[_codeLength] = '\0';
  }

  _lastElementAt = atTimeMs;
  _letterPending = true;
  _wordSpaceAdded = false;
}

void MorseDecoder::update(bool keyerBusy,
                          bool paddlesPressed,
                          uint8_t wpm) {
  // Even after decoding a character shoulf update() remain active,
  // so after 7 dits silence a wordspace can be added.
  if (_codeLength == 0 && !_letterPending && _wordSpaceAdded) {
    return;
  }

  const uint32_t ditMs = 1200UL / wpm;
  const uint32_t silenceMs = millis() - _lastElementAt;
  const bool inputIdle = !keyerBusy && !paddlesPressed;

  if (_letterPending && inputIdle && silenceMs >= 3UL * ditMs) {
    _decodedCharacter = decode(_code);

    strncpy(_decodedCode, _code, CODE_BUFFER_SIZE - 1);
    _decodedCode[CODE_BUFFER_SIZE - 1] = '\0';

    if (_decodedCharacter == static_cast<char>(MorseSpecial::Error)) {  //MORSE_ERROR) {
      removeLastCharacter();
      _wordSpaceAdded = true;
    } else {
      appendText(_decodedCharacter);
      _wordSpaceAdded = false;
    }

    _codeLength = 0;
    _code[0] = '\0';
    _letterPending = false;
    _decodedCharacterAvailable = true;
  }

  if (!_letterPending && !_wordSpaceAdded && inputIdle && silenceMs >= 7UL * ditMs) {
    if (!textEndsWithSpace()) {
      appendText(' ');
      _wordSpaceEvent = true;
    }
    _wordSpaceAdded = true;
  }
}

char MorseDecoder::decode(const char* code) {
  for (size_t i = 0; i < MORSE_TABLE_SIZE; ++i) {
    if (strcmp(code, MORSE_TABLE[i].code) == 0) {
      return MORSE_TABLE[i].character;
    }
  }
  return '?';
}

void MorseDecoder::appendText(char character) {
  size_t length = strlen(_text);

  if (length >= TEXT_BUFFER_SIZE - 1) {
    memmove(_text, _text + 1, TEXT_BUFFER_SIZE - 2);
    length = TEXT_BUFFER_SIZE - 2;
    _text[length] = '\0';
  }

  _text[length] = character;
  _text[length + 1] = '\0';
}

bool MorseDecoder::textEndsWithSpace() const {
  const size_t length = strlen(_text);
  return length > 0 && _text[length - 1] == ' ';
}

const char* MorseDecoder::currentCode() const {
  return _code;
}

const char* MorseDecoder::text() const {
  return _text;
}

bool MorseDecoder::takeDecodedCharacter(char& character,
                                        char* codeCopy,
                                        size_t codeCopySize) {
  if (!_decodedCharacterAvailable) {
    return false;
  }

  character = _decodedCharacter;

  if (codeCopy != nullptr && codeCopySize > 0) {
    strncpy(codeCopy, _decodedCode, codeCopySize - 1);
    codeCopy[codeCopySize - 1] = '\0';
  }

  _decodedCharacterAvailable = false;
  return true;
}

bool MorseDecoder::takeWordSpace() {
  const bool result = _wordSpaceEvent;
  _wordSpaceEvent = false;
  return result;
}

void MorseDecoder::removeLastCharacter() {
  size_t length = strlen(_text);

  // First remove an eventually automatically added wordspace.
  while (length > 0 && _text[length - 1] == ' ') {
    _text[--length] = '\0';
  }

  if (length > 0) {
    _text[--length] = '\0';
  }
}
