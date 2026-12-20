cmake_minimum_required(VERSION 3.28)

project(Logger
    VERSION 1.0
    DESCRIPTION "Save logs"
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#
# Dependencies
#
if(NOT TARGET spdlog::spdlog)
    add_subdirectory(
        ${CMAKE_CURRENT_SOURCE_DIR}/../../libs/spdlog
        ${CMAKE_CURRENT_BINARY_DIR}/spdlog
        EXCLUDE_FROM_ALL SYSTEM
    )
endif()

#
# Library
#
add_library(Logger STATIC
    src/logger/logger.cpp
)
add_library(Eq2::logger ALIAS Logger)

target_compile_features(Logger PUBLIC cxx_std_23)
target_compile_options(Logger PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(Logger PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(Logger PUBLIC spdlog::spdlog)
