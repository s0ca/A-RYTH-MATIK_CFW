#pragma once

#include <stdint.h>

class TriggerLooper {
 public:
  static constexpr uint8_t TrackCount = 6;
  static constexpr uint8_t StepCount = 32;
  static constexpr uint8_t DefaultLength = 16;
  enum Mode : uint8_t { Play, Armed, Record };

  using Steps = uint32_t;
  using Pattern = Steps[TrackCount];
  Steps take = 0;
  uint8_t track = 0;
  uint8_t step = DefaultLength - 1;
  uint8_t length = DefaultLength;
  Mode mode = Play;
  bool overdub = false;
  bool started = false;

  bool startsLoopOnNextClock() const {
    return !started || step + 1 >= length;
  }

  uint8_t clock(uint32_t now, Pattern& pattern, uint8_t nextLoopLength = DefaultLength,
                const Pattern* fill = nullptr) {
    if (haveLastClock) {
      interval = now - lastClock;
    }
    lastClock = now;
    haveLastClock = true;
    if (startsLoopOnNextClock()) {
      length = nextLoopLength;
      step = 0;
      if (mode == Record && !overdub) {
        pattern[track] |= take;
        take = 0;
        mode = Play;
      } else if (mode == Armed) {
        mode = Record;
      }
    } else {
      ++step;
    }
    started = true;

    const Pattern& notes = fill ? *fill : pattern;
    const Steps bit = stepBit(step);
    uint8_t outputs = 0;
    for (uint8_t channel = 0; channel < TrackCount; ++channel) {
      if (notes[channel] & bit) {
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
    step = length - 1;
    started = false;
    resetClockTiming();
  }

  bool hit(uint32_t now, Pattern& pattern) {
    return mode == Record && addHit(quantizedStep(now), pattern);
  }

  uint8_t quantizedStep(uint32_t now) const {
    const uint32_t halfStep = interval / 2;
    if (halfStep && now - lastClock >= halfStep) {
      return startsLoopOnNextClock() ? 0 : step + 1;
    }
    return step;
  }

  bool addHit(uint8_t destination, Pattern& pattern) {
    Steps& notes = overdub ? pattern[track] : take;
    const Steps bit = stepBit(destination);
    if (notes & bit) {
      return false;
    }
    notes |= bit;
    return true;
  }

  static Steps stepBit(uint8_t index) {
    return Steps(1) << index;
  }

 private:
  bool haveLastClock = false;
  uint32_t lastClock = 0;
  uint32_t interval = 0;
};
