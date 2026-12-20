#include "PaverMagnet.h"
#include <universalcan/CanTypes.h>
#include <spdlog/spdlog.h>


PaverMagnet::PaverMagnet(uint8_t device_id, RoverCanMaster &can_master) : device_id(device_id), can_master(can_master), status(false) {}

PaverMagnet::~PaverMagnet() {}

bool PaverMagnet::get_status() {
    return status;
}

void PaverMagnet::set_status(bool status) {
    if (status) spdlog::info("Enabled paver magnet");
    else spdlog::info("Disabled paver magnet");

    this->status = status;

    int8_t msg[8] = { (int8_t)status, 0, 0, 0, 0, 0, 0, 0 };
    can_master.tx_int8(GroupID::Payload, device_id, msg);
}
