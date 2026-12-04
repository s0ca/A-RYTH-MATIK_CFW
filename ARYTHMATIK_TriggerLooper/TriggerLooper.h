#pragma once

#include <stdint.h>

class TriggerLooper {
 public:
  static constexpr uint8_t TrackCount = 6;
  static constexpr uint8_t StepCount = 16;
  enum Mode : uint8_t { Play, Armed, Record };

  using Pattern = uint16_t[TrackCount];
  Pattern pattern = {};
  uint16_t take = 0;
  uint8_t track = 0;
  uint8_t step = StepCount - 1;
  Mode mode = Play;
  bool overdub = false;
  bool started = false;

  uint8_t clock(uint32_t now, const Pattern* fill = nullptr) {
    if (haveLastClock) {
      interval = now - lastClock;
    }
    lastClock = now;
    haveLastClock = true;
    started = true;
    step = (step + 1) % StepCount;

    if (step == 0) {
      if (mode == Record && !overdub) {
        pattern[track] |= take;
        take = 0;
        mode = Play;
      } else if (mode == Armed) {
        mode = Record;
      }
    }

    const Pattern& notes = fill ? *fill : pattern;
    uint8_t outputs = 0;
    for (uint8_t channel = 0; channel < TrackCount; ++channel) {
      if (notes[channel] & stepBit(step)) {
        outputs |= uint8_t(1) << channel;
      }
    }
    return outputs;
  }

  void resetClockTiming() {
    haveLastClock = false;
    interval = 0;
  }

  uint32_t clockPeriod() const {
    return interval;
  }

  void rewind() {
    step = StepCount - 1;
    started = false;
    resetClockTiming();
  }

  bool hit(uint32_t now) {
    return mode == Record && addHit(quantizedStep(now));
  }

  uint8_t quantizedStep(uint32_t now) const {
    const uint32_t halfStep = interval / 2;
    if (halfStep && now - lastClock >= halfStep) {
      return (step + 1) % StepCount;
    }
    return step;
  }

  bool addHit(uint8_t destination) {
    uint16_t& notes = overdub ? pattern[track] : take;
    const uint16_t bit = stepBit(destination);
    if (notes & bit) {
      return false;
    }
    notes |= bit;
    return true;
  }

  static uint16_t stepBit(uint8_t index) {
    return uint16_t(1) << index;
  }

 private:
  bool haveLastClock = false;
  uint32_t lastClock = 0;
  uint32_t interval = 0;
};
