#pragma once

#include "pins_arduino.h"
#include <Arduino.h>  // LOW, HIGH, PB6, PB7
#include <stdint.h>

struct StepperPins {
  uint8_t dir;
  uint8_t step;
  uint8_t ms1;
  uint8_t ms2;
};


struct AxisPins {
  StepperPins stepper;
  uint8_t limit;
};

struct StepperConfig {
  uint8_t micro_mode;              // microstep divider: 8 = 1/8 stepping
  uint16_t step_half_period_us;    // half of one step period; lower = faster
  uint8_t dir_toward_a;            // DIR level that moves toward limit switch A
  uint8_t dir_toward_b;            // DIR level that moves toward limit switch B
};

namespace BoardConfig {

constexpr AxisPins DrillHeightAxis{
    .stepper = {.dir = 2, .step = 3, .ms1 = 4, .ms2 = 7},   // PD2, PD3, PD4, PD7
    .limit  = PIN_PB6,                // J2, J3 (MiniCore: D20, D21)
};

constexpr StepperConfig DrillHeightConfig{
    .micro_mode          = 8,
    .step_half_period_us = 1000,  // 500 steps/s
    .dir_toward_a        = LOW,
    .dir_toward_b        = HIGH,
};

constexpr uint8_t DrillHeightDeviceId = 0x0;

// Microsteps per full revolution.
constexpr uint16_t StepsPerRev = 200 * DrillHeightConfig.micro_mode;

// Safety: give up if no switch is reached within 50 revolutions.
// 32-bit: 50 * 1600 = 80000 doesn't fit in int16_t.
constexpr uint32_t MaxStepsPerRun = 50UL * StepsPerRev;

}  // namespace BoardConfig
