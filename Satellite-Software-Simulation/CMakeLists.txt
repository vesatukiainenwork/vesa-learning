cmake_minimum_required(VERSION 3.28.3)

project(SatelliteSWSimulation)

# use compiler option -g for both c++ and c builds
set(CMAKE_BUILD_TYPE "Debug")

# Add c++ compiler flags.
# All warnings
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall")

set(SATELLITE_SW_ROOT "${CMAKE_SOURCE_DIR}")
message("SATELLITE_SW_ROOT is ${SATELLITE_SW_ROOT}")

add_subdirectory(Satellite-Application)
add_subdirectory(ADCS-Subsystem)
add_subdirectory(Propulsion-Subsystem)
add_subdirectory(Common)

include_directories(${SATELLITE_SW_ROOT}
                    ${SATELLITE_SW_ROOT}/Satellite-Application
                    ${SATELLITE_SW_ROOT}/ADCS-Subsystem/inc
                    ${SATELLITE_SW_ROOT}/Propulsion-Subsystem/inc
                    ${SATELLITE_SW_ROOT}/Common/inc)

add_executable(satellite-sw-simulation
               main.cpp
              )

target_link_libraries(satellite-sw-simulation
                      Satellite-Application-Lib
                      ADCS-Subsystem-Lib
                      Propulsion-Subsystem-Lib
                      Common-Lib)