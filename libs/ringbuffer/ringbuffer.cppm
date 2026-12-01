module; 

#include <mutex>
#include <condition_variable>
#include <array>
#include <optional>
#include <atomic>
#include <stdexcept>
#include <initializer_list>
#include <cstddef>

export module ringBuffer;


export template <typename ValueType, std::size_t Capacity> requires (Capacity > 0)
class RingBuffer {
private: 
	std::array<ValueType, Capacity> m_data; 
	std::size_t m_size,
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

		if (list.size() > Capacity) {
			throw std::overflow_error("List size overflows Capacity"); 
		}

		for (const ValueType& val : list)
		{
			push(val); 
		}
	}

	bool push(const ValueType& value) 
	{
		std::unique_lock<std::mutex> lck{ mut }; 
		m_not_full.wait(lck, [&]() {return m_size < Capacity || m_stopped; }); 

		if (m_stopped) return false; 

		m_data[m_writeIndex] = value; 
		m_writeIndex = (m_writeIndex + 1) % Capacity; 
		m_size++; 
		 
		m_not_empty.notify_one(); 
		return true; 
	}

	bool push(ValueType&& value) {
		std::unique_lock<std::mutex> lck{ mut };
		m_not_full.wait(lck, [&]() {return m_size < Capacity || m_stopped; });

		if (m_stopped) return false;

		m_data[m_writeIndex] = std::move(value); 
		m_writeIndex = (m_writeIndex + 1) % Capacity;
		m_size++;

		m_not_empty.notify_one();
		return true;
	}

	std::optional<ValueType> pop() 
	{
		std::unique_lock<std::mutex> lck{ mut }; 
		m_not_empty.wait(lck, [&]() {return m_size > 0 || m_stopped; });  
		
		if (m_size == 0 && m_stopped) return std::nullopt; 

		ValueType val{ std::move(m_data[m_readIndex]) }; 
		m_readIndex = (m_readIndex + 1) % Capacity; 
		--m_size; 

		m_not_full.notify_one(); 
		return val; 

	}

	std::optional<ValueType> front() const
	{
		std::unique_lock<std::mutex> lck{ mut }; 
		m_not_empty.wait(lck, [this]() {return m_size > 0 || m_stopped;});

		if (m_stopped && m_size == 0) return std::nullopt; 

		return m_data[m_readIndex]; 
	}

	std::optional<ValueType> back() const
	{
		std::unique_lock<std::mutex> lck{ mut };
		m_not_empty.wait(lck, [this]() {return m_size > 0 || m_stopped; });

		if (m_stopped && m_size == 0) return std::nullopt; 

		return m_data[(m_readIndex + (m_size - 1)) % Capacity];
	}

	std::size_t size() const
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
		std::unique_lock<std::mutex> lck{ mut }; 

		if (index >= m_size)
			throw std::out_of_range("Index out of range");
 
		return m_data[(m_readIndex + index) % Capacity]; 
	}

	void stop() {
		std::lock_guard <std::mutex> lck{ mut }; 
		m_stopped = true; 
		m_not_empty.notify_all(); 
		m_not_full.notify_all();  
	}

	void clear()
	{
		std::lock_guard<std::mutex> lck{ mut }; 
		m_readIndex = m_writeIndex % Capacity; 
		m_size = 0; 
		m_not_full.notify_all(); 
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