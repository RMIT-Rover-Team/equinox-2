#pragma once

#include <Arduino.h>
#include <BoardConfig.h>

class Heater {
public:
  Heater(const HeaterPins &pins);

  void begin();                     // configure pins; call once from setup()

  void set_status(bool heater_status);        // absolute target position, in microsteps
  void stop();                                // turn off
  int32_t is_on() const { return status_; }

private:
  const HeaterPins &pins_;
  bool status_ = false;
};
