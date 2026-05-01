#include "MainMenuScreen.h"

namespace {
const char *const kMainMenuItems[] = {"Home", "Pomodoro"};
constexpr int kMainMenuItemCount = 2;

void moveSelectionUp(int &index) {
  index--;
  if (index < 0) {
    index = kMainMenuItemCount - 1;
  }
}

void moveSelectionDown(int &index) {
  index++;
  if (index >= kMainMenuItemCount) {
    index = 0;
  }
}
}  // namespace

void MainMenuScreen::handleCommand(AppState &state, InputCommand command) {
  if (command == InputCommand::NavigateUp) {
    moveSelectionUp(state.selectedMainMenuIndex);
    state.needsRender = true;
  }

  if (command == InputCommand::NavigateDown) {
    moveSelectionDown(state.selectedMainMenuIndex);
    state.needsRender = true;
  }

  if (command == InputCommand::Select) {
    state.currentScreen = state.selectedMainMenuIndex == 0 ? ScreenType::Home : ScreenType::PomodoroMenu;
    state.needsRender = true;
  }
}

void MainMenuScreen::render(const AppState &state, DisplayManager &display) {
  char line[17];

  display.printLine(0, "Main Menu");
  snprintf(line, sizeof(line), "> %s", kMainMenuItems[state.selectedMainMenuIndex]);
  display.printLine(1, line);
}