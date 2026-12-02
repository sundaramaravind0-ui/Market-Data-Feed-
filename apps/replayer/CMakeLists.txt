add_executable(replayer main.cpp reader.cpp)
target_link_libraries(replayer PRIVATE itch)
target_compile_options(replayer PRIVATE -Wall -Wextra -Wpedantic)