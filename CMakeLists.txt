cmake_minimum_required(VERSION 3.26)
project(shortest-path-project)

set(CMAKE_CXX_STANDARD 14)
set( CMAKE_BUILD_TYPE_TMP "${CMAKE_BUILD_TYPE}" )
set( CMAKE_BUILD_TYPE "Release" )
add_subdirectory(lib/googletest)
include_directories(lib/googletest/googletest/include)
include_directories(lib/googletest/googlemock/include)

set( CMAKE_BUILD_TYPE ${CMAKE_BUILD_TYPE_TMP} )

add_executable(shortest-path-project
        data_structures/Graph.h
        data_structures/UFDS.cpp
        data_structures/UFDS.h
        data_structures/MutablePriorityQueue.h
        src/dijkstra.cpp
        src/parse.cpp

)
#add_definitions(-D_ITERATOR_DEBUG_LEVEL=0)
#set(CMAKE_CXX_FLAGS_DEBUG "/MDd")  # Para Debug
#set(CMAKE_CXX_FLAGS_RELEASE "/MD") # Para Release
target_link_libraries(shortest-path-project gtest gtest_main gmock gmock_main)
