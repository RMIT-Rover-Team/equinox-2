#include <Arduino.h>
#include <universalcan/EQUCAN.h>
#include <universalcan/RoverCanSlave.h>

#include <BoardConfig.h>
#include <Stepper.h>
#include <Heater.h>
#include <Thermistor.h>
#include <Laser.h>
#include <universalcan/CanTypes.h>
namespace {
  RoverCanSlave *can_slave = nullptr;
  Stepper drill_stepper(BoardConfig::DrillHeightAxis, BoardConfig::DrillHeightConfig);
  Heater heater(BoardConfig::HeaterPins);
  Laser laser(PIN_PB0);
}  // namespace

void setup() {
  Serial.begin(9600);

  mux_begin(BoardConfig::Mux);   // limit switches are read through the mux
  drill_stepper.begin();
  heater.begin();
  laser.begin();

  laser.set_status(true);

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
        Serial.println(F("Drill Height"));
        Serial.println(nums[0]);
        drill_stepper.move_steps(nums[0]);
        break;
    }
  };
  can_slave->handle_tx_int8 = [](uint8_t device_id, const int8_t nums[8]) {
    Serial.println(F("Received TX INT 8"));
    switch (device_id) {
      case BoardConfig::HeaterOneDeviceId:
        Serial.println(F("HeaterOne"));
        Serial.println(nums[0]);
        heater.write(nums[0], 0);
        break;
  	  case BoardConfig::HeaterTwoDeviceId:
        Serial.println(F("HeaterTwo"));
        Serial.println(nums[0]);
        heater.write(nums[0], 1);
        break;
    }
  };
  can_slave->handle_estop = [] { drill_stepper.stop(); heater.stop(); };
}

// Every TemperatureBroadcastPeriodMs: reads the thermistor and prints it to
// Serial, and, if TemperatureBroadcastEnabled, broadcasts it as BrFloat from
// TemperatureDeviceId per the CAN standard. Slot 0 is this board's
// temperature; slot 1 (Temp 1) has no sensor here, so it's sent as NAN.
float report_temperature() {
  static uint32_t last_report_ms = 0;
  const uint32_t now = millis();
  if (now - last_report_ms < BoardConfig::TemperatureBroadcastPeriodMs) return;
  last_report_ms = now;

  const float values[2] = {read_temperature_c(BoardConfig::Thermistor), NAN};

  Serial.print(F("Temperature: "));
  Serial.println(values[0]);

  if (BoardConfig::TemperatureBroadcastEnabled) {
    can_slave->br_float(GroupID::Payload, BoardConfig::TemperatureDeviceId, values);
  }
  return values[0];
}

void loop() {
  can_slave->noBlockListenTick();
  drill_stepper.tick();
  float temp = report_temperature();
  heater.tick(temp);
}
