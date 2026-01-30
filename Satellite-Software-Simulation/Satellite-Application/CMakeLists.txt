cmake_minimum_required(VERSION 3.28.3)

project(SatelliteApplication)

# use compiler option -g for both c++ and c builds
set(CMAKE_BUILD_TYPE "Debug")

# Add c++ compiler flags.
# All warnings
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall")

add_library(Satellite-Application-Lib
            SatelliteSubsystemController.cpp)

target_include_directories(Satellite-Application-Lib PUBLIC
                          ${SATELLITE_SW_ROOT}/ADCS-Subsystem/inc
                          ${SATELLITE_SW_ROOT}/ADCS-Subsystem/interface/inc
                            ${SATELLITE_SW_ROOT}/Propulsion-Subsystem/inc
                          ${SATELLITE_SW_ROOT}/Propulsion-Subsystem/interface/inc
                          ${SATELLITE_SW_ROOT}/Common/inc)
