#include <Arduino.h>

#include "audio/BuzzerService.h"
#include "core/AppState.h"
#include "core/ScreenManager.h"
#include "display/DisplayManager.h"
#include "indicators/LedService.h"
#include "input/InputCommand.h"
#include "input/RemoteInput.h"
#include "pomodoro/PomodoroEngine.h"

namespace {
DisplayManager displayManager;
RemoteInput remoteInput;
BuzzerService buzzerService;
LedService ledService;
ScreenManager screenManager;
PomodoroEngine pomodoroEngine;
AppState appState;

InputCommand readInput() {
  return remoteInput.read();
}

void handleCommand(InputCommand command) {
  screenManager.handleCommand(appState, pomodoroEngine, command);
}

void updatePomodoro() {
  pomodoroEngine.update(appState, millis());
}

void updateOutputs() {
  buzzerService.update(appState);
  ledService.update(appState);
}

void renderIfNeeded() {
  if (!appState.needsRender) {
    return;
  }

  screenManager.render(appState, displayManager);
  appState.needsRender = false;
}
}  // namespace

void setup() {
  displayManager.begin();
  remoteInput.begin();
  buzzerService.begin();
  ledService.begin();

  appState.currentScreen = ScreenType::MainMenu;
  appState.needsRender = true;

  renderIfNeeded();
}

void loop() {
  InputCommand command = readInput();

  if (command != InputCommand::None) {
    handleCommand(command);
  }

  updatePomodoro();
  updateOutputs();
  renderIfNeeded();
}