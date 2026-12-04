#include <Arduino.h>
#include <Encoder.h>
#include <Wire.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

#include "PageOled.h"
#include "TriggerRouter.h"

// Standard Modulove panel orientation.
constexpr uint8_t clockPin = 13;
constexpr uint8_t resetPin = 11;
constexpr uint8_t buttonPin = 12;
constexpr uint8_t clockLedPin = 4;
constexpr uint8_t outputPins[] = {5, 6, 7, 8, 9, 10};
constexpr uint8_t ledPins[] = {A0, A1, A2, 0, 1, A3};
constexpr uint8_t clockMask = _BV(PB5);
constexpr uint8_t resetMask = _BV(PB3);
constexpr uint8_t inputMask = clockMask | resetMask;
constexpr uint16_t timerPeriodUs = 250;
constexpr uint16_t pulseUs = 3000;
constexpr uint16_t retriggerLowUs = 250;
constexpr uint8_t debounceMs = 6;
constexpr uint16_t holdMs = 600;
constexpr uint8_t refreshMs = 40;
constexpr uint8_t settingsRows = 5;

using Mode = TriggerRouter::Mode;

Encoder encoder(3, 2);
PageOled display;
TriggerRouter router;
volatile bool displayDirty = true;

// The timing ISRs own the pulse state. The UI accesses the router atomically.
uint8_t lastInputs = 0;
uint8_t activeOutputs = 0;
uint8_t pendingOutputs = 0;
uint32_t pulseTime[TriggerRouter::OutputCount] = {};

struct Panel {
  bool settings = false;
  bool editing = false;
  bool reversed = false;
  uint8_t field = 0;
};

Panel panel;
Panel framePanel;
TriggerRouter frameRouter;
bool displayReady = false;
uint8_t displayPage = PageOled::PageCount;
uint32_t lastDraw = 0;
long encoderPosition = 0;
bool rawPressed = false;
bool stablePressed = false;
uint32_t buttonChangedAt = 0;
uint32_t pressedAt = 0;

void writeOutput(uint8_t index, uint8_t level) {
  digitalWrite(outputPins[index], level);
  digitalWrite(ledPins[index], level);
}

void triggerOutput(uint8_t output, uint32_t now) {
  if (!output) {
    return;
  }
  const uint8_t index = output - 1;
  const uint8_t bit = uint8_t(1) << index;
  if (pendingOutputs & bit) {
    return;
  }
  pulseTime[index] = now;
  if (activeOutputs & bit) {
    // Retrigger the same voice with a detectable low interval.
    writeOutput(index, LOW);
    activeOutputs &= ~bit;
    pendingOutputs |= bit;
  } else {
    writeOutput(index, HIGH);
    activeOutputs |= bit;
  }
}

ISR(PCINT0_vect) {
  const uint8_t inputs = PINB & inputMask;
  const uint8_t changed = inputs ^ lastInputs;
  const uint8_t rising = changed & inputs;
  lastInputs = inputs;

  if (changed & clockMask) {
    digitalWrite(clockLedPin, (inputs & clockMask) ? HIGH : LOW);
  }
  // Apply a coincident reset or switch before routing the CLK edge.
  if (rising & resetMask) {
    router.onReset();
    displayDirty = true;
  }
  if (rising & clockMask) {
    const uint32_t now = micros();
    triggerOutput(router.onClock(now), now);
    displayDirty = true;
  }
}

ISR(TIMER1_COMPA_vect) {
  if (!activeOutputs && !pendingOutputs && router.mode != Mode::Interval) {
    return;
  }
  const uint32_t now = micros();
  if (router.mode == Mode::Interval) {
    router.expirePreviousClock(now);
  }
  const uint8_t occupied = activeOutputs | pendingOutputs;
  if (!occupied) {
    return;
  }
  for (uint8_t index = 0; index < TriggerRouter::OutputCount; ++index) {
    const uint8_t bit = uint8_t(1) << index;
    if (!(occupied & bit)) {
      continue;
    }
    const uint32_t elapsed = now - pulseTime[index];
    if (pendingOutputs & bit) {
      if (elapsed >= retriggerLowUs) {
        writeOutput(index, HIGH);
        pulseTime[index] = now;
        pendingOutputs &= ~bit;
        activeOutputs |= bit;
      }
    } else if (elapsed >= pulseUs) {
      writeOutput(index, LOW);
      activeOutputs &= ~bit;
    }
  }
}

uint8_t fieldCount(const TriggerRouter& view) {
  switch (view.mode) {
    case Mode::Groups:   return TriggerRouter::OutputCount;
    case Mode::Steps:    return view.length + 1;
    case Mode::Interval: return TriggerRouter::OutputCount - 1;
    case Mode::Random:   return TriggerRouter::OutputCount + 1;
    default:             return 2;
  }
}

