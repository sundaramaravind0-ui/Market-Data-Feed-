#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include <type_traits>
#include <thread>
#include <vector>
#include <latch>
#include <memory>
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
	REQUIRE_FALSE(rb.push(0)); 
	auto after = rb.size();
	REQUIRE(before == after); 
}

TEST_CASE("list initializer throws early when size > capacity") {
	REQUIRE_THROWS_AS((RingBuffer<int, 4>{1, 2, 3, 4, 5}), std::overflow_error); 
}

TEST_CASE("list initalizer no throw when exactly at capactiy") {
	REQUIRE_NOTHROW(RingBuffer<int, 4> {1, 2, 3, 4}); 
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
	REQUIRE(rb.push(0)); 
	REQUIRE(rb.push(0));
	REQUIRE(rb.push(0));
	REQUIRE(rb.push(0));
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
	STATIC_REQUIRE(std::is_same_v<decltype(rb.size()), std::size_t> == true); 
}

TEST_CASE("Test clear functionality") {
	RingBuffer<int, 4> rb{ 0, 1, 2, 3 }; 
	rb.clear(); 
	REQUIRE(rb.size() == 0); 
	REQUIRE(rb.push(0)); 
}

TEST_CASE("Push, Pop, Front, Back order test") {
	RingBuffer<int, 4> rb; 
	REQUIRE(rb.push(0)); 
	REQUIRE(rb.push(1)); 
	REQUIRE(rb.push(2)); 
	REQUIRE(rb.front() == 0); 
	REQUIRE(rb.back() == 2); 
	REQUIRE(rb.pop() == 0); 
	REQUIRE(rb.pop() == 1); 
	REQUIRE(rb.pop() == 2); 
}

TEST_CASE("Wraparound Test") {
	RingBuffer<int, 4> rb; 
	REQUIRE(rb.push(0)); 
	REQUIRE(rb.push(1));
	REQUIRE(rb.push(2));
	REQUIRE(rb.push(3));
	REQUIRE(rb.pop() == 0); 
	REQUIRE(rb.pop() == 1); 
	REQUIRE(rb.push(10)); 
	REQUIRE(rb.push(11)); 
	REQUIRE(rb.get_by_value(0) == 2); 
	REQUIRE(rb.get_by_value(1) == 3);
	REQUIRE(rb.get_by_value(2) == 10);
	REQUIRE(rb.get_by_value(3) == 11);
	REQUIRE(rb.front() == 2); 
	REQUIRE(rb.back() == 11); 
}

TEST_CASE("Concurrency order test with push and pop") {
	RingBuffer<int, 4> rb; 
	std::vector<std::optional<int>> tst; 

	std::jthread producer([&]() {
		REQUIRE(rb.push(0));
		REQUIRE(rb.push(1));
		REQUIRE(rb.push(2));
		REQUIRE(rb.push(3));
		REQUIRE(rb.push(4));
		REQUIRE(rb.push(5));
		}); 

	std::jthread consumer([&]() {
		tst.push_back(rb.pop());
		tst.push_back(rb.pop());
		tst.push_back(rb.pop());
		tst.push_back(rb.pop());
		tst.push_back(rb.pop());
		tst.push_back(rb.pop());
		}); 

	producer.join(); 
	consumer.join(); 

	REQUIRE(tst[0] == 0); 
	REQUIRE(tst[1] == 1);
	REQUIRE(tst[2] == 2);
	REQUIRE(tst[3] == 3);
	REQUIRE(tst[4] == 4);
	REQUIRE(tst[5] == 5);
	
}

TEST_CASE("Pop behvaiour on stop call with empty buffer") {
	RingBuffer<int, 4> rb; 
	std::optional<int> val; 
	std::latch stop_wait(1); 

	std::jthread consumer([&]() {
		val = rb.pop();
		stop_wait.wait(); 
		});

	rb.stop(); 
	stop_wait.count_down(); 

	consumer.join(); 

	REQUIRE_FALSE(val.has_value()); 
}

TEST_CASE("Push behvaiour on stop call with full buffer") {
	RingBuffer<int, 4> rb{ 0, 1, 2, 3 };
	bool val; 
	std::latch stop_wait(1); 

	std::jthread producer([&]() {
		val = rb.push(0);
		stop_wait.wait(); 
		}); 

	rb.stop(); 
	stop_wait.count_down(); 

	producer.join(); 

	REQUIRE_FALSE(val); 
}

TEST_CASE("Stop semantics when buffer isn't empty") {
	RingBuffer<int, 4> rb{ 0, 1, 2, 3 };
	rb.stop(); 
	REQUIRE(rb.pop().has_value()); 
}

TEST_CASE("Clear after wraparound") {
	RingBuffer<int, 4> rb; 
	REQUIRE(rb.push(0)); 
	REQUIRE(rb.push(1));
	REQUIRE(rb.push(2));
	REQUIRE(rb.push(3));
	REQUIRE(rb.pop() == 0);
	REQUIRE(rb.pop() == 1);
	REQUIRE(rb.push(10));
	REQUIRE(rb.push(11));

	rb.clear(); 

	REQUIRE(rb.push(4));
	REQUIRE(rb.push(5));
	REQUIRE(rb.push(6));
	REQUIRE(rb.push(7));
	REQUIRE(rb.front() == 4); 
	REQUIRE(rb.back() == 7); 
}

TEST_CASE("Works with move only element types") {
	RingBuffer <std::unique_ptr<int>, 4> rb;  
	REQUIRE(rb.push(std::make_unique<int>(4)));
}