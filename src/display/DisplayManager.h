#pragma once

#include <Arduino.h>
#include <LiquidCrystal.h>

class DisplayManager {
public:
  DisplayManager();

  void begin();
  void clearRow(int row);
  void printLine(int row, const char *text);
  void printAt(int col, int row, const char *text);
  void printAt(int col, int row, int value);

private:
  LiquidCrystal lcd_;
};