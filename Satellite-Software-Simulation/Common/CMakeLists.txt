cmake_minimum_required(VERSION 3.28.3)

project(SatelliteCommon)

# use compiler option -g for both c++ and c builds
set(CMAKE_BUILD_TYPE "Debug")

# Add c++ compiler flags.
# All warnings
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall")

# Create library Common-Lib
add_library(Common-Lib
            src/SubsystemCommand.cpp)

target_include_directories(Common-Lib PUBLIC
                          ${SATELLITE_SW_ROOT}/Common/inc)
