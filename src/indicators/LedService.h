#pragma once

#include "../core/AppState.h"

class LedService {
public:
  void begin();
  void update(const AppState &state);
};