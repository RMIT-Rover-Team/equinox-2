#pragma once

#include "pins_arduino.h"
#include <Arduino.h>  // LOW, HIGH, PB6, PB7
#include <stdint.h>

#include <Mux.h>
#include <Thermistor.h>

struct StepperPins {
  uint8_t dir;
  uint8_t step;
  uint8_t ms1;
  uint8_t ms2;
};


struct AxisPins {
  StepperPins stepper;
  // Reads the axis's limit-switch line once, with no debouncing: true when it
  // reads HIGH (switch pressed, or the NC loop is open circuit). Stepper does
  // the debouncing. A function so each board can wire the line differently.
  bool (*limit_line_high)();
};

struct StepperConfig {
  uint8_t micro_mode;              // microstep divider: 8 = 1/8 stepping
  uint16_t step_half_period_us;    // half of one step period; lower = faster
  uint8_t dir_toward_a;            // DIR level that moves toward limit switch A
  uint8_t dir_toward_b;            // DIR level that moves toward limit switch B
  uint8_t microsteps_per_unit;    //
};

struct HeaterPins {
  uint8_t a;
  uint8_t b;
};

namespace BoardConfig {

// 74HC4051 multiplexer. Select lines on PC0..PC2, common (Z, mux pin 3) on
// ADC6, which is analog-only on the ATmega328P: read it with analogRead.
constexpr MuxPins Mux{
    .s0 = PIN_PC0,      // A0, chip pin 23 -> mux S0 (pin 11)
    .s1 = PIN_PC1,      // A1, chip pin 24 -> mux S1 (pin 10)
    .s2 = PIN_PC2,      // A2, chip pin 25 -> mux S2 (pin 9)
    .common_adc = A6,   // ADC6, chip pin 19 <- mux Z (pin 3)
};

// Heating is pd3 and pd4
// Thermostat is ADC7
//
// Drill height limit switches (NC, in series) are on mux Y0 (mux pin 13).
constexpr uint8_t DrillLimitMuxChannel = 0;

// ADC reading above which the limit line counts as HIGH (pressed / open).
// NC + pull-up: ~0 when closed, ~1023 when pressed or disconnected.
constexpr int LimitHighThreshold = 512;

// Arduino pin numbers (what pinMode/digitalWrite take), not chip pin numbers.
constexpr AxisPins DrillHeightAxis{
    .stepper = {.dir = PIN_PD6, .step = PIN_PD7, .ms1 = PIN_PD2, .ms2 = PIN_PD5},  // D6, D7, D2, D5 (chip pins 10, 11, 32, 9)
    .limit_line_high = [] {
      return mux_read(Mux, DrillLimitMuxChannel) > LimitHighThreshold;
    },
};

// Heating is pd3 and pd4
// Thermostat is ADC7

constexpr StepperConfig DrillHeightConfig{
    .micro_mode          = 1,    // take full steps
    .step_half_period_us = 200,  // 1000 steps/s
    .dir_toward_a        = LOW,
    .dir_toward_b        = HIGH,
    .microsteps_per_unit = 4,
};

constexpr HeaterPins HeaterPins{
  .a = PIN_PD3,
  .b = PIN_PD4
};

constexpr uint8_t DrillHeightDeviceId = 0x0;
constexpr uint8_t HeaterOneDeviceId = 0x4;
constexpr uint8_t HeaterTwoDeviceId = 0x5; 

// Science device IDs, per the CAN standard (docs/.../standards/canbus.mdx):
//   [ID segment: 2 bits][function select: 1 bit][channel: 2 bits]
// Function select is 1 only for temperature broadcasts.
constexpr uint8_t science_device_id(uint8_t segment, uint8_t function_select, uint8_t channel) {
  return static_cast<uint8_t>(((segment & 0b11) << 3) | ((function_select & 0b1) << 2) | (channel & 0b11));
}

// Temperature broadcast: BrFloat from segment 0, function select 1, channel 0.
constexpr uint8_t TemperatureDeviceId = science_device_id(0, 1, 0);
static_assert(TemperatureDeviceId == 0x4, "segment 0, function select 1, channel 0 is 0b00100");

// How often the temperature is broadcast.
constexpr uint32_t TemperatureBroadcastPeriodMs = 1000;

// OFF until this board can transmit on CAN. If its frames never get onto the
// bus, each failed send raises the CAN controller's error count until it goes
// bus-off and stops receiving too; commands then pile up on the host until the
// board is power-cycled, when they all arrive at once.
constexpr bool TemperatureBroadcastEnabled = true;

// NTC 10k, B = 3950, on ADC7 (analog-only pin: chip pin 22). NTC to 5 V,
// fixed resistor to GND.
constexpr ThermistorConfig Thermistor{
    .adc_pin                 = A7,
    .series_resistor_ohms    = 10000.0f,  // TODO: confirm the fixed resistor on the schematic
    .nominal_resistance_ohms = 10000.0f,
    .nominal_temp_c          = 25.0f,
    .beta                    = 3950.0f,
};

// Microsteps per full revolution.
constexpr uint16_t StepsPerRev = 200 * DrillHeightConfig.micro_mode;

// Safety: give up if no switch is reached within 50 revolutions.
// 32-bit: 50 * 1600 = 80000 doesn't fit in int16_t.
constexpr uint32_t MaxStepsPerRun = 50UL * StepsPerRev;

}  // namespace BoardConfig
