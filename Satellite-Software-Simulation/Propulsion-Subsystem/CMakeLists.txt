cmake_minimum_required(VERSION 3.28.3)

project(PropulsionSubsystem)

# use compiler option -g for both c++ and c builds
set(CMAKE_BUILD_TYPE "Debug")

# Add c++ compiler flags.
# All warnings
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall")

# Create library Propulsion-Subsystem-Lib
add_library(Propulsion-Subsystem-Lib
            src/Propulsion_Subsystem.cpp
            src/Thruster.cpp
            interface/src/Propulsion_SubsystemCommand.cpp
            interface/src/Propulsion_Command_StartThrust.cpp
            interface/src/Propulsion_Command_GetThrustExecutionState.cpp
            interface/src/Propulsion_Command_CancelThrust.cpp)

target_include_directories(Propulsion-Subsystem-Lib PUBLIC
                          ${SATELLITE_SW_ROOT}/Propulsion-Subsystem/inc
                          ${SATELLITE_SW_ROOT}/Propulsion-Subsystem/interface/inc
                          ${SATELLITE_SW_ROOT}/Common/inc)

target_link_libraries(Propulsion-Subsystem-Lib
                      Common-Lib)

