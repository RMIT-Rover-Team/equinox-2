#pragma once
#include <thread>
#include <chrono>
#include <mutex>
#include <atomic>
#include <queue>
#include <condition_variable>
#include <Science.h>
#include <universalcan/RoverCanMaster.h>
#include <universalcan/SocketCAN.h>


enum ThreadCommand {
    STOP
};

typedef struct {
    bool heater_enabled;
    int16_t drill_height_velocity;  // the drill's height actuator is velocity-controlled
    bool drill_enabled;
    double microscope_height;
    double microscope_swivel;
} SciencePayloadState;


class CommsThread {
private:
    std::thread worker;
    // worker thread only

    /// if != target, need to send new packet
    SciencePayloadState last_sent_state = {};

    // both worker and main thread

    std::mutex m_should_stop;
    bool should_stop = false;

    // Declared in this order: the master uses the bus, the payload uses the master.
    std::mutex m_payload;
    SocketCAN can_bus;
    RoverCanMaster can_master;
    Science payload;

    void run();
public:
    explicit CommsThread(const char *can_interface, const char* drillCanInterface);
    ~CommsThread();

    void start();
    void stop();
    void estop();

    std::condition_variable cv;
    std::mutex m_target_state;
    SciencePayloadState target_state = {};
};
