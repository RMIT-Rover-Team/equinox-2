cmake_minimum_required(VERSION 3.16)
project(MyNode LANGUAGES CXX)

# Add DEFCOM library from local folder
add_subdirectory(external/DEFCOM)

# Add HW Interface
if(NOT TARGET ArmHardwareInterface)
    add_subdirectory(
        ../../arm/hardware-interface
        ${CMAKE_CURRENT_BINARY_DIR}/excavator-hi
    )
endif()

# Your executable
add_executable(ArmEffector
    src/main.cpp
)

# Link against DEFCOM
target_link_libraries(ArmEffector
    PRIVATE
        ArmHardwareInterface
        DEFCOM
)

# Include DEFCOM headers
target_include_directories(ArmEffector
    PRIVATE
        external/DEFCOM/include
)

# C++ standard
target_compile_features(ArmEffector PUBLIC cxx_std_17)
