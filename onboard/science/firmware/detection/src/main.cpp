#include <Arduino.h>
#include <universalcan/EQUCAN.h>
#include <universalcan/RoverCanSlave.h>

#include <BoardConfig.h>
#include <Stepper.h>

namespace {
RoverCanSlave *can_slave = nullptr;
Stepper stepper_a(BoardConfig::AxisA, BoardConfig::StepperAConfig);
Stepper stepper_b(BoardConfig::AxisB, BoardConfig::StepperBConfig);
}  // namespace

void setup() {
  Serial.begin(9600);

  stepper_a.begin();
  stepper_b.begin();

  Serial.println(F("Initializing EQUCAN"));
  static EQUCAN equcan;

  Serial.println(F("Initializing CAN slave"));
  static RoverCanSlave rover_can_slave(&equcan);
  can_slave = &rover_can_slave;

  Serial.println(F("Initialized!"));
  can_slave->handle_tx_int16 = [](uint8_t device_id, const int16_t nums[4]) {
    Serial.println(F("Received TX INT 16"));
    switch (device_id) {
      case BoardConfig::DetectionHeightDeviceId:
        Serial.println(F("Detection Height"));
        Serial.println(nums[0]);
        stepper_a.set_steps(nums[0]);
        break;
      case BoardConfig::DetectionLateralDeviceId:
        Serial.println(F("Detection Lateral"));
        Serial.println(nums[0]);
        stepper_b.set_steps(nums[0]);
        break;
    }
  };
  can_slave->handle_estop = [] { stepper_a.stop(); stepper_b.stop(); };
}

void loop() {
  can_slave->noBlockListenTick();
  stepper_a.tick();
  stepper_b.tick();
}
