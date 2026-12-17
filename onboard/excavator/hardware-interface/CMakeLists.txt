cmake_minimum_required(VERSION 3.28)

project(ExcavatorHardwareInterface
    VERSION 1.0
    DESCRIPTION "Excavator hardware interface"
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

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
add_library(ExcavatorHardwareInterface STATIC
    src/Excavator.cpp
    src/PaverMagnet.cpp
)

target_compile_features(ExcavatorHardwareInterface PUBLIC cxx_std_23)
target_compile_options(ExcavatorHardwareInterface PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(ExcavatorHardwareInterface PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(ExcavatorHardwareInterface PUBLIC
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
    # TODO: re-enable once test/ is ported to universalcan v3.
    # include(FetchContent)
    # FetchContent_Declare(googletest
    #     GIT_REPOSITORY https://github.com/google/googletest.git
    #     GIT_TAG v1.18.0
    #     EXCLUDE_FROM_ALL
    #     SYSTEM
    # )
    # set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    # FetchContent_MakeAvailable(googletest)
    # include(GoogleTest)
    #
    # add_executable(ExcavatorTests
    #     test/ExcavatorTest.cpp
    #     test/VCanTest.cpp
    # )
    #
    # target_compile_features(ExcavatorTests PRIVATE cxx_std_23)
    # target_link_libraries(ExcavatorTests PRIVATE
    #     ExcavatorHardwareInterface
    #     GTest::gmock
    #     GTest::gtest_main
    # )
    # gtest_discover_tests(ExcavatorTests DISCOVERY_MODE PRE_TEST)
endif()
