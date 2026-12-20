#include <common/VelocityActuator.h>

VelocityActuator::VelocityActuator(CanAddress addr, RoverCanMaster &m,
                                   std::shared_ptr<spdlog::logger> log)
    : addr(addr)
    , m(m)
    , log_(std::move(log)) {}

void VelocityActuator::set_velocity(int16_t velocity) {
    this->velocity = velocity;
    const int16_t msg[4] = {velocity, 0, 0, 0};
    m.tx_int16(addr.group, addr.device, msg);
    log_->info("[{}:{}] velocity -> {}", addr.group, addr.device, velocity);
}

int16_t VelocityActuator::get_velocity() const {
    return velocity;
}
