#include <Excavator.h>

#include <ExcavatorTypes.h>
#include <universalcan/CanTypes.h>
#include <logger/logger.h>
#include <spdlog/spdlog.h>

namespace {
constexpr CanAddress payload(uint8_t device) {
  return {GroupID::Payload, device};
}

}  // namespace

Excavator::Excavator(RoverCanMaster &m)
    : m(m)
    , log_(make_file_logger("excavator"))   // before the actuators and the CAN threads
    , boom_tilt(payload(DeviceID::BoomTilt), m, log_)
    , rock_bucket_tilt(payload(DeviceID::RockBucketTilt), m, log_)
    , sand_bucket_tilt(payload(DeviceID::SandBucketTilt), m, log_)
    , paver_magnet(DeviceID::PaverMagnet, m) {
    instance = this;
    m.handle_br_int16 = &Excavator::handle_position;

    m.start_heartbeat(GroupID::Payload, DeviceID::BoomTilt);
    m.start_listen();
    log_->info("--- Excavator Hardware Interface Started ---");

}

Excavator::~Excavator() {
    m.stop_listen();      // joins the listen thread, so no handler is mid-call
    instance = nullptr;
    m.stop_heartbeat(GroupID::Payload, DeviceID::BoomTilt);
}

void Excavator::estop() {
  m.estop(GroupID::Payload, DeviceID::RockBucketTilt);
  log_->info("estopped");
}

void Excavator::handle_position(uint8_t group_id, uint8_t device_id,
                                std::span<const int16_t, 4> values) {
    Excavator *self = instance;
    if (self == nullptr || group_id != GroupID::Payload || device_id >= self->positions.size()) {
        return;
    }
    self->positions[device_id] = values[0];
    self->log_->trace("position device={} value={}", device_id, values[0]);
}

int16_t Excavator::get_position(uint8_t device_id) const {
  log_->info("get_position called");
  return device_id < positions.size() ? positions[device_id].load() : 0;

}
