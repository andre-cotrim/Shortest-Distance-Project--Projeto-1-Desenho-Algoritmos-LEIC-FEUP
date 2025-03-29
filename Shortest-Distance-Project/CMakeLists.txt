cmake_minimum_required(VERSION 3.26)
project(Shortest-Distance-Project)

set(CMAKE_CXX_STANDARD 14)
set( CMAKE_BUILD_TYPE_TMP "${CMAKE_BUILD_TYPE}" )
set( CMAKE_BUILD_TYPE "Release" )
add_subdirectory(lib/googletest)
include_directories(lib/googletest/googletest/include)
include_directories(lib/googletest/googlemock/include)
include_directories(src)

set( CMAKE_BUILD_TYPE ${CMAKE_BUILD_TYPE_TMP} )

add_executable(Shortest-Distance-Project
        data_structures/Graph.h
        data_structures/MutablePriorityQueue.h
        src/parse.cpp
        src/dijkstra.cpp
        src/terminal.h
        src/driving.cpp
        src/driving-walking.cpp
        src/global.h
        src/parse.h
        src/driving-walking.h
)
#add_definitions(-D_ITERATOR_DEBUG_LEVEL=0)
#set(CMAKE_CXX_FLAGS_DEBUG "/MDd")  # Para Debug
#set(CMAKE_CXX_FLAGS_RELEASE "/MD") # Para Release
target_link_libraries(Shortest-Distance-Project gtest gtest_main gmock gmock_main)
