cmake_minimum_required(VERSION 3.28.3)

project(DrinkingGames)

# use compiler option -g for both c++ and c builds
set(CMAKE_BUILD_TYPE "Debug")

# Add c++ compiler flags.
# All warnings
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall")

set(DRINKING_GAMES_ROOT "${CMAKE_SOURCE_DIR}")
message("DRINKING_GAMES_ROOT is ${DRINKING_GAMES_ROOT}")

add_subdirectory(Liftoff)
add_subdirectory(ThreeSixSlap)
add_subdirectory(OneOne)
add_subdirectory(CommonLib)

include_directories(${DRINKING_GAMES_ROOT}
                    ${DRINKING_GAMES_ROOT}/Liftoff
                    ${DRINKING_GAMES_ROOT}/ThreeSixSlap
                    ${DRINKING_GAMES_ROOT}/OneOne
                    ${DRINKING_GAMES_ROOT}/CommonLib)

add_executable(drinking-games
               main.cpp
               DrinkingGames.cpp
               DrinkingGameFactory.cpp
              )

target_link_libraries(drinking-games
                      Liftoff_lib
                      ThreeSixSlap_lib
                      OneOne_lib
                      Common_lib)