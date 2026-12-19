#include <Arduino.h>
#include <Heater.h>

Heater::Heater(const HeaterPins &pins): pins_(pins) {}

void Heater::begin() {
  pinMode(pins_.a, OUTPUT);
  pinMode(pins_.b, OUTPUT);
}

void Heater::write(bool on, bool heaterSel) {
  // if (on == output_on_) return;
  // output_on_ = on;
   
  if(heaterSel){
	  digitalWrite(pins_.a, on ? HIGH : LOW);  	
  }else{
	  digitalWrite(pins_.b, on ? HIGH : LOW);	
  }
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
  write(false, 0);
  write(false, 1);
}
