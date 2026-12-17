cmake_minimum_required(VERSION 3.28)

project(GimbalHardwareInterface
    VERSION 1.0
    DESCRIPTION "Gimbal hardware interface"
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Not yet ported to universalcan v3: off by default in the onboard superbuild.
# Public headers still live in src/; move them to include/gimbal/ when porting.

#
# Dependencies
#
# Shared actuator building blocks; also brings in UniversalCAN::linux.
if(NOT TARGET Hardware::common)
    add_subdirectory(
        ../../libs/common
        ${CMAKE_CURRENT_BINARY_DIR}/common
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
# Library
#
add_library(GimbalHardwareInterface STATIC
    src/Gimbal.cpp
)

target_compile_features(GimbalHardwareInterface PUBLIC cxx_std_23)
target_compile_options(GimbalHardwareInterface PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(GimbalHardwareInterface PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(GimbalHardwareInterface PUBLIC
    Hardware::common
    spdlog::spdlog
)

#
# Tests (only when built on its own or from the onboard superbuild)
#
if(PROJECT_IS_TOP_LEVEL)
    include(CTest)
endif()

if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.18.0
        EXCLUDE_FROM_ALL
        SYSTEM
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
    include(GoogleTest)

    add_executable(GimbalTests
        test/GimbalTest.cpp
        test/VCanTest.cpp
    )

    target_compile_features(GimbalTests PRIVATE cxx_std_23)
    target_link_libraries(GimbalTests PRIVATE
        GimbalHardwareInterface
        GTest::gmock
        GTest::gtest_main
    )
    gtest_discover_tests(GimbalTests DISCOVERY_MODE PRE_TEST)
endif()
