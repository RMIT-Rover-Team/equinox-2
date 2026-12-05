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

  Serial.println(F("Initializing EQUCAN"));
  static EQUCAN equcan;

  Serial.println(F("Initializing CAN slave"));
  static RoverCanSlave rover_can_slave(&equcan);
  can_slave = &rover_can_slave;

  can_slave->handle_tx_int16 = [](uint8_t device_id, const int16_t nums[4]) {
    switch (device_id) {
      case BoardConfig::DetectionHeightDeviceId:
        stepper_a.set_steps(nums[0]);
        break;
      case BoardConfig::DetectionLateralDeviceId:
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
