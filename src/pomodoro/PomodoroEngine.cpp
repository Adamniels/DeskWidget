#include "PomodoroEngine.h"

namespace {
void requestRender(AppState &state) {
  state.needsRender = true;
}
}  // namespace

void PomodoroEngine::startWorkPhase(AppState &state, unsigned long now) {
  PomodoroSession &session = state.pomodoroSession;
  session.currentPhase = PomodoroPhase::Work;
  session.remainingSeconds = state.pomodoroSettings.workDurationMinutes * 60;
  lastTickMs_ = now;
  requestRender(state);
}

void PomodoroEngine::startShortBreakPhase(AppState &state, unsigned long now) {
  PomodoroSession &session = state.pomodoroSession;
  session.currentPhase = PomodoroPhase::ShortBreak;
  session.remainingSeconds = state.pomodoroSettings.shortBreakMinutes * 60;
  lastTickMs_ = now;
  requestRender(state);
}

void PomodoroEngine::startLongBreakPhase(AppState &state, unsigned long now) {
  PomodoroSession &session = state.pomodoroSession;
  session.currentPhase = PomodoroPhase::LongBreak;
  session.remainingSeconds = state.pomodoroSettings.longBreakMinutes * 60;
  lastTickMs_ = now;
  requestRender(state);
}

void PomodoroEngine::completeSession(AppState &state, unsigned long now) {
  PomodoroSession &session = state.pomodoroSession;
  session.currentPhase = PomodoroPhase::Completed;
  session.remainingSeconds = 0;
  session.isRunning = false;
  session.isPaused = false;
  lastTickMs_ = now;
  requestRender(state);
}

void PomodoroEngine::startSession(AppState &state, unsigned long now) {
  PomodoroSession &session = state.pomodoroSession;
  session.isRunning = true;
  session.isPaused = false;
  session.currentCycle = 1;
  startWorkPhase(state, now);
}

void PomodoroEngine::pauseResume(AppState &state) {
  PomodoroSession &session = state.pomodoroSession;

  if (!session.isRunning || session.currentPhase == PomodoroPhase::Completed) {
    return;
  }

  session.isPaused = !session.isPaused;
  requestRender(state);
}

void PomodoroEngine::stopSession(AppState &state) {
  PomodoroSession &session = state.pomodoroSession;
  session.currentPhase = PomodoroPhase::Work;
  session.remainingSeconds = 0;
  session.currentCycle = 0;
  session.isRunning = false;
  session.isPaused = false;
  requestRender(state);
}

void PomodoroEngine::skipPhase(AppState &state, unsigned long now) {
  PomodoroSession &session = state.pomodoroSession;

  if (!session.isRunning || session.currentPhase == PomodoroPhase::Completed) {
    return;
  }

  transitionToNextPhase(state, now);
}

void PomodoroEngine::update(AppState &state, unsigned long now) {
  PomodoroSession &session = state.pomodoroSession;

  if (!session.isRunning || session.isPaused || session.currentPhase == PomodoroPhase::Completed) {
    return;
  }

  while (now - lastTickMs_ >= 1000UL) {
    lastTickMs_ += 1000UL;

    if (session.remainingSeconds > 0) {
      session.remainingSeconds--;
    }

    if (session.remainingSeconds <= 0) {
      transitionToNextPhase(state, now);
      break;
    }

    requestRender(state);
  }
}

void PomodoroEngine::transitionToNextPhase(AppState &state, unsigned long now) {
  PomodoroSession &session = state.pomodoroSession;

  switch (session.currentPhase) {
    case PomodoroPhase::Work:
      if (session.currentCycle >= state.pomodoroSettings.cyclesBeforeLongBreak) {
        completeSession(state, now);
      } else {
        startShortBreakPhase(state, now);
      }
      return;

    case PomodoroPhase::ShortBreak:
      session.currentCycle++;
      startWorkPhase(state, now);
      return;

    case PomodoroPhase::LongBreak:
      session.currentCycle++;
      startWorkPhase(state, now);
      return;

    case PomodoroPhase::Completed:
    default:
      return;
  }
}