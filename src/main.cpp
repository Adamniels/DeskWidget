#include <Arduino.h>
#include <LiquidCrystal.h>
#include <IRremote.hpp>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

#define IR_PIN 9

enum InputCommand {
  None,
  NavigateUp,
  NavigateDown,
  Select,
  Back
};

enum Screen {
  MainMenu,
  HomeScreen,
  PomodoroMenu,
  PomodoroRunScreen,
  PomodoroConfigScreen
};

enum PomodoroPhase {
  Work,
  ShortBreak,
  LongBreak,
  Completed
};

struct PomodoroSettings {
  int workMinutes;
  int shortBreakMinutes;
  int longBreakMinutes;
  int cyclesBeforeLongBreak;
};

struct PomodoroSession {
  PomodoroPhase phase;
  int remainingSeconds;
  int currentCycle;
  bool isRunning;
  bool isPaused;
};

Screen currentScreen = MainMenu;

int selectedMainMenuIndex = 0;
int selectedPomodoroMenuIndex = 0;
int selectedConfigIndex = 0;

bool isEditingConfigValue = false;

PomodoroSettings settings = {
  25,
  5,
  15,
  4
};

PomodoroSession session;
unsigned long lastTimerUpdate = 0;

const int mainMenuItemCount = 2;
const char* mainMenuItems[] = { "Home", "Pomodoro" };

const int pomodoroMenuItemCount = 2;
const char* pomodoroMenuItems[] = { "Start", "Configure" };

InputCommand mapButtonToCommand(int button) {
  switch (button) {
    case 9:  return NavigateUp;
    case 7:  return NavigateDown;
    case 64: return Select;
    case 13: return Back;
    default: return None;
  }
}

void clearRow(int row) {
  lcd.setCursor(0, row);
  lcd.print("                ");
}

void moveSelectionUp(int &index, int itemCount) {
  index--;
  if (index < 0) index = itemCount - 1;
}

void moveSelectionDown(int &index, int itemCount) {
  index++;
  if (index >= itemCount) index = 0;
}

const char* getPhaseName(PomodoroPhase phase) {
  switch (phase) {
    case Work: return "WORK";
    case ShortBreak: return "SHORT";
    case LongBreak: return "LONG";
    case Completed: return "DONE";
  }
  return "";
}

void formatTime(int totalSeconds, char* buffer) {
  int minutes = totalSeconds / 60;
  int seconds = totalSeconds % 60;
  sprintf(buffer, "%02d:%02d", minutes, seconds);
}

int getSelectedConfigValue() {
  switch (selectedConfigIndex) {
    case 0: return settings.workMinutes;
    case 1: return settings.shortBreakMinutes;
    case 2: return settings.longBreakMinutes;
    case 3: return settings.cyclesBeforeLongBreak;
  }

  return 0;
}

const char* getSelectedConfigName() {
  switch (selectedConfigIndex) {
    case 0: return "Work";
    case 1: return "Short";
    case 2: return "Long";
    case 3: return "Cycles";
  }

  return "";
}

void changeSelectedConfigValue(int amount) {
  switch (selectedConfigIndex) {
    case 0:
      settings.workMinutes += amount;
      if (settings.workMinutes < 1) settings.workMinutes = 1;
      if (settings.workMinutes > 60) settings.workMinutes = 60;
      break;

    case 1:
      settings.shortBreakMinutes += amount;
      if (settings.shortBreakMinutes < 1) settings.shortBreakMinutes = 1;
      if (settings.shortBreakMinutes > 30) settings.shortBreakMinutes = 30;
      break;

    case 2:
      settings.longBreakMinutes += amount;
      if (settings.longBreakMinutes < 1) settings.longBreakMinutes = 1;
      if (settings.longBreakMinutes > 60) settings.longBreakMinutes = 60;
      break;

    case 3:
      settings.cyclesBeforeLongBreak += amount;
      if (settings.cyclesBeforeLongBreak < 1) settings.cyclesBeforeLongBreak = 1;
      if (settings.cyclesBeforeLongBreak > 8) settings.cyclesBeforeLongBreak = 8;
      break;
  }
}

void renderMainMenu() {
  lcd.setCursor(0, 0);
  lcd.print("Main Menu       ");

  clearRow(1);
  lcd.setCursor(0, 1);
  lcd.print("> ");
  lcd.print(mainMenuItems[selectedMainMenuIndex]);
}

void renderHomeScreen() {
  lcd.setCursor(0, 0);
  lcd.print("Home            ");
  lcd.setCursor(0, 1);
  lcd.print("Placeholder     ");
}

void renderPomodoroMenu() {
  lcd.setCursor(0, 0);
  lcd.print("Pomodoro        ");

  clearRow(1);
  lcd.setCursor(0, 1);
  lcd.print("> ");
  lcd.print(pomodoroMenuItems[selectedPomodoroMenuIndex]);
}

void renderPomodoroConfigScreen() {
  if (isEditingConfigValue) {
    lcd.setCursor(0, 0);
    lcd.print("Edit ");
    lcd.print(getSelectedConfigName());
    lcd.print("        ");

    clearRow(1);
    lcd.setCursor(0, 1);
    lcd.print(getSelectedConfigValue());

    if (selectedConfigIndex == 3) {
      lcd.print(" cycles");
    } else {
      lcd.print(" min");
    }

    return;
  }

  lcd.setCursor(0, 0);
  lcd.print("Configure       ");

  clearRow(1);
  lcd.setCursor(0, 1);
  lcd.print("> ");
  lcd.print(getSelectedConfigName());
  lcd.print(": ");
  lcd.print(getSelectedConfigValue());
}

