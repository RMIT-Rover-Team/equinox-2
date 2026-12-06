#pragma once

#include <Arduino.h>
#include <Heater.h>

Heater::Heater(const HeaterPins &pins): pins_(pins) {}

void Heater::begin() {
  pinMode(pins_.a, OUTPUT);
  pinMode(pins_.b, OUTPUT);
}

void Heater::set_status(bool heater_status) {
  Serial.println("heater status");
  Serial.println(heater_status);

  digitalWrite(pins_.a, heater_status);
  digitalWrite(pins_.b, heater_status);
}

void Heater::stop() {
  digitalWrite(pins_.a, LOW);
  digitalWrite(pins_.b, LOW);
}
