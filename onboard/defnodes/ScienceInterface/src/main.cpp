#include <iostream>
#include <thread>
#include <chrono>

//Include your channel type(s)
#include <ChannelLossycast.hpp> 
//#include <ChannelMulticast.hpp>
//#include <ChannelTransactional.hpp>

#include <Science.h>
#include <universalcan/RoverCanMaster.h>
#include <universalcan/SocketCAN.h>

class ScienceNode {
    private:
        SocketCAN can_bus;
        RoverCanMaster can_master;
        Science payload;

        void telemThread(){
            LossyCastPublisher telemetry("COMFILES/ScienceStatus.defcom");
            std::this_thread::sleep_for(std::chrono::seconds(1));
            while (true){

                MessageStructure outgoing = telemetry.getNewMessageObject();
                outgoing.setInt("DrillRPM", payload.drill.drill_motor_.get_rpm());

                telemetry.publish(outgoing);
            }
        }

    public:
        // Constructor - Ayla, some day I am gonna shoot you for this
        ScienceNode(const char* can_interface, const char* drillCanInterface)
            : can_bus(can_interface)
            , can_master(can_bus)
            , payload(can_master, drillCanInterface) {}

        

        void run() {
            // Start a receiver channel for commands
            LossyCastSubscriber control("COMFILES/Science.defcom");

            // Start the telemetry thread
            std::thread telemetry_thread(&ScienceNode::telemThread, this);

            while (true){
                MessageStructure msg = control.subscribe();

                // Handle EStop Condition
                if (msg.getChar("EStop")){
                    std::cout << "EStop!" << std::endl;
                    payload.estop();
                }
                else {
                    // Assert the heater:
                    payload.heater.set_heater_status(msg.getChar("Heater"));

                    // Assert the Drill Speed
                    payload.drill.drill_motor_.set_rpm(msg.getInt("DrillSpeed"));

                    // Assert the drill gantry
                    payload.drill.height_actuator_.set_velocity(msg.getInt("DrillGantryMove"));

                    // Assert the Detection Gantry Stuff
                    payload.microscope.set_height(msg.getInt("DetectionGantryYMove"));
                    payload.microscope.set_lateral(msg.getInt("DetectionGantryXMove"));

                    // Detection Light [TODO]
                }

            }

        }


};



int main(int argc, char *argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <can_interface> <drill_can_interface>" << std::endl;
        return 1;
    }

    // Create a Science node
    ScienceNode node(argv[1], argv[2]);
    node.run();

    return 0;
}