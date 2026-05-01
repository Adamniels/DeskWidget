#include "HomeScreen.h"

void HomeScreen::handleCommand(AppState &state, InputCommand command) {
  if (command == InputCommand::Back) {
    state.currentScreen = ScreenType::MainMenu;
    state.needsRender = true;
  }
}

void HomeScreen::render(const AppState &, DisplayManager &display) {
  display.printLine(0, "Home");
  display.printLine(1, "Placeholder");
}