#include <mutex>
#include <thread>
#include <condition_variable>
#include <array>
#include <optional>

export module ringBuffer;


export template <typename ValueType, std::size_t Capacity> requires (Capacity > 0)
class RingBuffer {
private: 
	std::array<ValueType, Capacity> m_data; 
	int m_size,
		m_writeIndex,
		m_readIndex; 
	mutable std::mutex mut; 
	mutable std::condition_variable m_not_full; 
	mutable std::condition_variable m_not_empty; 
	mutable std::atomic<bool> m_stopped{ false }; 

public: 

	RingBuffer() : m_size{ 0 }, m_writeIndex{ 0 }, m_readIndex{ 0 }
	{}

	RingBuffer(std::initializer_list<ValueType> list) : RingBuffer{}
	{
		for (const ValueType& val : list)
		{
			push(val); 
		}
	}

	void push(const ValueType& value) 
	{
		std::unique_lock<std::mutex> lck{ mut }; 
		m_not_full.wait(lck, [&]() {return m_size < Capacity || m_stopped; }); 

		if (m_stopped) return; 

		m_data[m_writeIndex] = value; 
		m_writeIndex = (m_writeIndex + 1) % Capacity; // Use % with Capacity so that indexs(pointers) always wrap around to starting 0 value when about to overflow 
		m_size++; 
		 
		m_not_empty.notify_one(); 
	}

	std::optional<ValueType> pop() 
	{
		std::unique_lock<std::mutex> lck{ mut }; 
		m_not_empty.wait(lck, [&]() {return m_size > 0 || m_stopped; }); // Waits until notified, Acquires lock, checks predicate, if false goes back to sleep and releases lock, if true continues function. Checking predicate accounts for spurious wake ups 
		
		if (m_size == 0 && m_stopped) return std::nullopt; 

		const ValueType val{ std::move(m_data[m_readIndex]) }; 
		m_readIndex = (m_readIndex + 1) % Capacity; 
		--m_size; 

		m_not_full.notify_one(); 
		return val; 

	}

	ValueType front() const
	{
		std::unique_lock<std::mutex> lck{ mut }; 
		m_not_empty.wait(lck, [this]() {return m_size > 0; });;

		return m_data[m_readIndex]; 
	}

	ValueType back() const
	{
		std::unique_lock<std::mutex> lck{ mut };
		m_not_empty.wait(lck, [this]() {return m_size > 0; });

		return m_data[(m_readIndex + (m_size - 1)) % Capacity];
	}

	int size() const
	{
		std::lock_guard<std::mutex> lck{ mut }; 
		return m_size; 
	}

	bool empty() const
	{
		std::lock_guard<std::mutex> lck{ mut };
		return m_size == 0; 
	}

	

	ValueType get_by_value(std::size_t index)
	{
		if (index >= m_size)
			throw std::out_of_range("Index out of range");

		std::lock_guard<std::mutex> lck{ mut }; 
		return m_data[index]; 
	}

	void stop() {
		std::lock_guard <std::mutex> lck{ mut }; 
		m_stopped = true; 
		m_not_empty.notify_all(); 
	}

	void clear()
	{
		std::lock_guard<std::mutex> lck{ mut }; 
		m_readIndex = m_writeIndex % Capacity; 
		m_size = 0; 
		return; 
	}

	bool full() 
	{
		std::lock_guard<std::mutex> lck{ mut }; 

		return m_size == Capacity; 
	}

	bool stopped() const
	{
		std::lock_guard<std::mutex> lck{ mut }; 
		return m_stopped; 
	}

	static constexpr std::size_t capacity() {
		return Capacity; 
	}
};