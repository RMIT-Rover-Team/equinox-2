cmake_minimum_required(VERSION 3.16)
project(MyNode LANGUAGES CXX)

# Add DEFCOM library from local folder
add_subdirectory(external/DEFCOM)

# Your executable
add_executable(PDB
    src/main.cpp
    src/CommandUtils.cpp
    src/RoverCanMaster.cpp
    src/SocketCanWrapper.cpp
)

# Link against DEFCOM
target_link_libraries(PDB
    PRIVATE
        DEFCOM
)

# Include DEFCOM headers
target_include_directories(PDB
    PRIVATE
        external/DEFCOM/include
        include
)

# C++ standard
target_compile_features(PDB PUBLIC cxx_std_17)
