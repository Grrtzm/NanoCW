#include "SettingsStore.h"
#include "Config.h"
#include <EEPROM.h>

uint8_t SettingsStore::calculateChecksum(const StoredSettings& stored) {
  uint8_t checksum = 0x5A;
  checksum ^= static_cast<uint8_t>(stored.magic & 0xFF);
  checksum ^= static_cast<uint8_t>((stored.magic >> 8) & 0xFF);
  checksum ^= stored.version;
  checksum ^= stored.wpm;
  checksum ^= static_cast<uint8_t>(stored.sidetoneHz & 0xFF);
  checksum ^= static_cast<uint8_t>((stored.sidetoneHz >> 8) & 0xFF);
  checksum ^= stored.mode;
  checksum ^= stored.flags;
  return checksum;
}

SettingsStore::StoredSettings
SettingsStore::makeStored(const KeyerSettings& settings) {
  StoredSettings stored{};
  stored.magic = MAGIC;
  stored.version = VERSION;
  stored.wpm = settings.wpm;
  stored.sidetoneHz = settings.sidetoneHz;
  stored.mode = static_cast<uint8_t>(settings.mode);
  stored.flags = 0;

  if (settings.paddleSwap) {
    stored.flags |= 0x01;
  }
  if (settings.sidetoneEnabled) {
    stored.flags |= 0x02;
  }

  stored.checksum = calculateChecksum(stored);
  return stored;
}

bool SettingsStore::isValid(const StoredSettings& stored) {
  if (stored.magic != MAGIC || stored.version != VERSION) {
    return false;
  }

  if (stored.checksum != calculateChecksum(stored)) {
    return false;
  }

  if (stored.wpm < MIN_WPM || stored.wpm > MAX_WPM) {
    return false;
  }

  if (stored.sidetoneHz < MIN_TONE_HZ ||
      stored.sidetoneHz > MAX_TONE_HZ) {
    return false;
  }

  if (stored.mode > static_cast<uint8_t>(KeyerMode::ULTIMATIC)) {
    return false;
  }

  return true;
}

void SettingsStore::applyStored(const StoredSettings& stored,
                                KeyerSettings& settings) {
  settings.wpm = stored.wpm;
  settings.sidetoneHz = stored.sidetoneHz;
  settings.mode = static_cast<KeyerMode>(stored.mode);
  settings.paddleSwap = (stored.flags & 0x01) != 0;
  settings.sidetoneEnabled = (stored.flags & 0x02) != 0;
}

bool SettingsStore::settingsEqual(const KeyerSettings& a,
                                  const KeyerSettings& b) {
  return a.wpm == b.wpm &&
         a.sidetoneHz == b.sidetoneHz &&
         a.mode == b.mode &&
         a.paddleSwap == b.paddleSwap &&
         a.sidetoneEnabled == b.sidetoneEnabled;
}

void SettingsStore::begin(KeyerSettings& settings) {
  StoredSettings stored{};
  EEPROM.get(EEPROM_ADDRESS, stored);

  if (isValid(stored)) {
    applyStored(stored, settings);
    _lastSaved = settings;
  } else {
    // Gebruik de standaardwaarden en initialiseert EEPROM eenmalig.
    save(settings);
  }

  _pending = settings;
  _savePending = false;
}

void SettingsStore::update(const KeyerSettings& settings) {
  if (!settingsEqual(settings, _pending)) {
    _pending = settings;
    _lastChangeAt = millis();
    _savePending = true;
  }

  if (_savePending &&
      (millis() - _lastChangeAt) >= SAVE_DELAY_MS) {
    if (!settingsEqual(_pending, _lastSaved)) {
      save(_pending);
    }
    _savePending = false;
  }
}

void SettingsStore::save(const KeyerSettings& settings) {
  const StoredSettings stored = makeStored(settings);

  // EEPROM.put gebruikt intern update-semantiek: alleen gewijzigde bytes
  // worden daadwerkelijk geschreven.
  EEPROM.put(EEPROM_ADDRESS, stored);
  _lastSaved = settings;
}
