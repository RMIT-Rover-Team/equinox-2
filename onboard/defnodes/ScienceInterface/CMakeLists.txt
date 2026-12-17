cmake_minimum_required(VERSION 3.16)
project(MyNode LANGUAGES CXX)

# Add DEFCOM library from local folder
add_subdirectory(external/DEFCOM)

# Add HW Interface
if(NOT TARGET ScienceHardwareInterface)
    add_subdirectory(
        ../../science/hardware-interface
        ${CMAKE_CURRENT_BINARY_DIR}/excavator-hi
    )
endif()

# Your executable
add_executable(ScienceInterface
    src/main.cpp
)

# Link against DEFCOM
target_link_libraries(ScienceInterface
    PRIVATE
        ScienceHardwareInterface
        DEFCOM
)

# Include DEFCOM headers
target_include_directories(ScienceInterface
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        external/DEFCOM/include
)

# C++ standard
target_compile_features(ScienceInterface PUBLIC cxx_std_17)
