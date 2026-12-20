cmake_minimum_required(VERSION 3.28)

project(CommonHardwareInterfaces
    VERSION 1.0
    DESCRIPTION "Building blocks shared by the hardware interfaces"
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#
# Dependencies
#
if(NOT TARGET UniversalCAN::linux)
    # The CAN library's own tests and tools aren't part of the onboard build.
    set(BUILD_TESTING OFF)
    set(UNIVERSALCAN_BUILD_UNICANMON OFF CACHE BOOL "" FORCE)
    add_subdirectory(
        ../lib-universal-canbus
        ${CMAKE_CURRENT_BINARY_DIR}/universalcan
    )
endif()

if(NOT TARGET Eq2::logger)
    add_subdirectory(
        ../../libs/logger
        ${CMAKE_CURRENT_BINARY_DIR}/logger
    )
endif()

#
# Library
#
add_library(HardwareCommon STATIC
    src/common/DualModeActuator.cpp
    src/common/PositionActuator.cpp
    src/common/StepperActuator.cpp
    src/common/VelocityActuator.cpp
)
add_library(Hardware::common ALIAS HardwareCommon)

target_compile_features(HardwareCommon PUBLIC cxx_std_23)
target_compile_options(HardwareCommon PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(HardwareCommon PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(HardwareCommon PUBLIC
  UniversalCAN::linux
  Eq2::logger
)
