#pragma once

#include <Arduino.h>
#include <BoardConfig.h>
#include <MathModels/pid_calc.hpp>

constexpr float Kp = 0.1f;
constexpr float Ki = 0.0f;
constexpr float Kd = 0.0f;
class Heater {
public:
  Heater(const HeaterPins &pins);

  void begin();                     // configure pins; call once from setup()
  void set_enabled(bool on);        // absolute target position, in microsteps
  void stop();                      // turn off
  void tick(float temperature_c);
  int32_t is_on() const { return output_on_; }
  // if heater Sel is 0, on value applies to pin a
  // if heater sel is 1, on value applies to pin b 
  void write(bool on, bool heaterSel);

private:

  PID_Calc pid_{Kp, Ki, Kd, 0.0f, 1.0f};
  const HeaterPins &pins_;
  bool enabled_ = false;
  bool output_on_ = false;
  float duty_ = 0;
  uint32_t last_pid_ms_ = 0;
  uint32_t window_start_ms_ = 0;
};
