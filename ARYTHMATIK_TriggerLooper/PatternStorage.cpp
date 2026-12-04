#include "PatternStorage.h"

#include <EEPROM.h>
#include <avr/eeprom.h>
#include <stddef.h>
#include <util/crc16.h>

namespace {
constexpr uint8_t legacyMarker = 0xA1;
constexpr uint8_t validMarker = 0xA2;
constexpr uint8_t patternSize = 1 + 2 * TriggerLooper::TrackCount;
constexpr uint8_t payloadSize = patternSize + TriggerLooper::TrackCount * TriggerLooper::StepCount;
constexpr uint8_t crcOffset = 1 + payloadSize;
constexpr uint8_t slotSize = crcOffset + 2;
constexpr uint8_t legacySlotSize = patternSize + 3;
constexpr uint8_t encoderNormalValue = 0x5A;
constexpr uint8_t encoderReversedValue = 0xA5;

int legacyAddress() {
  return EEPROM.length() - 2 * legacySlotSize;
}

int recordsAddress(uint8_t bank) {
  // Bank A keeps the original ratchet slots. Bank B uses the next pair below them.
  return legacyAddress() - (1 + bank) * 2 * slotSize;
}

int encoderDirectionAddress() {
  return recordsAddress(1) - 1;
}

template <size_t Size>
uint16_t checksum(const uint8_t (&payload)[Size]) {
  uint16_t crc = 0xFFFF;
  for (uint8_t byte : payload) {
    crc = _crc16_update(crc, byte);
  }
  return crc;
}

template <size_t Size>
bool readSlot(int address, uint8_t marker, uint8_t (&payload)[Size]) {
  if (EEPROM.read(address) != marker) {
    return false;
  }
  for (uint8_t i = 0; i < Size; ++i) {
    payload[i] = EEPROM.read(address + 1 + i);
  }
  const uint8_t low = EEPROM.read(address + 1 + Size);
  const uint8_t high = EEPROM.read(address + 2 + Size);
  return checksum(payload) == (uint16_t(low) | (uint16_t(high) << 8));
}

template <size_t Size>
uint8_t loadLatest(int address, uint8_t marker, uint8_t (&payload)[Size]) {
  uint8_t second[Size];
  const bool firstValid = readSlot(address, marker, payload);
  const bool secondValid = readSlot(address + Size + 3, marker, second);
  // Two valid slots are one generation apart, including after 255 -> 0.
  if (secondValid && (!firstValid || uint8_t(second[0] - payload[0]) == 1)) {
    for (uint8_t i = 0; i < Size; ++i) {
      payload[i] = second[i];
    }
    return 1;
  }
  return firstValid ? 0 : 2;
}

void decodePattern(uint16_t (&pattern)[TriggerLooper::TrackCount], const uint8_t* payload) {
  for (uint8_t track = 0; track < TriggerLooper::TrackCount; ++track) {
    const uint8_t index = 1 + 2 * track;
    pattern[track] = uint16_t(payload[index]) | (uint16_t(payload[index + 1]) << 8);
  }
}

void writePayloadByte(int& address, uint16_t& crc, uint8_t byte) {
  EEPROM.update(address++, byte);
  crc = _crc16_update(crc, byte);
}
}  // namespace

bool PatternStorage::loadEncoderReversed() {
  return EEPROM.read(encoderDirectionAddress()) == encoderReversedValue;
}

void PatternStorage::saveEncoderReversed(bool reversed) {
  EEPROM.update(encoderDirectionAddress(), reversed ? encoderReversedValue : encoderNormalValue);
  eeprom_busy_wait();
}

void PatternStorage::load(TriggerLooper::Pattern& pattern, RatchetGrid& ratchets, uint8_t bank) {
  uint8_t payload[payloadSize];
  activeSlot[bank] = loadLatest(recordsAddress(bank), validMarker, payload);
  if (activeSlot[bank] == NoSlot) {
    ratchets = RatchetGrid{};
    if (bank == 0) {
      uint8_t legacy[patternSize];
      if (loadLatest(legacyAddress(), legacyMarker, legacy) != NoSlot) {
        decodePattern(pattern, legacy);
      }
    }
    return;
  }
  generation[bank] = payload[0];
  decodePattern(pattern, payload);
  uint8_t index = patternSize;
  for (auto& track : ratchets.data) {
    for (uint8_t& step : track) {
      step = ~payload[index++];
    }
  }
}

void PatternStorage::save(const TriggerLooper::Pattern& pattern, const RatchetGrid& ratchets, uint8_t bank) {
  const uint8_t slot = activeSlot[bank] == 0 ? 1 : 0;
  const int address = recordsAddress(bank) + slot * slotSize;
  const uint8_t nextGeneration = generation[bank] + 1;
  uint16_t crc = 0xFFFF;
  int nextAddress = address + 1;

  // Leave the previous slot valid. Commit the new slot after writing its data.
  EEPROM.update(address, 0);
  writePayloadByte(nextAddress, crc, nextGeneration);
  for (uint16_t track : pattern) {
    writePayloadByte(nextAddress, crc, uint8_t(track));
    writePayloadByte(nextAddress, crc, uint8_t(track >> 8));
  }
  for (const auto& track : ratchets.data) {
    for (uint8_t step : track) {
      // Default settings match blank EEPROM, so update() can skip those bytes.
      writePayloadByte(nextAddress, crc, ~step);
    }
  }
  EEPROM.update(address + crcOffset, uint8_t(crc));
  EEPROM.update(address + crcOffset + 1, uint8_t(crc >> 8));
  EEPROM.update(address, validMarker);
  eeprom_busy_wait();
  activeSlot[bank] = slot;
  generation[bank] = nextGeneration;
}
