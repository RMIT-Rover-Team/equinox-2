#pragma once

#include <Arduino.h>
#include <BoardConfig.h>

class Laser {
public:
  Laser(const uint8_t pin);

  void begin();                     // configure pins; call once from setup()

  void set_status(bool heater_status);        // absolute target position, in microsteps
  void stop();                                // turn off
  int32_t is_on() const { return status_; }

private:
  const uint8_t pin_;
  bool status_ = false;
};
