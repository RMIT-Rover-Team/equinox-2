#include <Led.h>

Led::Led() {

}

void Led::begin() {
  pixels_.begin();
  pixels_.setBrightness(Brightness);  // once; it scales every colour
  pixels_.clear();
  pixels_.show();

}

void Led::set_light() {
  pixels_.fill(pixels_.Color(255, 255, 255));
  pixels_.show();
}

/**
 * @brief sets color
 */
void Led::set_light_quadrant(uint8_t quadrant) {
  pixels_.clear();
   pixels_.fill(pixels_.Color(255, 255, 255), quadrant * 3, 3);  // 3 LEDs from quadrant*3
   pixels_.show();
}
