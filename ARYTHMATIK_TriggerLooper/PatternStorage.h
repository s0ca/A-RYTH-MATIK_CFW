#pragma once

#include "RatchetGrid.h"

class PatternStorage {
 public:
  void load(TriggerLooper::Pattern& pattern, RatchetGrid& ratchets, uint8_t bank = 0);
  void save(const TriggerLooper::Pattern& pattern, const RatchetGrid& ratchets, uint8_t bank = 0);
  static bool loadEncoderReversed();
  static void saveEncoderReversed(bool reversed);

 private:
  static constexpr uint8_t NoSlot = 2;
  uint8_t activeSlot[2] = {NoSlot, NoSlot};
  uint8_t generation[2] = {};
};
