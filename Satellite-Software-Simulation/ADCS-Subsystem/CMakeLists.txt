cmake_minimum_required(VERSION 3.28.3)

project(ADCSSubsystem)

# use compiler option -g for both c++ and c builds
set(CMAKE_BUILD_TYPE "Debug")

# Add c++ compiler flags.
# All warnings
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall")

# Create library ADCS-Subsystem-Lib
add_library(ADCS-Subsystem-Lib
            src/ADCS_Subsystem.cpp
            src/ADCS_AttitudeHandler.cpp
            interface/src/ADCS_SubsystemCommand.cpp
            interface/src/ADCS_Command_ChangeAttitude.cpp
            interface/src/ADCS_Command_GetChangeAttitudeExecutionState.cpp
            interface/src/ADCS_Command_CancelChangeAttitude.cpp)

target_include_directories(ADCS-Subsystem-Lib PUBLIC
                          ${SATELLITE_SW_ROOT}/ADCS-Subsystem/inc
                          ${SATELLITE_SW_ROOT}/ADCS-Subsystem/interface/inc
                          ${SATELLITE_SW_ROOT}/Common/inc)

target_link_libraries(ADCS-Subsystem-Lib
                      Common-Lib)

