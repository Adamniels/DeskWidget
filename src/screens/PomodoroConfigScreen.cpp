#include "PomodoroConfigScreen.h"

namespace {
constexpr int kConfigItemCount = 4;

const char *getConfigName(int index) {
  switch (index) {
    case 0:
      return "Work";
    case 1:
      return "Short";
    case 2:
      return "Long";
    case 3:
      return "Cycles";
    default:
      return "";
  }
}

int getConfigValue(const AppState &state, int index) {
  switch (index) {
    case 0:
      return state.pomodoroSettings.workDurationMinutes;
    case 1:
      return state.pomodoroSettings.shortBreakMinutes;
    case 2:
      return state.pomodoroSettings.longBreakMinutes;
    case 3:
      return state.pomodoroSettings.cyclesBeforeLongBreak;
    default:
      return 0;
  }
}

void setConfigValue(AppState &state, int index, int delta) {
  switch (index) {
    case 0:
      state.pomodoroSettings.workDurationMinutes += delta;
      if (state.pomodoroSettings.workDurationMinutes < 1) {
        state.pomodoroSettings.workDurationMinutes = 1;
      }
      if (state.pomodoroSettings.workDurationMinutes > 60) {
        state.pomodoroSettings.workDurationMinutes = 60;
      }
      break;
    case 1:
      state.pomodoroSettings.shortBreakMinutes += delta;
      if (state.pomodoroSettings.shortBreakMinutes < 1) {
        state.pomodoroSettings.shortBreakMinutes = 1;
      }
      if (state.pomodoroSettings.shortBreakMinutes > 30) {
        state.pomodoroSettings.shortBreakMinutes = 30;
      }
      break;
    case 2:
      state.pomodoroSettings.longBreakMinutes += delta;
      if (state.pomodoroSettings.longBreakMinutes < 1) {
        state.pomodoroSettings.longBreakMinutes = 1;
      }
      if (state.pomodoroSettings.longBreakMinutes > 60) {
        state.pomodoroSettings.longBreakMinutes = 60;
      }
      break;
    case 3:
      state.pomodoroSettings.cyclesBeforeLongBreak += delta;
      if (state.pomodoroSettings.cyclesBeforeLongBreak < 1) {
        state.pomodoroSettings.cyclesBeforeLongBreak = 1;
      }
      if (state.pomodoroSettings.cyclesBeforeLongBreak > 8) {
        state.pomodoroSettings.cyclesBeforeLongBreak = 8;
      }
      break;
  }
}

void moveSelectionUp(int &index) {
  index--;
  if (index < 0) {
    index = kConfigItemCount - 1;
  }
}

void moveSelectionDown(int &index) {
  index++;
  if (index >= kConfigItemCount) {
    index = 0;
  }
}
}  // namespace

void PomodoroConfigScreen::handleCommand(AppState &state, InputCommand command) {
  if (state.isEditingConfigValue) {
    if (command == InputCommand::NavigateUp) {
      setConfigValue(state, state.selectedConfigIndex, 1);
      state.needsRender = true;
    }

    if (command == InputCommand::NavigateDown) {
      setConfigValue(state, state.selectedConfigIndex, -1);
      state.needsRender = true;
    }

    if (command == InputCommand::Select || command == InputCommand::Back) {
      state.isEditingConfigValue = false;
      state.needsRender = true;
    }

    return;
  }

  if (command == InputCommand::NavigateUp) {
    moveSelectionUp(state.selectedConfigIndex);
    state.needsRender = true;
  }

  if (command == InputCommand::NavigateDown) {
    moveSelectionDown(state.selectedConfigIndex);
    state.needsRender = true;
  }

  if (command == InputCommand::Select) {
    state.isEditingConfigValue = true;
    state.needsRender = true;
  }

  if (command == InputCommand::Back) {
    state.currentScreen = ScreenType::PomodoroMenu;
    state.needsRender = true;
  }
}

void PomodoroConfigScreen::render(const AppState &state, DisplayManager &display) {
  char line[17];
  const char *name = getConfigName(state.selectedConfigIndex);
  const int value = getConfigValue(state, state.selectedConfigIndex);

  if (state.isEditingConfigValue) {
    snprintf(line, sizeof(line), "Edit %s", name);
    display.printLine(0, line);

    snprintf(line, sizeof(line), "%d %s", value, state.selectedConfigIndex == 3 ? "cycles" : "min");
    display.printLine(1, line);
    return;
  }

  display.printLine(0, "Configure");
  snprintf(line, sizeof(line), "> %s: %d", name, value);
  display.printLine(1, line);
}