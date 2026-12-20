#include <Science.h>

#include <ScienceTypes.h>
#include <common/CanAddress.h>
#include <universalcan/CanTypes.h>

namespace {
constexpr CanAddress payload(uint8_t device) {
    return {GroupID::Payload, device};
}
Heater *g_heater = nullptr;
}  // namespace

Science::Science(RoverCanMaster &can_master, const char* drillCanInterface)
    : m_(can_master)
    , drill(payload(DeviceID::DrillHeight), drillCanInterface, can_master)
    , microscope(payload(DeviceID::MicroscopeHeight), payload(DeviceID::MicroscopeLateral), can_master)
    , heater(payload(DeviceID::Heater), can_master) {
    // Every handler must be set before listening starts: unset ones are
    // garbage pointers, and the listen thread calls whichever matches a frame.
    m_.handle_ping     = [](uint8_t, uint8_t) {};
    m_.handle_br_int8  = [](uint8_t, uint8_t, std::span<const int8_t, 8>) {};
    m_.handle_br_int16 = [](uint8_t, uint8_t, std::span<const int16_t, 4>) {};
    m_.handle_br_data  = [](uint8_t, uint8_t, std::span<const uint8_t, 8>) {};
    m_.handle_br_data2 = [](uint8_t, uint8_t, std::span<const uint8_t, 8>) {};

    g_heater = &heater;
    m_.handle_br_float = [](uint8_t group_id, uint8_t device_id, std::span<const float, 2> data) {
      if (group_id == GroupID::Payload && device_id == 0x04 && g_heater) {
        g_heater->on_temperature(data[0]);
      }
    };



    m_.start_heartbeat(GroupID::Payload, DeviceID::DrillHeight);
    m_.start_listen();
}

Science::~Science() {
    m_.stop_listen();
    g_heater = nullptr;
    m_.stop_heartbeat(GroupID::Payload, DeviceID::DrillHeight);
}

void Science::estop() {
    // TODO: send one board-level e-stop once the board address is agreed.
    for (uint8_t device : {DeviceID::DrillHeight, DeviceID::MicroscopeHeight,
                           DeviceID::MicroscopeLateral, DeviceID::DrillMotor,
                           DeviceID::Heater}) {
        m_.estop(GroupID::Payload, device);
    }

}
