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

constexpr AxisPins AxisA{
    .stepper = {.dir = 2, .step = 3, .ms1 = 4, .ms2 = 7},   // PD2, PD3, PD4, PD7
    .limit  = PIN_PB6,                // J2, J3 (MiniCore: D20, D21)
};
constexpr AxisPins AxisB{
    .stepper = {.dir = A0, .step = A1, .ms1 = A2, .ms2 = A3},   // PC0, PC1, PC2, PC3
    .limit  = PIN_PB7,                // J2, J3 (MiniCore: D20, D21)
};

constexpr StepperConfig StepperAConfig{
    .micro_mode          = 8,
    .step_half_period_us = 1000,  // 500 steps/s
    .dir_toward_a        = LOW,
    .dir_toward_b        = HIGH,
};

constexpr StepperConfig StepperBConfig{
    .micro_mode          = 8,
    .step_half_period_us = 1000,  // 500 steps/s
    .dir_toward_a        = LOW,
    .dir_toward_b        = HIGH,
};

constexpr uint8_t DetectionHeightDeviceId = 0x1;
constexpr uint8_t DetectionLateralDeviceId = 0x2;

// Microsteps per full revolution.
constexpr uint16_t StepsPerRev = 200 * StepperAConfig.micro_mode;

// Safety: give up if no switch is reached within 50 revolutions.
// 32-bit: 50 * 1600 = 80000 doesn't fit in int16_t.
constexpr uint32_t MaxStepsPerRun = 50UL * StepsPerRev;

}  // namespace BoardConfig
