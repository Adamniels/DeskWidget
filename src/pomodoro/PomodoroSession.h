#pragma once

#include "PomodoroPhase.h"

struct PomodoroSession {
  PomodoroPhase currentPhase = PomodoroPhase::Work;
  int remainingSeconds = 0;
  int currentCycle = 0;
  bool isRunning = false;
  bool isPaused = false;
};