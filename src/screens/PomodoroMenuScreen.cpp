#include "PomodoroMenuScreen.h"

namespace {
const char *const kPomodoroMenuItems[] = {"Start", "Configure"};
constexpr int kPomodoroMenuItemCount = 2;

void moveSelectionUp(int &index) {
  index--;
  if (index < 0) {
    index = kPomodoroMenuItemCount - 1;
  }
}

void moveSelectionDown(int &index) {
  index++;
  if (index >= kPomodoroMenuItemCount) {
    index = 0;
  }
}
}  // namespace

void PomodoroMenuScreen::handleCommand(AppState &state, PomodoroEngine &engine, InputCommand command) {
  if (command == InputCommand::NavigateUp) {
    moveSelectionUp(state.selectedPomodoroMenuIndex);
    state.needsRender = true;
  }

  if (command == InputCommand::NavigateDown) {
    moveSelectionDown(state.selectedPomodoroMenuIndex);
    state.needsRender = true;
  }

  if (command == InputCommand::Select) {
    if (state.selectedPomodoroMenuIndex == 0) {
      engine.startSession(state, millis());
      state.currentScreen = ScreenType::PomodoroRun;
    } else {
      state.currentScreen = ScreenType::PomodoroConfig;
    }

    state.needsRender = true;
  }

  if (command == InputCommand::Back) {
    state.currentScreen = ScreenType::MainMenu;
    state.needsRender = true;
  }
}

void PomodoroMenuScreen::render(const AppState &state, DisplayManager &display) {
  char line[17];

  display.printLine(0, "Pomodoro");
  snprintf(line, sizeof(line), "> %s", kPomodoroMenuItems[state.selectedPomodoroMenuIndex]);
  display.printLine(1, line);
}