void renderPomodoroRunScreen() {
  char timeText[6];
  formatTime(session.remainingSeconds, timeText);

  lcd.setCursor(0, 0);

  if (session.isPaused) {
    lcd.print("PAUSE ");
  } else {
    lcd.print(getPhaseName(session.phase));
    lcd.print(" ");
  }

  lcd.print(timeText);
  lcd.print("     ");

  lcd.setCursor(0, 1);

  if (session.phase == Completed) {
    lcd.print("Session done    ");
  } else {
    lcd.print("Cycle ");
    lcd.print(session.currentCycle);
    lcd.print("/");
    lcd.print(settings.cyclesBeforeLongBreak);
    lcd.print("          ");
  }
}

void renderScreen() {
  switch (currentScreen) {
    case MainMenu:
      renderMainMenu();
      break;
    case HomeScreen:
      renderHomeScreen();
      break;
    case PomodoroMenu:
      renderPomodoroMenu();
      break;
    case PomodoroRunScreen:
      renderPomodoroRunScreen();
      break;
    case PomodoroConfigScreen:
      renderPomodoroConfigScreen();
      break;
  }
}

void startPomodoroSession() {
  session.phase = Work;
  session.remainingSeconds = settings.workMinutes * 60;
  session.currentCycle = 1;
  session.isRunning = true;
  session.isPaused = false;
  lastTimerUpdate = millis();
}

void moveToNextPomodoroPhase() {
  if (session.phase == Work) {
    if (session.currentCycle >= settings.cyclesBeforeLongBreak) {
      session.phase = Completed;
      session.remainingSeconds = 0;
      session.isRunning = false;
      session.isPaused = false;
      return;
    }

    session.phase = ShortBreak;
    session.remainingSeconds = settings.shortBreakMinutes * 60;
    return;
  }

  if (session.phase == ShortBreak || session.phase == LongBreak) {
    session.currentCycle++;
    session.phase = Work;
    session.remainingSeconds = settings.workMinutes * 60;
  }
}

void updatePomodoroTimer() {
  if (currentScreen != PomodoroRunScreen) return;
  if (!session.isRunning || session.isPaused) return;

  unsigned long now = millis();

  if (now - lastTimerUpdate >= 1000) {
    lastTimerUpdate = now;

    if (session.remainingSeconds > 0) {
      session.remainingSeconds--;
    }

    if (session.remainingSeconds <= 0) {
      moveToNextPomodoroPhase();
    }

    renderPomodoroRunScreen();
  }
}

void handleMainMenuCommand(InputCommand command) {
  if (command == NavigateUp) {
    moveSelectionUp(selectedMainMenuIndex, mainMenuItemCount);
  }

  if (command == NavigateDown) {
    moveSelectionDown(selectedMainMenuIndex, mainMenuItemCount);
  }

  if (command == Select) {
    if (selectedMainMenuIndex == 0) currentScreen = HomeScreen;
    if (selectedMainMenuIndex == 1) currentScreen = PomodoroMenu;
  }
}

void handleHomeCommand(InputCommand command) {
  if (command == Back) {
    currentScreen = MainMenu;
  }
}

void handlePomodoroMenuCommand(InputCommand command) {
  if (command == NavigateUp) {
    moveSelectionUp(selectedPomodoroMenuIndex, pomodoroMenuItemCount);
  }

  if (command == NavigateDown) {
    moveSelectionDown(selectedPomodoroMenuIndex, pomodoroMenuItemCount);
  }

  if (command == Select) {
    if (selectedPomodoroMenuIndex == 0) {
      startPomodoroSession();
      currentScreen = PomodoroRunScreen;
    }

    if (selectedPomodoroMenuIndex == 1) {
      currentScreen = PomodoroConfigScreen;
    }
  }

  if (command == Back) {
    currentScreen = MainMenu;
  }
}

void handlePomodoroConfigCommand(InputCommand command) {
  if (isEditingConfigValue) {
    if (command == NavigateUp) {
      changeSelectedConfigValue(1);
    }

    if (command == NavigateDown) {
      changeSelectedConfigValue(-1);
    }

    if (command == Back || command == Select) {
      isEditingConfigValue = false;
    }

    return;
  }

  if (command == NavigateUp) {
    moveSelectionUp(selectedConfigIndex, 4);
  }

  if (command == NavigateDown) {
    moveSelectionDown(selectedConfigIndex, 4);
  }

  if (command == Select) {
    isEditingConfigValue = true;
  }

  if (command == Back) {
    currentScreen = PomodoroMenu;
  }
}

void handlePomodoroRunCommand(InputCommand command) {
  if (command == Select) {
    session.isPaused = !session.isPaused;
  }

  if (command == Back) {
    session.isRunning = false;
    session.isPaused = false;
    currentScreen = PomodoroMenu;
  }
}

void handleCommand(InputCommand command) {
  if (command == None) return;

  switch (currentScreen) {
    case MainMenu:
      handleMainMenuCommand(command);
      break;
    case HomeScreen:
      handleHomeCommand(command);
      break;
    case PomodoroMenu:
      handlePomodoroMenuCommand(command);
      break;
    case PomodoroConfigScreen:
      handlePomodoroConfigCommand(command);
      break;
    case PomodoroRunScreen:
      handlePomodoroRunCommand(command);
      break;
  }

  renderScreen();
}

void setup() {
  lcd.begin(16, 2);
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);

  renderScreen();
}

void loop() {
  if (IrReceiver.decode()) {
    if (IrReceiver.decodedIRData.flags != IRDATA_FLAGS_IS_REPEAT) {
      int button = IrReceiver.decodedIRData.command;
      InputCommand command = mapButtonToCommand(button);

      handleCommand(command);
    }

    IrReceiver.resume();
  }

  updatePomodoroTimer();
}