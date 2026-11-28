include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.16.1
)
FetchContent_MakeAvailable(Catch2)

add_executable(ringbuffer_tests ringbuffer_tests.cpp)
target_link_libraries(ringbuffer_tests PRIVATE ringbuffer Catch2::Catch2WithMain)

add_test(NAME ringbuffer_tests COMMAND ringbuffer_tests)