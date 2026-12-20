#include <common/PositionActuator.h>

PositionActuator::PositionActuator(CanAddress addr, RoverCanMaster &m,
                                   std::shared_ptr<spdlog::logger> log)
    : addr(addr)
    , m(m)
    , log_(std::move(log)) {}

void PositionActuator::set_position(int16_t position) {
    this->position = position;
    const int16_t msg[4] = {position, 0, 0, 0};
    m.tx_int16(addr.group, addr.device, msg);
    log_->info("[{}:{}] position -> {}", addr.group, addr.device, position);
}

int16_t PositionActuator::get_position() const {
    return position;
}
