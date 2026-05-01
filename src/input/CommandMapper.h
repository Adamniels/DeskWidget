#pragma once

#include <Arduino.h>

#include "InputCommand.h"

class CommandMapper {
public:
  static InputCommand map(uint8_t rawCommand);
};