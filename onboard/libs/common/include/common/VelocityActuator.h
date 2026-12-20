#pragma once

#include <cstdint>
#include <universalcan/RoverCanMaster.h>

#include <memory>

#include <logger/logger.h>
#include <spdlog/spdlog.h>

#include "CanAddress.h"

class VelocityActuator {
public:
    VelocityActuator(CanAddress addr, RoverCanMaster &m,
                     std::shared_ptr<spdlog::logger> log = null_logger());

    void set_velocity(int16_t velocity);
    int16_t get_velocity() const;
private:
    CanAddress addr;
    RoverCanMaster &m;
    int16_t velocity = 0;
    std::shared_ptr<spdlog::logger> log_;
};
