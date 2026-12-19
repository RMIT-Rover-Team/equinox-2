// NTC thermistor read through a voltage divider on an analog pin.
//
// Wiring on the extraction board (ADC7):
//
//   5V ── NTC ──┬── fixed resistor ── GND
//               └── ADC pin
//
// so the ADC reading rises as the thermistor heats up (its resistance falls).
#pragma once

#include <stdint.h>

struct ThermistorConfig {
  uint8_t adc_pin;               // analog pin, e.g. A7
  float series_resistor_ohms;    // fixed resistor, ADC pin to GND
  float nominal_resistance_ohms; // thermistor resistance at nominal_temp_c
  float nominal_temp_c;          // usually 25 °C
  float beta;                    // B coefficient from the thermistor datasheet
};

// Averages several ADC samples and converts to °C with the Beta equation.
// Returns NAN if the reading is at either end of the ADC range, which means
// the thermistor is disconnected (reads ~0) or shorted (reads ~1023).
float read_temperature_c(const ThermistorConfig &config);
