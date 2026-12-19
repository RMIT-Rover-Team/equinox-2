#include <iostream>
#include <thread>
#include <chrono>
#include <tuple>
#include <stdint.h>
#include <mutex>

#include "SocketCanWrapper.h"
#include "RoverCanMaster.h"


//Include your channel type(s)
#include <ChannelLossycast.hpp> 
//#include <ChannelMulticast.hpp>
//#include <ChannelTransactional.hpp>


#define CURRENT_SCALE 0.000305176
#define VOLTAGE_SCALE 0.003125
#define TEMP_SCALE 0.125


enum StreamID {
    CURRENT = 0x00,
    VOLTAGE = 0x01,
    POWER   = 0x02,
    TEMP    = 0x03,
    STATE   = 0x04
};

enum DeviceID {
    MASTER = 0x00,
    BUCK0  = 0x06,
    BUCK1  = 0x07,
    BMS    = 0x08,
    SWITCH = 0x0A
};


struct channelData {
  float current;
  float voltage;
  float power;
  float dieTemp;
  int state;
};

// The CANBUS
WrappedCANBus *canBus = nullptr;

// The Master Controller
RoverCanMaster *master = nullptr;
std::mutex master_mtx;

// Storage for the data
struct channelData switchStats[6];
struct channelData buckStats[4];

// We don't care about the datapoint flags so we can just ignore it completely
float readJustData(uint8_t destID,int stream_id, int channel_id){
    // Lock the mutex
    master_mtx.lock();
    // Get the data
    auto [datapoint, value] = master->RequestDataPoint(destID, stream_id, channel_id);
    // Unlock the mutex
    master_mtx.unlock();
    return value;
}

// The Fetcher Thread
void dataFetcher(){
    while (true){
        // For each Switch Channel
        // Get the data points
        for (int i = 0; i < 6; i++) {
            // Sample each stream
            switchStats[i].current = readJustData(SWITCH, CURRENT, i) * CURRENT_SCALE;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            switchStats[i].voltage = readJustData(SWITCH, VOLTAGE, i) * VOLTAGE_SCALE;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            switchStats[i].power = switchStats[i].current * switchStats[i].voltage;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            switchStats[i].dieTemp = readJustData(SWITCH, TEMP, i) * TEMP_SCALE;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            switchStats[i].state = (int)readJustData(SWITCH, STATE, i);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        // Do the buck channels
        // Buck 0
        for (int i = 0; i < 2; i++){
            buckStats[i].current = readJustData(BUCK0, CURRENT, i) * CURRENT_SCALE;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            buckStats[i].voltage = readJustData(BUCK0, VOLTAGE, i) * VOLTAGE_SCALE;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            buckStats[i].power = readJustData(BUCK0, POWER, i);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            buckStats[i].dieTemp = readJustData(BUCK0, TEMP, i) * TEMP_SCALE;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            buckStats[i].state = (int)readJustData(BUCK0, STATE, i);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        // Buck 1
        for (int i = 0; i < 2; i++){
            buckStats[i+2].current = readJustData(BUCK1, CURRENT, i) * CURRENT_SCALE;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            buckStats[i+2].voltage = readJustData(BUCK1, VOLTAGE, i) * VOLTAGE_SCALE;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            buckStats[i+2].power = readJustData(BUCK1, POWER, i);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            buckStats[i+2].dieTemp = readJustData(BUCK1, TEMP, i) * TEMP_SCALE;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            buckStats[i+2].state = (int)readJustData(BUCK1, STATE, i);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
}

void packetSender(){
    // Establish the Publisher
    LossyCastPublisher telemetry("COMFILES/PDBState.defcom");
    while (true){
        std::this_thread::sleep_for(std::chrono::seconds(2));

        MessageStructure outgoing = telemetry.getNewMessageObject();

        // Switch board
        for (int i = 0; i < 6; i++) {
            outgoing.setFloat("Switch.Current", switchStats[i].current,i);
            outgoing.setFloat("Switch.Voltage", switchStats[i].voltage,i);
            outgoing.setFloat("Switch.Power", switchStats[i].power,i);
            outgoing.setFloat("Switch.Temp", switchStats[i].dieTemp,i);
            outgoing.setChar("Switch.State", switchStats[i].state,i);
        }

        // Bucks
        for (int i = 0; i < 4; i++){
            outgoing.setFloat("Buck.Current", buckStats[i].current,i);
            outgoing.setFloat("Buck.Voltage", buckStats[i].voltage,i);
            outgoing.setFloat("Buck.Power", buckStats[i].power,i);
            outgoing.setFloat("Buck.Temp", buckStats[i].dieTemp,i);
            outgoing.setChar("Buck.State", buckStats[i].state,i);
        }


        telemetry.publish(outgoing);
    }
}


int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " CanBusInterface" << std::endl;
        return 1;
    }

    // Zero the datapoints
    for (int i = 0; i < 6; i++) {
        switchStats[i].current = 0;
        switchStats[i].voltage = 0;
        switchStats[i].power = 0;
        switchStats[i].dieTemp = 0;
        switchStats[i].state = 0;
    }
    for (int i = 0; i < 4; i++) {
        buckStats[i].current = 0;
        buckStats[i].voltage = 0;
        buckStats[i].power = 0;
        buckStats[i].dieTemp = 0;
        buckStats[i].state = 0;
    }

    // Initialise the CAN Bus
    canBus = new WrappedCANBus(argv[1]);
    master = new RoverCanMaster(*canBus,MASTER);

    std::thread t1(dataFetcher);
    std::thread t2(packetSender);


    // Start the Control Socket
    LossyCastSubscriber control("COMFILES/PDBControl.defcom");

    while (true){
        // Await a control packet
        MessageStructure controlPacket = control.subscribe();

        // Get the Target
        char target = controlPacket.getChar("Target");
        uint8_t channel = controlPacket.getChar("Channel");
        uint8_t value = controlPacket.getChar("SetValue");

        if (target == 'S'){
            // Switch Board
            std::cout << "Switch Board Channel " << channel << " Set " << value << std::endl;

            // Lock the mutex
            master_mtx.lock();
            // Set the value
            master->ToggleState(SWITCH, channel, value);
            // Unlock the mutex
            master_mtx.unlock();

        }
        else if (target == 'B'){
            // Buck Board
            // If Channel >= 2, it is Buck 1, else Buck 0
            if (channel >= 2){
                std::cout << "Buck Board1 Channel " << channel-2 << " Set " << value << std::endl;
                master_mtx.lock();
                master->ToggleState(BUCK1, channel-2, value);
                master_mtx.unlock();
            }
            else {
                std::cout << "Buck Board0 Channel " << channel-2 << " Set " << value << std::endl;
                master_mtx.lock();
                master->ToggleState(BUCK0, channel, value);
                master_mtx.unlock();
            }
        }
            
    }


    delete master;
    delete canBus;
    return 0;
}
