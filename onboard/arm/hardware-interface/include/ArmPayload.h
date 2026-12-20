#pragma once
#include "EndEffector.h"
#include "MyActuatorMotor.h"
#include <universalcan/GenericCan.h>
#include <universalcan/SocketCAN.h>
#include <universalcan/RoverCanMaster.h>
#include <array>

class ArmPayload {
private:
    GenericCan &can_bus;
    RoverCanMaster can_master;
public:
    std::array<MyActuatorMotor, 6> motors;
    EndEffector end_effector;

    ArmPayload(GenericCan &can_bus);
    ~ArmPayload();
    void estop();
};
