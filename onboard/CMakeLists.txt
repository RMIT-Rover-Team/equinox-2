# Equinox 2 onboard superbuild: builds every payload into one build directory
# with one compile_commands.json.
#
#   cmake -S onboard -B onboard/build
#   cmake --build onboard/build
#   ctest --test-dir onboard/build
#
# Each component can still be built on its own, e.g.
#   cmake -S onboard/science/hardware-interface -B build-science

cmake_minimum_required(VERSION 3.28)

project(Equinox2Onboard
    VERSION 1.0
    DESCRIPTION "Equinox 2 onboard hardware interfaces and TUIs"
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
include(CTest)

option(ONBOARD_SCIENCE   "Build the science payload"   ON)
option(ONBOARD_EXCAVATOR "Build the excavator payload" ON)
option(ONBOARD_ARM       "Build the arm payload"       OFF)
option(ONBOARD_GIMBAL    "Build the gimbal payload"    OFF)

# Shared libraries first, so their targets exist for every payload below.
add_subdirectory(libs/common)

foreach(payload IN ITEMS science excavator arm gimbal)
    string(TOUPPER ${payload} PAYLOAD)
    if(ONBOARD_${PAYLOAD})
        add_subdirectory(${payload}/hardware-interface)
        add_subdirectory(${payload}/tui)
    endif()
endforeach()
