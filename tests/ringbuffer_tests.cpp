#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include <type_traits>
import ringBuffer; 

TEST_CASE("pop returns nullopt after stop on empty buffer") {
	RingBuffer<int, 4> rb; 
	rb.stop(); 
	REQUIRE_FALSE(rb.pop().has_value()); 
}

TEST_CASE("push returns false after stop on buffer with space and size doesn't change") {
	RingBuffer<int, 4> rb; 
	auto before = rb.size(); 
	rb.stop(); 
	auto after = rb.size(); 
	REQUIRE_FALSE(rb.push(0)); 
	REQUIRE(before == after); 
}

TEST_CASE("list initializer throws early when size > capacity") {
	REQUIRE_THROWS_AS((RingBuffer<int, 4>{1, 2, 3, 4, 5}), std::overflow_error); 
}

TEST_CASE("Front return nullopt on stop and size = 0") {
	RingBuffer<int, 4> rb; 
	rb.stop(); 
	REQUIRE_FALSE(rb.front().has_value()); 
}

TEST_CASE("back return nullopt on stop and size = 0") {
	RingBuffer<int, 4> rb;
	rb.stop();
	REQUIRE_FALSE(rb.back().has_value());
}

TEST_CASE("stopped shows correct status") {
	RingBuffer<int, 4> rb; 
	REQUIRE_FALSE(rb.stopped()); 
	rb.stop(); 
	REQUIRE(rb.stopped()); 
}

TEST_CASE("Full shows correct status") {
	RingBuffer<int, 4> rb; 
	REQUIRE_FALSE(rb.full()); 
	rb.push(0); 
	rb.push(1); 
	rb.push(2); 
	rb.push(3); 
	REQUIRE(rb.full()); 
}

TEST_CASE("Empty shows correct status") {
	RingBuffer<int, 4> rb; 
	REQUIRE(rb.empty()); 
	rb.push(1); 
	REQUIRE_FALSE(rb.empty()); 
}

TEST_CASE("Size returns correct value and type") {
	RingBuffer<int, 4> rb{ 1, 2, 3 }; 
	REQUIRE(rb.size() == 3); 
}

TEST_CASE("Test clear functionality") {
	RingBuffer<int, 4> rb{ 0, 1, 2, 3 }; 
	rb.clear(); 
	REQUIRE(rb.size() == 0); 
	REQUIRE(rb.push(0)); 
}
