#include <iostream>
#include "ChannelLossycast.hpp"
#include "DefComExceptions.hpp"
#include <map>
#include <iomanip>
#include <thread>
#include <chrono>


using namespace std;

void hexDump(uint8_t* buffer, int size){
    for(int i = 0; i < size; i++){
        cout << std::hex << std::setw(2) << std::setfill('0') << (int)buffer[i] << " ";
        if (i % 16 == 15){
            cout << endl;
        }
    }
    cout << endl;
}

int main(int argc, char** argv) {
    cout << "Testing LossyCast Publisher" << endl;

    LossyCastSubscriber myCast("basicTest.defcom",1000);

    while (true){
        try {
            MessageStructure myMessage = myCast.subscribe();
            std::cout << "Received " << myMessage.getInt("One") << " " << myMessage.getFloat("Two") << std::endl;
        }
        catch (const TimeoutException& e){
            std::cout << "No Message: " << e.what() << "\n";
        }
    }
    return 0;
}