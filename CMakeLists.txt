cmake_minimum_required(VERSION 3.31)
project(Assignment_1 C)

set(CMAKE_C_STANDARD 99)

add_library(flightsim_flight flight.c)
add_library(list list.c)
add_library(queue queue.c)

add_executable(scheduling flightScheduling.c)
target_link_libraries(scheduling PRIVATE list)
target_link_libraries(scheduling PRIVATE queue)
target_link_libraries(scheduling PRIVATE flightsim_flight)