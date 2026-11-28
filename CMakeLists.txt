cmake_minimum_required(VERSION 3.28)
project(MarketDataFeed LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(libs/ringbuffer)
add_subdirectory(apps/tick_gen)