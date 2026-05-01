#include "CommandMapper.h"

InputCommand CommandMapper::map(uint8_t rawCommand) {
  switch (rawCommand) {
    case 9:
      return InputCommand::NavigateUp;
    case 7:
      return InputCommand::NavigateDown;
    case 64:
      return InputCommand::Select;
    case 13:
      return InputCommand::Back;
    default:
      return InputCommand::None;
  }
}