#pragma once

#include <cstdint>
#include <memory>
#include <universalcan/RoverCanMaster.h>

#include <logger/logger.h>
#include <spdlog/spdlog.h>

#include "CanAddress.h"

class PositionActuator {
public:
    PositionActuator(CanAddress addr, RoverCanMaster &m,
                     std::shared_ptr<spdlog::logger> log = null_logger());

    void set_position(int16_t position);
    int16_t get_position() const;
private:
    CanAddress addr;
    RoverCanMaster &m;
    int16_t position = 0;
    std::shared_ptr<spdlog::logger> log_;
};
