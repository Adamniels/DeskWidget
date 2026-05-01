#include "LedService.h"

#include <Arduino.h>

namespace {
constexpr int kRedLedPin = 6;
constexpr int kGreenLedPin = 7;

void setLeds(bool redOn, bool greenOn) {
  digitalWrite(kRedLedPin, redOn ? HIGH : LOW);
  digitalWrite(kGreenLedPin, greenOn ? HIGH : LOW);
}
}  // namespace

void LedService::begin() {
  pinMode(kRedLedPin, OUTPUT);
  pinMode(kGreenLedPin, OUTPUT);
  setLeds(false, false);
}

void LedService::update(const AppState &state) {
  const PomodoroSession &session = state.pomodoroSession;

  if (!session.isRunning) {
    if (session.currentPhase == PomodoroPhase::Completed) {
      // TODO: Blink both LEDs during completion.
      setLeds(true, true);
    } else {
      setLeds(false, false);
    }

    return;
  }

  if (session.isPaused) {
    setLeds(false, true);
    return;
  }

  switch (session.currentPhase) {
    case PomodoroPhase::Work:
      setLeds(true, false);
      break;
    case PomodoroPhase::ShortBreak:
      setLeds(false, true);
      break;
    case PomodoroPhase::LongBreak:
      // During breaks show green LED on, red LED off
      setLeds(false, true);
      break;
    case PomodoroPhase::Completed:
      // TODO: Blink both LEDs during completion.
      setLeds(true, true);
      break;
  }
}