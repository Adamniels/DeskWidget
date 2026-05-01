#include "RemoteInput.h"

#include <Arduino.h>
#include <IRremote.hpp>

#include "CommandMapper.h"

namespace {
constexpr int kIrReceiverPin = 9;
}

void RemoteInput::begin() {
  IrReceiver.begin(kIrReceiverPin, ENABLE_LED_FEEDBACK);
}

InputCommand RemoteInput::read() {
  InputCommand command = InputCommand::None;

  if (IrReceiver.decode()) {
    if (IrReceiver.decodedIRData.flags != IRDATA_FLAGS_IS_REPEAT) {
      command = CommandMapper::map(IrReceiver.decodedIRData.command);
    }

    IrReceiver.resume();
  }

  return command;
}