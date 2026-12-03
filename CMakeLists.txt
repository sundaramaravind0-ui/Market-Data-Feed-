cmake_minimum_required(VERSION 3.28)
project(MarketDataFeed LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(libs/ringbuffer)
add_subdirectory(libs/itch)
add_subdirectory(apps/tick_gen)
add_subdirectory(apps/replayer)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion)
endif()

enable_testing() 
add_subdirectory(tests)