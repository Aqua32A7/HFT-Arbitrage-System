#pragma once
#include "../core/SpscRingBuffer.hpp"
#include "../core/Types.hpp"
#include <atomic>
#include <vector>

class ArbEngine {
public:
    ArbEngine(SpscRingBuffer<OrderBookUpdate, 1024>& in_buffer, 
              SpscRingBuffer<ExecutionSignal, 256>& out_buffer);
    void start();
    void stop();

private:
    SpscRingBuffer<OrderBookUpdate, 1024>& data_buffer_;
    SpscRingBuffer<ExecutionSignal, 256>& exec_buffer_;
    std::atomic<bool> running_{false};
    
    // CPU fallback simulation logic
    void evaluate_cpu_arb(float ask1, float bid2, float bid3);
};