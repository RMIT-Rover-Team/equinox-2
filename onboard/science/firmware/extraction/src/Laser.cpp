#pragma once

#include <Arduino.h>
#include <Laser.h>

Laser::Laser(const uint8_t pin): pin_(pin) {}

void Laser::begin() {
  pinMode(pin_, OUTPUT);
}

void Laser::set_status(bool status) {
  Serial.println("Laser status");
  Serial.println(status);

  status_ = status;
  digitalWrite(pin_, status);
}

void Laser::stop() {
  digitalWrite(pin_, LOW);
}
