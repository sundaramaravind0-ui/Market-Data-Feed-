include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.16.1
)
FetchContent_MakeAvailable(Catch2)

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)

include(Catch)

if(TARGET ringbuffer)
    add_executable(ringbuffer_tests ringbuffer_tests.cpp)
    target_link_libraries(ringbuffer_tests PRIVATE ringbuffer Catch2::Catch2WithMain)
    catch_discover_tests(ringbuffer_tests TEST_PREFIX "ringbuffer.")
endif()

if(TARGET itch)
    add_executable(endian_tests endian_tests.cpp) 
    target_link_libraries(endian_tests PRIVATE itch Catch2::Catch2WithMain) 
    catch_discover_tests(endian_tests TEST_PREFIX "endian.")
endif()