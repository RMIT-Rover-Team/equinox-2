#include <Led.h>

Led::Led() {

}

void Led::begin() {
  pixels_.begin();
  pixels_.show();

}

void Led::set_color() {
  pixels_.clear();
  for(int i = 0; i < NumPixels; i++) {
    pixels_.SetBrightness(Brightness);
    pixels_.show();
  }

  pixels_.setPixelColor();
}

void Led::set_color_quadrant() {

}
