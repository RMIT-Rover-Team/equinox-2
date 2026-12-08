#pragma once

#include <cstdint>

// Device IDs on the excavator board (group Payload). A namespace of constants
// rather than an unscoped enum, so names like `PaverMagnet` don't hide the
// classes of the same name.
namespace DeviceID {
inline constexpr uint8_t BoomTilt       = 0x0;
inline constexpr uint8_t RockBucketTilt = 0x1;
inline constexpr uint8_t SandBucketTilt = 0x2;
inline constexpr uint8_t PaverMagnet    = 0x3;
}  // namespace DeviceID
