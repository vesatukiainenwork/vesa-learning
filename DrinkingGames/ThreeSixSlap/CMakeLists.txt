cmake_minimum_required(VERSION 3.28.3)

project(ThreeSixSlap_lib)

# use compiler option -g for both c++ and c builds
set(CMAKE_BUILD_TYPE "Debug")

# Add c++ compiler flags.
# All warnings
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall")

add_library(ThreeSixSlap_lib
            ThreeSixSlapDrinkingGame.cpp)

target_include_directories(ThreeSixSlap_lib PUBLIC
                          ${DRINKING_GAMES_ROOT}/CommonLib)


