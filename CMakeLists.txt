cmake_minimum_required(VERSION 3.28)
project(MarketDataFeed LANGUAGES CXX)
option(BUILD_REPLAYER "Build the ITCH replayer (LINUX)" ON)
option(BUILD_CONSUMER "Build the consumer side (host)" ON)
option(BUILD_TESTS "Build the tests" ON)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion)
endif()

add_subdirectory(libs/itch)


if(BUILD_CONSUMER)
    add_subdirectory(libs/ringbuffer)
    add_subdirectory(apps/tick_gen)
endif()

if(BUILD_REPLAYER)
    add_subdirectory(apps/replayer)
endif()

if(BUILD_TESTS)
    enable_testing() 
    add_subdirectory(tests)
endif()