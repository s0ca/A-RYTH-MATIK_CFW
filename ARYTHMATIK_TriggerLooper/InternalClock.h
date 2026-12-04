#pragma once

#include <stdint.h>

class InternalClock {
 public:
  static constexpr uint8_t MinBpm = 40;
  static constexpr uint8_t MaxBpm = 240;

  uint8_t bpm = 120;

  void reset() {
    phase = 0;
  }

  // Called every millisecond. Keep the fractional remainder between 16ths.
  bool tick() {
    constexpr uint16_t MillisecondsPerMinute = 60000;
    constexpr uint8_t StepsPerBeat = 4;
    phase += uint16_t(bpm) * StepsPerBeat;
    if (phase < MillisecondsPerMinute) {
      return false;
    }
    phase -= MillisecondsPerMinute;
    return true;
  }

 private:
  uint16_t phase = 0;
};
