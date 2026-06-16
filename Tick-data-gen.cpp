// Tick-data-gen.cpp : This file contains the 'main' function. Program execution begins and ends there.
//



#include <iostream>
#include <string>
#include <random>
#include <chrono>
#include <thread>
#include <format>

import ringBuffer; 

namespace Settings1
{
    std::string symbol{ "AAPL" }; 
    double price{ 10 }; 
    int count{ 100 }; 
    int size{ 100 }; 
    int interval_ms{ 100 }; 
}

namespace Settings2
{
    std::string symbol{ "TSLA" };
    double price{ 50 };
    int count{ 100 };
    int size{ 100 };
    int interval_ms{ 100 };
}

struct Tick {
    std::string symbol{ "END" };
    double price; 
    int size; 
    std::string timestamp; 

};

void generate_ticks(const std::string& symbol, double base_price, int count, int interval_ms, RingBuffer<Tick, 10>& ringBuffer)
{
    std::random_device rd; 
    std::mt19937 gen(rd()); 
    std::normal_distribution<> price_dist(0.0, 0.5); 
    std::uniform_int_distribution<> size_dist(10, 500); 

    double curr_price = base_price; 

    for (int i{}; i < count; i++)
    {
        double price_change = price_dist(gen); 
        curr_price += price_change; 

        if (curr_price < 0) curr_price = 0.01; 

        auto now = std::chrono::system_clock::now(); 

        Tick tick{
            symbol,
            curr_price,
            size_dist(gen),
            std::format("{:%Y-%m-%d %H:%M:%S}", std::chrono::floor<std::chrono::milliseconds>(now))
        }; 

        ringBuffer.push(tick); 

        std::this_thread::sleep_for(std::chrono::milliseconds(interval_ms)); 
    }
}

int main()
{
    RingBuffer<Tick, 10> rb; 
   
    
    std::thread producer([&]() {
        generate_ticks(Settings1::symbol, Settings1::price, Settings1::count, Settings1::interval_ms, rb); 
        generate_ticks(Settings2::symbol, Settings2::price, Settings2::count, Settings2::interval_ms, rb); 
        rb.stop(); 
        }); 

    std::thread consumer([&]() {
        while (true)
        {
            if (auto val = rb.pop())
            {
                std::cout << val->symbol << ", " << val->price << ", " << val->size << ", " << val->timestamp << "\n";
            }
            else
            {
                std::cout << "End of Data Feed\n"; 
                break; 
            }

            
        }
       }); 

    producer.join(); 
    consumer.join(); 
    return 0; 
}

