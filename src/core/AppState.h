#pragma once

#include "ScreenType.h"
#include "../pomodoro/PomodoroSession.h"
#include "../pomodoro/PomodoroSettings.h"

struct AppState {
  ScreenType currentScreen = ScreenType::Boot;
  int selectedMainMenuIndex = 0;
  int selectedPomodoroMenuIndex = 0;
  int selectedConfigIndex = 0;
  bool isEditingConfigValue = false;
  bool needsRender = true;
  PomodoroSettings pomodoroSettings;
  PomodoroSession pomodoroSession;
};