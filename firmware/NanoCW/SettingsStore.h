#pragma once
#include <Arduino.h>
#include "KeyerTypes.h"

class SettingsStore {
public:
  // Laadt geldige instellingen uit EEPROM. Bij ongeldige of lege EEPROM
  // blijven de standaardwaarden uit KeyerSettings actief.
  void begin(KeyerSettings& settings);

  // Controleert op wijzigingen en schrijft pas na een korte rustperiode.
  // Hierdoor wordt niet bij iedere encoderstap naar EEPROM geschreven.
  void update(const KeyerSettings& settings);

private:
  struct StoredSettings {
    uint16_t magic;
    uint8_t version;
    uint8_t wpm;
    uint16_t sidetoneHz;
    uint8_t mode;
    uint8_t flags;
    uint8_t checksum;
  };

  static constexpr uint16_t MAGIC = 0x4357; // "CW"
  static constexpr uint8_t VERSION = 1;
  static constexpr uint16_t SAVE_DELAY_MS = 1500;
  static constexpr int EEPROM_ADDRESS = 0;

  static uint8_t calculateChecksum(const StoredSettings& stored);
  static StoredSettings makeStored(const KeyerSettings& settings);
  static bool isValid(const StoredSettings& stored);
  static void applyStored(const StoredSettings& stored,
                          KeyerSettings& settings);
  static bool settingsEqual(const KeyerSettings& a,
                            const KeyerSettings& b);

  void save(const KeyerSettings& settings);

  KeyerSettings _lastSaved;
  KeyerSettings _pending;
  bool _savePending = false;
  uint32_t _lastChangeAt = 0;
};
