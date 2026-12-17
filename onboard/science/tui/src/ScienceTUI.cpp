#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <unistd.h>
#include <termios.h>
#include "CommsThread.h"

constexpr int16_t DRILL_HEIGHT_VELOCITY_STEP = 10;  // per A/D press; tune once units are known

void print_controls();
void print_status(SciencePayloadState &state, int selected_device);
std::string format_number(double number);
char getch();
void move_terminal_cursor_up(int lines);


int main() {
    // what tui library are we using
    // otherwise were using ncurses

    // spdlog::set_level(spdlog::level::off);
    // std::cout << "-----  Controls -----\n  W: Excavator up\n  S: Excavator down\n  A: Bucket up\n  D: Bucket down\n  Space: Stop\n  Esc: Estop\n" << std::endl;

    std::cout << "Enter name of CAN interface: ";
    std::string can_interface;
    std::cin >> can_interface;

    std::cout << "Enter name of drill CAN interface: ";
    std::string drillCanInterface;
    std::cin >> drillCanInterface;

    CommsThread worker(can_interface.c_str(), drillCanInterface.c_str());
    worker.start();
    print_controls();

    int selected_device = 0;

    while (true) {
        // std::cout << "\rExcavator velocity: " << worker.get_excavator_velocity() << " Bucket velocity: " << worker.get_bucket_velocity() << std::flush;
        {
            std::lock_guard<std::mutex> lock(worker.m_target_state);
            print_status(worker.target_state, selected_device);
        }
        // blocks until char
        char c = getch();

        switch (c) {
            // esc key - estop
            case 27:
                worker.estop();
                break;

            case 'w':
                --selected_device;
                if (selected_device < 0) selected_device = 4;
                break;

            case 's':
                ++selected_device;
                if (selected_device > 4) selected_device = 0;
                break;

            case 'a':
            case 'd':
                {
                    std::lock_guard<std::mutex> lock(worker.m_target_state);

                    if (selected_device == 0) worker.target_state.heater_enabled = !worker.target_state.heater_enabled;
                    else if (selected_device == 1) worker.target_state.drill_height_velocity += (c == 'a' ? -DRILL_HEIGHT_VELOCITY_STEP : DRILL_HEIGHT_VELOCITY_STEP);
                    else if (selected_device == 2) worker.target_state.drill_enabled = !worker.target_state.drill_enabled;
                    else if (selected_device == 3) worker.target_state.microscope_height += (c == 'a' ? -0.1 : 0.1);
                    else if (selected_device == 4) worker.target_state.microscope_swivel += (c == 'a' ? -0.1 : 0.1);
                    worker.cv.notify_one();
                }
                break;

            default:
                break;
        }
    }

    return 0;
}


void print_controls() {
    // 5 newlines at the end so there is room for print_status to overwrite
    std::cout << "----- Controls -----\n  W/S: Select device\n A/D: Control device\n  Space: Stop\n  Esc: Estop\n\n\n\n\n" << std::endl;
}

void print_status(SciencePayloadState &state, int selected_device) {
    move_terminal_cursor_up(5);
    std::cout << "Heater             " << (selected_device == 0 ? "<< " : "   ") << std::setw(7) << (state.heater_enabled ? "ON" : "OFF") << (selected_device == 0 ? " >>" : "   ") << std::endl;
    std::cout << "Drill Height Speed " << (selected_device == 1 ? "<< " : "   ") << format_number(state.drill_height_velocity) << (selected_device == 1 ? " >>" : "   ") << std::endl;
    std::cout << "Drill Enabled      " << (selected_device == 2 ? "<< " : "   ") << std::setw(7) << (state.drill_enabled ? "ON" : "OFF") << (selected_device == 2 ? " >>" : "   ") << std::endl;
    std::cout << "Microscope Height  " << (selected_device == 3 ? "<< " : "   ") << format_number(state.microscope_height) << (selected_device == 3 ? " >>" : "   ") << std::endl;
    std::cout << "Microscope Swivel  " << (selected_device == 4 ? "<< " : "   ") << format_number(state.microscope_swivel) << (selected_device == 4 ? " >>" : "   ") << std::endl;
}

std::string format_number(double number) {
    std::ostringstream output;
    output << std::fixed << std::setprecision(1) << std::setw(7) << number;
    return output.str();
}

// https://stackoverflow.com/questions/421860/capture-characters-from-standard-input-without-waiting-for-enter-to-be-pressed
// https://www.man7.org/linux/man-pages/man3/termios.3.html
/// Gets a character in non-canonical mode (blocks until char)
char getch() {
    char buf = 0;
    struct termios old{};

    if (tcgetattr(0, &old) < 0) perror("Error reading termios attributes (tcsetattr())");

    old.c_lflag &= ~ICANON; // disable canonical mode (input avaliable immediately, dont wait for newline)
    old.c_lflag &= ~ECHO;   // stop echo

    old.c_cc[VMIN] = 1;     // block until char to read
    old.c_cc[VTIME] = 0;    // no timeout

    if (tcsetattr(0, TCSANOW, &old) < 0) perror("Error setting terminal to non-canonical mode (tcsetattr !ICANON)");
    if (read(0, &buf, 1) < 0) perror("Error reading char");

    // reset
    old.c_lflag |= ICANON;
    old.c_lflag |= ECHO;

    if (tcsetattr(0, TCSADRAIN, &old) < 0) perror("Error resetting terminal to canonical mode (tcsetattr ICANON)");

    return buf;
}



void move_terminal_cursor_up(int lines) {
    std::cout << "\033[" << lines << "A";
}
