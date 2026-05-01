#include "DisplayManager.h"

namespace {
constexpr int kLcdColumns = 16;
constexpr int kLcdRows = 2;
}

DisplayManager::DisplayManager() : lcd_(12, 11, 5, 4, 3, 2) {}

void DisplayManager::begin() {
  lcd_.begin(kLcdColumns, kLcdRows);
}

void DisplayManager::clearRow(int row) {
  lcd_.setCursor(0, row);
  lcd_.print(F("                "));
}

void DisplayManager::printLine(int row, const char *text) {
  clearRow(row);
  printAt(0, row, text);
}

void DisplayManager::printAt(int col, int row, const char *text) {
  lcd_.setCursor(col, row);
  lcd_.print(text);
}

void DisplayManager::printAt(int col, int row, int value) {
  lcd_.setCursor(col, row);
  lcd_.print(value);
}