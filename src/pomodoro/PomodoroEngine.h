#pragma once

#include <Arduino.h>

#include "../core/AppState.h"

class PomodoroEngine {
public:
  void startSession(AppState &state, unsigned long now);
  void pauseResume(AppState &state);
  void stopSession(AppState &state);
  void skipPhase(AppState &state, unsigned long now);
  void update(AppState &state, unsigned long now);
  void transitionToNextPhase(AppState &state, unsigned long now);

private:
  unsigned long lastTickMs_ = 0;

  void startWorkPhase(AppState &state, unsigned long now);
  void startShortBreakPhase(AppState &state, unsigned long now);
  void startLongBreakPhase(AppState &state, unsigned long now);
  void completeSession(AppState &state, unsigned long now);
};