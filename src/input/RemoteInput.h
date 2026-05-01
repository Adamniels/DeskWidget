#pragma once

#include "InputCommand.h"

class RemoteInput {
public:
  void begin();
  InputCommand read();
};