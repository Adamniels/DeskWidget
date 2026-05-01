#pragma once

#include "AppState.h"
#include "../display/DisplayManager.h"
#include "../input/InputCommand.h"
#include "../pomodoro/PomodoroEngine.h"

class ScreenManager {
public:
  void handleCommand(AppState &state, PomodoroEngine &engine, InputCommand command);
  void render(const AppState &state, DisplayManager &display) const;
};