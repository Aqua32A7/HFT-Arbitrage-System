// MarketDataAgent.cpp
#include "MarketDataAgent.hpp"
#include <thread>

MarketDataAgent::MarketDataAgent(SpscRingBuffer<OrderBookUpdate, 1024>& out_buffer) 
    : ring_buffer_(out_buffer) {}

void MarketDataAgent::start() {
    running_ = true;
    OrderBookUpdate update{};
    
    while (running_.load(std::memory_order_acquire)) {
        // [Simulated] Read from UDP multicast / bypass kernel
        update.symbol_id = 1; 
        update.asks[0] = 50000.0f;
        
        // Spin until space is available in the lock-free queue
        while (!ring_buffer_.push(update) && running_.load(std::memory_order_acquire)) {
            std::this_thread::yield(); 
        }
    }
}

void MarketDataAgent::stop() {
    running_.store(false, std::memory_order_release);
}