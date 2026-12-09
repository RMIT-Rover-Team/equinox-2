#include "CommsThread.h"


CommsThread::CommsThread(const char *can_interface, const char* drillCanInterface)
    : can_bus(can_interface)
    , can_master(can_bus)
    , payload(can_master, drillCanInterface) {}
CommsThread::~CommsThread() {
    stop();
}

void CommsThread::estop() {
    std::lock_guard<std::mutex> lock(m_target_state);
    std::lock_guard<std::mutex> lock2(m_payload);
    payload.estop();

    // Everything is stopped: zero the targets, and record them as already
    // sent so the worker doesn't immediately re-send the old values.
    target_state = {};
    last_sent_state = {};
}

void CommsThread::start() {
    worker = std::thread(&CommsThread::run, this);
}

/// @brief Kills the worker thread. Note that it is blocking until the worker next reads the command queue
void CommsThread::stop() {
    std::lock_guard<std::mutex> lock(m_should_stop);
    should_stop = true;
    if (worker.joinable()) worker.join();
}

/// @brief  Ran on the worker thread
void CommsThread::run() {
    while (true) {
        {
            std::lock_guard<std::mutex> lock(m_should_stop);
            if (should_stop) break;
        }

        {
            std::lock_guard<std::mutex> lock(m_target_state);
            std::lock_guard<std::mutex> lock2(m_payload);

            if (target_state.heater_enabled != last_sent_state.heater_enabled) {
                payload.heater.set_heater_status(target_state.heater_enabled);
                last_sent_state.heater_enabled = target_state.heater_enabled;
            }

            if (target_state.drill_height_velocity != last_sent_state.drill_height_velocity) {
                payload.drill.height_actuator_.set_velocity(target_state.drill_height_velocity);
                last_sent_state.drill_height_velocity = target_state.drill_height_velocity;
            }

            if (target_state.drill_enabled != last_sent_state.drill_enabled) {
                payload.drill.drill_motor_.set_rpm(target_state.drill_enabled ? DRILL_RUNNING_RPM : 0);
                last_sent_state.drill_enabled = target_state.drill_enabled;
            }

            if (target_state.microscope_height != last_sent_state.microscope_height) {
                payload.microscope.set_height(target_state.microscope_height);
                last_sent_state.microscope_height = target_state.microscope_height;
            }

            if (target_state.microscope_swivel != last_sent_state.microscope_swivel) {
                payload.microscope.set_lateral(target_state.microscope_swivel);
                last_sent_state.microscope_swivel = target_state.microscope_swivel;
            }
        }

        std::unique_lock<std::mutex> lock(m_target_state);
        cv.wait_for(lock, std::chrono::milliseconds(100));
    }
}
