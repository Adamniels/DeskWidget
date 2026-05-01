#include "ScreenManager.h"

#include "../screens/HomeScreen.h"
#include "../screens/MainMenuScreen.h"
#include "../screens/PomodoroConfigScreen.h"
#include "../screens/PomodoroMenuScreen.h"
#include "../screens/PomodoroRunScreen.h"

namespace {
void renderBootScreen(DisplayManager &display) {
  display.printLine(0, "Boot");
  display.printLine(1, "Starting...");
}
}  // namespace

void ScreenManager::handleCommand(AppState &state, PomodoroEngine &engine, InputCommand command) {
  if (command == InputCommand::None) {
    return;
  }

  switch (state.currentScreen) {
    case ScreenType::Boot:
    case ScreenType::MainMenu:
      MainMenuScreen::handleCommand(state, command);
      break;
    case ScreenType::Home:
      HomeScreen::handleCommand(state, command);
      break;
    case ScreenType::PomodoroMenu:
      PomodoroMenuScreen::handleCommand(state, engine, command);
      break;
    case ScreenType::PomodoroConfig:
      PomodoroConfigScreen::handleCommand(state, command);
      break;
    case ScreenType::PomodoroRun:
      PomodoroRunScreen::handleCommand(state, engine, command);
      break;
  }
}

void ScreenManager::render(const AppState &state, DisplayManager &display) const {
  switch (state.currentScreen) {
    case ScreenType::Boot:
      renderBootScreen(display);
      break;
    case ScreenType::MainMenu:
      MainMenuScreen::render(state, display);
      break;
    case ScreenType::Home:
      HomeScreen::render(state, display);
      break;
    case ScreenType::PomodoroMenu:
      PomodoroMenuScreen::render(state, display);
      break;
    case ScreenType::PomodoroConfig:
      PomodoroConfigScreen::render(state, display);
      break;
    case ScreenType::PomodoroRun:
      PomodoroRunScreen::render(state, display);
      break;
  }
}