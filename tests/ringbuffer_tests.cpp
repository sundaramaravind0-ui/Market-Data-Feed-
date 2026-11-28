#include <catch2/catch_test_macros.hpp>
import ringBuffer; 

TEST_CASE("pop returns nullopt after stop on empty buffer") {
	RingBuffer<int, 4> rb; 
	rb.stop(); 
	REQUIRE_FALSE(rb.pop().has_value()); 
}