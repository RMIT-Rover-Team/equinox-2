#pragma once

#include <Adafruit_NeoPixel.h>

namespace {
  constexpr uint16_t NumPixels = 12;
  constexpr uint8_t Pin = 0;
  constexpr uint8_t Brightness = 255;

}  // namespace

// groups of 3, 2 seconds.
class Led {
private:
  Adafruit_NeoPixel pixels_(NumPixels, Pin, NEO_GBR + NEO_KHZ800);

public:
  Led();
  void begin();
  void set_color();
  void set_color_quadrant();
};
