cmake_minimum_required(VERSION 3.28)

project(ArmTUI
    VERSION 1.0
    DESCRIPTION "Arm TUI"
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#
# Dependencies
#
# The payload's hardware interface; brings in common and UniversalCAN::linux.
if(NOT TARGET ArmHardwareInterface)
    add_subdirectory(
        ../hardware-interface
        ${CMAKE_CURRENT_BINARY_DIR}/hardware-interface
    )
endif()

#
# Executable
#
add_executable(ArmTUI
    src/ArmTUI.cpp
    src/CommsThread.cpp
)

target_compile_features(ArmTUI PRIVATE cxx_std_23)
target_compile_options(ArmTUI PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(ArmTUI PRIVATE
    ArmHardwareInterface
)

# Simulated arm board for testing the TUI without hardware.
add_executable(DummyArm
    src/DummyArm.cpp
)

target_compile_features(DummyArm PRIVATE cxx_std_23)
target_compile_options(DummyArm PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(DummyArm PRIVATE
    UniversalCAN::linux
)
