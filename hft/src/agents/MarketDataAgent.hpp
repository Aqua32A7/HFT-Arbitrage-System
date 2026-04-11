// MarketDataAgent.hpp
#pragma once
#include "../core/SpscRingBuffer.hpp"
#include "../core/Types.hpp"
#include <atomic>

class MarketDataAgent {
public:
    MarketDataAgent(SpscRingBuffer<OrderBookUpdate, 1024>& out_buffer);
    void start();
    void stop();

private:
    SpscRingBuffer<OrderBookUpdate, 1024>& ring_buffer_;
    std::atomic<bool> running_{false};
};