#include <Arduino.h>
#include <Heater.h>

Heater::Heater(const HeaterPins &pins): pins_(pins) {}

void Heater::begin() {
  pinMode(pins_.a, OUTPUT);
  pinMode(pins_.b, OUTPUT);
}

void Heater::write(bool on) {
  if (on == output_on_) return;
  output_on_ = on;
  digitalWrite(pins_.a, on ? HIGH : LOW);
  digitalWrite(pins_.b, on ? HIGH : LOW);
}

void Heater::set_enabled(bool on) {
  // if (on && !enabled_) {
  //   pid_.set(0);
  //   last_pid_ms_ = millis();
  // }
  // enabled_ = on;
  // if (!on) write(false);
}

void Heater::tick(float temp_c) {
  const uint32_t now = millis();
}

void Heater::stop() {
  enabled_ = false;
  duty_ = 0;
  write(false);
}
