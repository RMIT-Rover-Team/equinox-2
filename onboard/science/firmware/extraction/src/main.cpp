#include <Arduino.h>
#include <universalcan/EQUCAN.h>
#include <universalcan/RoverCanSlave.h>

#include <BoardConfig.h>
#include <Stepper.h>

namespace {
RoverCanSlave *can_slave = nullptr;
Stepper drill_stepper(BoardConfig::DrillHeightAxis, BoardConfig::DrillHeightConfig);

}  // namespace

void setup() {
  Serial.begin(9600);

  drill_stepper.begin();

  Serial.println(F("Initializing EQUCAN"));
  static EQUCAN equcan;

  Serial.println(F("Initializing CAN slave"));
  static RoverCanSlave rover_can_slave(&equcan);
  can_slave = &rover_can_slave;

  Serial.println(F("Initialized!"));
  can_slave->handle_tx_int16 = [](uint8_t device_id, const int16_t nums[4]) {
    Serial.println(F("Received TX INT 16"));
    switch (device_id) {
      case BoardConfig::DrillHeightDeviceId:
        Serial.println(F("Detection Height"));
        Serial.println(nums[0]);
        drill_stepper.set_steps(nums[0]);
        break;
    }
  };
  can_slave->handle_estop = [] { drill_stepper.stop(); };
}

void loop() {
  can_slave->noBlockListenTick();
  drill_stepper.tick();
}
