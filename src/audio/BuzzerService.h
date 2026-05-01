#pragma once

#include "../core/AppState.h"

class BuzzerService {
public:
  void begin();
  void update(const AppState &state);
};