long wrapPosition(long position, uint8_t count) {
  const long remainder = position % count;
  return remainder < 0 ? remainder + count : remainder;
}

void editValue(long delta) {
  const uint8_t field = panel.field;
  switch (router.mode) {
    case Mode::Groups:
      router.setGroup(field, constrain(router.groups[field] + delta, 0L, TriggerRouter::MaxGroup));
      break;
    case Mode::Steps:
      if (field == 0) {
        router.setLength(constrain(router.length + delta, 1L, TriggerRouter::MaxSteps));
      } else {
        const uint8_t index = field - 1;
        router.steps[index] = constrain(router.steps[index] + delta, 0L, TriggerRouter::OutputCount);
      }
      break;
    case Mode::Interval: {
      const uint16_t increment = TriggerRouter::ThresholdIncrementMs;
      const uint16_t minValue = field == 0 ? TriggerRouter::MinThresholdMs
                                          : router.thresholdsMs[field - 1] + increment;
      const uint16_t maxValue = field == TriggerRouter::OutputCount - 2 ? TriggerRouter::MaxThresholdMs
                                                                       : router.thresholdsMs[field + 1] - increment;
      router.thresholdsMs[field] = constrain(router.thresholdsMs[field] + delta * increment, minValue, maxValue);
      break;
    }
    case Mode::Switch:
      if (field == 0) {
        router.setSwitchOutputs(constrain(router.switchOutputs + delta, 1L, TriggerRouter::OutputCount));
      } else {
        router.switchOutput = wrapPosition(router.switchOutput - 1 + delta, router.switchOutputs) + 1;
      }
      break;
    case Mode::Random:
      if (field == 0) {
        router.avoidRepeat = delta > 0;
      } else {
        const uint8_t index = field - 1;
        router.weights[index] = constrain(router.weights[index] + delta, 0L, TriggerRouter::MaxWeight);
      }
      break;
    default:
      break;
  }
}

void updateEncoder() {
  const long position = encoder.read() / 4;
  if (position == encoderPosition) {
    return;
  }
  const long delta = panel.reversed ? encoderPosition - position : position - encoderPosition;
  encoderPosition = position;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    if (!panel.settings) {
      const long mode = static_cast<uint8_t>(router.mode) + delta;
      const Mode selected = static_cast<Mode>(wrapPosition(mode, static_cast<uint8_t>(Mode::Count)));
      if (selected != router.mode) {
        router.selectMode(selected);
      }
    } else if (panel.editing) {
      editValue(delta);
    } else {
      panel.field = constrain(panel.field + delta, 0L, fieldCount(router) - 1);
    }
    displayDirty = true;
  }
}

void updateButton(uint32_t now) {
  const bool pressed = digitalRead(buttonPin) == LOW;
  if (pressed != rawPressed) {
    rawPressed = pressed;
    buttonChangedAt = now;
  }
  if (rawPressed == stablePressed || now - buttonChangedAt < debounceMs) {
    return;
  }
  stablePressed = rawPressed;
  if (stablePressed) {
    pressedAt = buttonChangedAt;
    return;
  }

  if (buttonChangedAt - pressedAt >= holdMs) {
    if (panel.settings) {
      panel.settings = false;
      panel.editing = false;
    } else {
      panel.reversed = !panel.reversed;
    }
  } else if (panel.settings) {
    panel.editing = !panel.editing;
  } else {
    panel.settings = true;
    panel.field = 0;
  }
  displayDirty = true;
}

const __FlashStringHelper* modeName(Mode mode) {
  switch (mode) {
    case Mode::Groups:   return F("GROUPS");
    case Mode::Steps:    return F("STEPS");
    case Mode::Interval: return F("INTERVAL");
    case Mode::Random:   return F("RANDOM");
    default:             return F("SWITCH");
  }
}

void printOutput(uint8_t output) {
  if (output) {
    display.print(output);
  } else {
    display.print('-');
  }
}

void drawHome(uint8_t row) {
  switch (row) {
    case 0:
      display.print(F("TRIGGER ROUTER"));
      break;
    case 2:
      display.print(F("< "));
      display.print(modeName(frameRouter.mode));
      display.print(F(" >"));
      break;
    case 4:
      display.print(F("Last: "));
      printOutput(frameRouter.hasPlayed ? frameRouter.lastOutput : 0);
      if (frameRouter.mode != Mode::Interval && frameRouter.mode != Mode::Random) {
        display.print(F("   Next: "));
        printOutput(frameRouter.nextOutput());
      }
      break;
    case 5:
      if (frameRouter.mode == Mode::Interval) {
        display.print(F("Gap: "));
        if (frameRouter.hasInterval) {
          display.print(frameRouter.lastIntervalMs);
          display.print(F(" ms"));
        } else {
          display.print('-');
        }
      } else if (frameRouter.mode == Mode::Switch) {
        display.print(F("RST: next output"));
      } else if (frameRouter.mode == Mode::Random) {
        display.print(F("RST: clear last"));
      } else {
        display.print(F("RST: restart"));
      }
      break;
    case 6:
      display.print(F("Click: settings"));
      break;
    case 7:
      display.print(framePanel.reversed ? F("Hold: normal knob") : F("Hold: reverse knob"));
      break;
    default:
      break;
  }
}

