#include <Arduino.h>
#include <universalcan/EQUCAN.h>
#include <universalcan/RoverCanSlave.h>

#include <BoardConfig.h>
#include <Stepper.h>

namespace {
RoverCanSlave *can_slave = nullptr;
Stepper stepper_a(BoardConfig::AxisA, BoardConfig::StepperAConfig);
}  // namespace

void setup() {
  Serial.begin(9600);

  stepper_a.begin();

  Serial.println(F("Initializing EQUCAN"));
  static EQUCAN equcan;

  Serial.println(F("Initializing CAN slave"));
  static RoverCanSlave rover_can_slave(&equcan);
  can_slave = &rover_can_slave;

  // The handlers are plain function pointers: these lambdas capture nothing
  // and reach stepper_a because it's a namespace-scope object.
  can_slave->handle_tx_int16 = [](uint8_t device_id, const int16_t nums[4]) {
    if (device_id == BoardConfig::StepperADeviceId) stepper_a.set_steps(nums[0]);
  };
  can_slave->handle_estop = [] { stepper_a.stop(); };
}

void loop() {
  can_slave->noBlockListenTick();
  stepper_a.tick();
}
