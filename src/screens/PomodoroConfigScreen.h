#pragma once

#include "../core/AppState.h"
#include "../display/DisplayManager.h"
#include "../input/InputCommand.h"

namespace PomodoroConfigScreen {
void handleCommand(AppState &state, InputCommand command);
void render(const AppState &state, DisplayManager &display);
}  // namespace PomodoroConfigScreen