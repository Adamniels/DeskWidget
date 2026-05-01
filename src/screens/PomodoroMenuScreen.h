#pragma once

#include "../core/AppState.h"
#include "../display/DisplayManager.h"
#include "../input/InputCommand.h"
#include "../pomodoro/PomodoroEngine.h"

namespace PomodoroMenuScreen {
void handleCommand(AppState &state, PomodoroEngine &engine, InputCommand command);
void render(const AppState &state, DisplayManager &display);
}  // namespace PomodoroMenuScreen