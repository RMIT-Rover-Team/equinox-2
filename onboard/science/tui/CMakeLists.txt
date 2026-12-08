cmake_minimum_required(VERSION 3.28)

project(ScienceTUI
    VERSION 1.0
    DESCRIPTION "Science TUI"
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#
# Dependencies
#
# The payload's hardware interface; brings in common and UniversalCAN::linux.
if(NOT TARGET ScienceHardwareInterface)
    add_subdirectory(
        ../hardware-interface
        ${CMAKE_CURRENT_BINARY_DIR}/hardware-interface
    )
endif()

#
# spdlog
#
include(FetchContent)
FetchContent_Declare(spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.17.0
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(spdlog)

#
# Executable
#
add_executable(ScienceTUI
    src/CommsThread.cpp
    src/ScienceTUI.cpp
)

target_compile_features(ScienceTUI PRIVATE cxx_std_23)
target_compile_options(ScienceTUI PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(ScienceTUI PRIVATE
    ScienceHardwareInterface
    spdlog::spdlog
)
