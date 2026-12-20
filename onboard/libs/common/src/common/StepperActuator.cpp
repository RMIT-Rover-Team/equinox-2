#include <common/StepperActuator.h>

StepperActuator::StepperActuator(CanAddress addr, RoverCanMaster &m,
                                 std::shared_ptr<spdlog::logger> log)
    : addr(addr)
    , m(m)
    , log_(std::move(log)) {}

void StepperActuator::set_steps(int16_t position) {
    this->position = position;
    const int16_t msg[4] = {position, 0, 0, 0};
    m.tx_int16(addr.group, addr.device, msg);
    log_->info("[{}:{}] steps -> {}", addr.group, addr.device, position);
}
