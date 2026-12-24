#include <stdexcept>

class TimeoutException : public std::runtime_error {
public:
    TimeoutException()
        : std::runtime_error("Incoming Message timeout") {}
};

class PriorityException : public std::runtime_error {
public:
    PriorityException()
        : std::runtime_error("Priority must be between 0 and 7") {}
};