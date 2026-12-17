cmake_minimum_required(VERSION 3.28)

project(ArmHardwareInterface
    VERSION 1.0
    DESCRIPTION "Arm hardware interface"
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Not yet ported to universalcan v3: off by default in the onboard superbuild.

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
# Library
#
add_library(ArmHardwareInterface STATIC
    src/ArmPayload.cpp
    src/EndEffector.cpp
    src/MyActuatorMotor.cpp
)

target_compile_features(ArmHardwareInterface PUBLIC cxx_std_23)
target_compile_options(ArmHardwareInterface PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(ArmHardwareInterface PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(ArmHardwareInterface PUBLIC
    Hardware::common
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

    add_executable(ArmTests
        test/ArmTests.cpp
        test/VCanTest.cpp
    )

    target_compile_features(ArmTests PRIVATE cxx_std_23)
    target_link_libraries(ArmTests PRIVATE
        ArmHardwareInterface
        GTest::gmock
        GTest::gtest_main
    )
    gtest_discover_tests(ArmTests DISCOVERY_MODE PRE_TEST)
endif()
