#include "BuzzerService.h"

#include <Arduino.h>

namespace {
constexpr int kBuzzerPin = 8;
}

void BuzzerService::begin() {
  pinMode(kBuzzerPin, OUTPUT);
  digitalWrite(kBuzzerPin, LOW);
}

void BuzzerService::update(const AppState &state) {
  (void)state;

  // TODO: Work start -> 1 medium beep.
  // TODO: Short break -> 2 short beeps.
  // TODO: Long break -> 1 long + 1 short.
  // TODO: Session complete -> 3 short + 1 long.
}