void drawField(uint8_t field) {
  const bool selected = field == framePanel.field;
  display.print(selected ? (framePanel.editing ? '*' : '>') : ' ');
  switch (frameRouter.mode) {
    case Mode::Groups:
      display.print(F("OUT "));
      display.print(field + 1);
      display.print(F(" hits: "));
      display.print(frameRouter.groups[field]);
      break;
    case Mode::Steps:
      if (field == 0) {
        display.print(F("Length: "));
        display.print(frameRouter.length);
      } else {
        display.print(F("Step "));
        display.print(field);
        display.print(F(": "));
        if (frameRouter.steps[field - 1]) {
          display.print(F("OUT "));
        }
        printOutput(frameRouter.steps[field - 1]);
      }
      break;
    case Mode::Interval:
      display.print(F("OUT "));
      display.print(field + 1);
      display.print(F(" below "));
      display.print(frameRouter.thresholdsMs[field]);
      display.print(F("ms"));
      break;
    case Mode::Switch:
      display.print(field == 0 ? F("Outputs: ") : F("Route: OUT "));
      display.print(field == 0 ? frameRouter.switchOutputs : frameRouter.switchOutput);
      break;
    case Mode::Random:
      if (field == 0) {
        display.print(frameRouter.avoidRepeat ? F("No repeat: ON") : F("No repeat: OFF"));
      } else {
        display.print(F("OUT "));
        display.print(field);
        display.print(F(" weight: "));
        display.print(frameRouter.weights[field - 1]);
      }
      break;
    default:
      break;
  }
}

void drawSettings(uint8_t row) {
  if (row == 0) {
    display.print(modeName(frameRouter.mode));
    display.print(F(" SETTINGS"));
  } else if (row == 1) {
    display.print(framePanel.editing ? F("Click: done") : F("Click: edit"));
  } else if (row == 7) {
    display.print(F("Hold: home"));
  } else {
    const uint8_t firstField = framePanel.field < settingsRows ? 0 : framePanel.field - settingsRows + 1;
    const uint8_t field = firstField + row - 2;
    if (field < fieldCount(frameRouter)) {
      drawField(field);
    }
  }
}

void updateDisplay(uint32_t now) {
  if (!displayReady) {
    if (now - lastDraw < 500) {
      return;
    }
    lastDraw = now;
    displayReady = display.begin();
    if (!displayReady) {
      return;
    }
  }

  if (displayPage == PageOled::PageCount) {
    if (!displayDirty || now - lastDraw < refreshMs) {
      return;
    }
    lastDraw = now;
    framePanel = panel;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
      frameRouter = router;
      displayDirty = false;
    }
    displayPage = 0;
  }

  display.startPage(displayPage);
  display.setCursor(0, displayPage * 8);
  if (framePanel.settings) {
    drawSettings(displayPage);
  } else {
    drawHome(displayPage);
  }
  if (display.sendPage()) {
    ++displayPage;
  } else {
    displayPage = PageOled::PageCount;
    displayReady = false;
    displayDirty = true;
    lastDraw = now;
  }
}

void setup() {
  pinMode(clockPin, INPUT);
  pinMode(resetPin, INPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(clockLedPin, OUTPUT);
  for (uint8_t i = 0; i < TriggerRouter::OutputCount; ++i) {
    pinMode(outputPins[i], OUTPUT);
    pinMode(ledPins[i], OUTPUT);
    writeOutput(i, LOW);
  }

  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    lastInputs = PINB & inputMask;
    digitalWrite(clockLedPin, (lastInputs & clockMask) ? HIGH : LOW);
    PCIFR = _BV(PCIF0);
    PCMSK0 = inputMask;
    PCICR |= _BV(PCIE0);

    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;
    OCR1A = F_CPU / 8 / (1000000UL / timerPeriodUs) - 1;
    TIFR1 = _BV(OCF1A);
    TIMSK1 = _BV(OCIE1A);
    TCCR1B = _BV(WGM12) | _BV(CS11);
  }

  Wire.begin();
#ifdef WIRE_HAS_TIMEOUT
  Wire.setWireTimeout(3000, true);
#endif
  display.setTextColor(PageOled::White);
  display.setTextWrap(false);
  displayReady = display.begin();
}

void loop() {
  const uint32_t now = millis();
  updateButton(now);
  updateEncoder();
  updateDisplay(now);
}
