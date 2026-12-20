#include <iostream>

//Include your channel type(s)
#include <ChannelLossycast.hpp> 
//#include <ChannelMulticast.hpp>
//#include <ChannelTransactional.hpp>

#include <EndEffector.h>
#include <universalcan/RoverCanMaster.h>
#include <universalcan/SocketCAN.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <canbus_interface>" << std::endl;
        return 1;
    }

    std::cout << "Starting End Effector Node" << std::endl;

    // Establish a CANBus
    SocketCAN can_bus(argv[1]);
    std::cout << "Attached to CAN Bus" << std::endl;

    // Start the Can Master
    RoverCanMaster can_master(can_bus);
    std::cout << "Started CAN Master" << std::endl;

    // The End Effector
    EndEffector end_effector(can_master);

    // Set up the DEFCOM Receiver
    LossyCastSubscriber connection("COMFILES/EndEffector.defcom");

    while (true){
        // Get a message
        MessageStructure newmsg = connection.subscribe();

        // Forward the data
        end_effector.set_grip_velocity(newmsg.getInt("GripVelocity"));
        end_effector.set_poke_velocity(newmsg.getInt("PokePosition"));
    }


    return 0;
}