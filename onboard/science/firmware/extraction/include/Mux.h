// 74HC4051 8-channel analog multiplexer.
//
//   S0, S1, S2 (mux pins 11, 10, 9) select which Yn input appears on Z.
//   Z (mux pin 3) is the common pin, wired to an ATmega input.
//   E (mux pin 6) must be LOW for the mux to be enabled.
#pragma once

#include <Arduino.h>
#include <stdint.h>

struct MuxPins {
  uint8_t s0;
  uint8_t s1;
  uint8_t s2;
  uint8_t common_adc;   // analog pin read through the mux, e.g. A6
};

// Call once from setup(), before anything reads the mux.
inline void mux_begin(const MuxPins &mux) {
  pinMode(mux.s0, OUTPUT);
  pinMode(mux.s1, OUTPUT);
  pinMode(mux.s2, OUTPUT);
}

inline void mux_select(const MuxPins &mux, uint8_t channel) {
  digitalWrite(mux.s0, channel & 0b001 ? HIGH : LOW);
  digitalWrite(mux.s1, channel & 0b010 ? HIGH : LOW);
  digitalWrite(mux.s2, channel & 0b100 ? HIGH : LOW);
  delayMicroseconds(5);  // let the switch and the ADC's sample capacitor settle
}

// Raw 0..1023 reading of one channel.
inline int mux_read(const MuxPins &mux, uint8_t channel) {
  mux_select(mux, channel);
  return analogRead(mux.common_adc);
}
