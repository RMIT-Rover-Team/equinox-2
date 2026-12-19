#include <Thermistor.h>

#include <Arduino.h>
#include <math.h>

namespace {

constexpr uint8_t SampleCount = 8;     // averaged to reduce ADC noise
constexpr float AdcSteps = 1024.0f;    // 10-bit ADC: readings 0..1023

// Readings this close to either end of the range can't be a real temperature.
constexpr uint16_t OpenCircuitBelow = 5;     // NTC disconnected: pin pulled to GND
constexpr uint16_t ShortCircuitAbove = 1018; // NTC shorted: pin at 5 V

constexpr float KelvinOffset = 273.15f;

}  // namespace

float read_temperature_c(const ThermistorConfig &config) {
  uint16_t total = 0;  // 8 * 1023 = 8184 fits in 16 bits
  for (uint8_t i = 0; i < SampleCount; i++) {
    total += analogRead(config.adc_pin);
  }
  const float adc = static_cast<float>(total) / SampleCount;

  if (adc < OpenCircuitBelow || adc > ShortCircuitAbove) {
    return NAN;
  }

  // Divider with the NTC on top: V_adc / V_ref = R_fixed / (R_fixed + R_ntc)
  //   =>  R_ntc = R_fixed * (V_ref / V_adc - 1)
  // The +0.5 takes the middle of the ADC step rather than its bottom edge.
  const float ratio = (adc + 0.5f) / AdcSteps;
  const float r_ntc = config.series_resistor_ohms * (1.0f / ratio - 1.0f);

  // Beta equation: 1/T = 1/T0 + ln(R / R0) / B, temperatures in kelvin.
  const float t0_k = config.nominal_temp_c + KelvinOffset;
  const float inv_t = 1.0f / t0_k + logf(r_ntc / config.nominal_resistance_ohms) / config.beta;
  return 1.0f / inv_t - KelvinOffset;
}
