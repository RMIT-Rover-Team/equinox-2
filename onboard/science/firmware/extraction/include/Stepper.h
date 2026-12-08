// Non-blocking stepper driver for one axis with a limit switch at each end.
// Call tick() every time through loop(); it never blocks while moving.
//
// Limit switches are wired NC with an external pull-up, so each pin reads:
//   LOW  = not pressed (closed)
//   HIGH = pressed OR wire broken / connector unplugged (fail-safe)
//
// Position is in microsteps, positive towards limit switch B. It starts at 0
// wherever the axis is at power-on, so absolute targets only mean something
// once the axis has been homed.
#pragma once

#include <Arduino.h>
#include <BoardConfig.h>

// 1 = print what each stepper is doing to Serial; 0 = compile the prints out.
// Prints happen on events plus every 100 steps, not every step: at 9600 baud
// each character takes ~1 ms, so per-step prints would slow stepping a lot.
#ifndef STEPPER_DEBUG
#define STEPPER_DEBUG 1
#endif

class Stepper {
public:
  Stepper(const AxisPins &pins, const StepperConfig &config);

  void begin();                     // configure pins; call once from setup()
  void tick();                      // call every loop(); steps when one is due

  void move_steps(int16_t steps);   // relative move in command units (see microsteps_per_unit); adds to any move in progress
  void stop();                      // finish the current pulse, then hold

  int32_t position() const { return position_; }
  bool moving() const { return position_ != target_ || step_high_; }
  bool at_limit() const;

  bool limit_pressed() const;       // debounced read of this axis's limit line
private:
  const AxisPins &pins_;
  const StepperConfig &config_;
  int32_t position_ = 0;
  int32_t target_ = 0;
  int8_t direction_ = 0;            // +1 towards B, -1 towards A, 0 not yet set
  int8_t blocked_direction_ = 0;
  bool step_high_ = false;
  uint32_t last_edge_us_ = 0;
#if STEPPER_DEBUG
  bool was_moving_ = false;         // for printing "start" / "reached" once per move
  void log_prefix() const;          // prints "[S<step pin>] "
#endif
};
