#pragma once

#include <cstdint>

// Device IDs on the science board (group Payload). A namespace of constants
// rather than an unscoped enum, so names like `Heater` and `DrillMotor` don't
// hide the classes of the same name.
namespace DeviceID {
inline constexpr uint8_t DrillHeight       = 0x0;
inline constexpr uint8_t MicroscopeHeight  = 0x1;
inline constexpr uint8_t MicroscopeLateral = 0x2;
inline constexpr uint8_t DrillMotor        = 0x3;
inline constexpr uint8_t Heater            = 0x4;
}  // namespace DeviceID
