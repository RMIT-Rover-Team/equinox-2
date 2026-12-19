// VL53L1X TOF Sensor requires implementation
// using side connectors (jst connectors.)
// ignore vcc and dcc, sending information through sda and sdl

`// ADAPTED
// Adapted from the Adafruit VL53L1X example for the detection board
// (ATmega328P, MiniCore, 8 MHz internal).
//
// Sensor connection (J8, STEMMA QT / JST SH):
//   J8 pin 1 = GND, pin 2 = 5V, pin 3 = SDA -> PC4 (ATmega pin 27), pin 4 = SCL -> PC5 (pin 28)
// XSHUT and IRQ (GPIO1) are NOT wired on this board, so no pins are passed to the library.
// (The original example used pins 2 and 3 for those - on this board those are DIR 1 and STEP 1.)
// The sensor breakout has its own I2C pull-ups, so none are needed on the board.

#include "Adafruit_VL53L1X.h"

// -1 = pin not used. The library then polls over I2C instead of using the IRQ line.
Adafruit_VL53L1X vl53 = Adafruit_VL53L1X(-1, -1);

void setup() {
  Serial.begin(9600);   // 9600 is safest on the internal 8 MHz oscillator
  while (!Serial) delay(10);

  Serial.println(F("Adafruit VL53L1X sensor demo"));

  Wire.begin();         // hardware TWI: SDA = PC4, SCL = PC5
  if (! vl53.begin(0x29, &Wire)) {
    Serial.print(F("Error on init of VL sensor: "));
    Serial.println(vl53.vl_status);
    while (1)       delay(10);
  }
  Serial.println(F("VL53L1X sensor OK!"));

  Serial.print(F("Sensor ID: 0x"));
  Serial.println(vl53.sensorID(), HEX);

  if (! vl53.startRanging()) {
    Serial.print(F("Couldn't start ranging: "));
    Serial.println(vl53.vl_status);
    while (1)       delay(10);
  }
  Serial.println(F("Ranging started"));

  // Valid timing budgets: 15, 20, 33, 50, 100, 200 and 500ms!
  vl53.setTimingBudget(50);
  Serial.print(F("Timing budget (ms): "));
  Serial.println(vl53.getTimingBudget());
}

void loop() {
  int16_t distance;

  if (vl53.dataReady()) {
    // new measurement for the taking!
    distance = vl53.distance();
    if (distance == -1) {
      // something went wrong!
      Serial.print(F("Couldn't get distance: "));
      Serial.println(vl53.vl_status);
      return;
    }
    Serial.print(F("Distance: "));
    Serial.print(distance);
    Serial.println(" mm");

    // data is read out, time for another reading!
    vl53.clearInterrupt();
  }
}
