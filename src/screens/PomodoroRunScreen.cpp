#include "PomodoroRunScreen.h"

namespace {
const char *getPhaseLabel(const PomodoroSession &session) {
  if (session.isPaused) {
    return "PAUSE";
  }

  switch (session.currentPhase) {
    case PomodoroPhase::Work:
      return "WORK";
    case PomodoroPhase::ShortBreak:
      return "SHORT";
    case PomodoroPhase::LongBreak:
      return "LONG";
    case PomodoroPhase::Completed:
      return "DONE";
  }

  return "";
}

const char *getNextLabel(const AppState &state) {
  const PomodoroSession &session = state.pomodoroSession;

  if (session.currentPhase == PomodoroPhase::Completed) {
    return "Session done";
  }

  if (session.currentPhase == PomodoroPhase::Work) {
    if (session.currentCycle >= state.pomodoroSettings.cyclesBeforeLongBreak) {
      return "LONG";
    }

    return "SHORT";
  }

  return "WORK";
}

void formatTime(int totalSeconds, char *buffer, size_t bufferSize) {
  int minutes = totalSeconds / 60;
  int seconds = totalSeconds % 60;
  snprintf(buffer, bufferSize, "%02d:%02d", minutes, seconds);
}
}  // namespace

void PomodoroRunScreen::handleCommand(AppState &state, PomodoroEngine &engine, InputCommand command) {
  if (command == InputCommand::Select || command == InputCommand::PauseResume) {
    engine.pauseResume(state);
  }

  if (command == InputCommand::Back || command == InputCommand::StopSession) {
    engine.stopSession(state);
    state.currentScreen = ScreenType::PomodoroMenu;
    state.needsRender = true;
  }

  if (command == InputCommand::SkipPhase) {
    engine.skipPhase(state, millis());
  }
}

void PomodoroRunScreen::render(const AppState &state, DisplayManager &display) {
  const PomodoroSession &session = state.pomodoroSession;
  char topLine[17];
  char timeText[6];
  char bottomLine[17];

  formatTime(session.remainingSeconds, timeText, sizeof(timeText));
  snprintf(topLine, sizeof(topLine), "%s %s", getPhaseLabel(session), timeText);
  display.printLine(0, topLine);

  if (session.currentPhase == PomodoroPhase::Completed) {
    display.printLine(1, "Session done");
    return;
  }

  snprintf(bottomLine, sizeof(bottomLine), "Next: %s", getNextLabel(state));
  display.printLine(1, bottomLine);
}