#pragma once
#include "../core/SpscRingBuffer.hpp"
#include "../core/Types.hpp"
#include <atomic>

class ExecutionAgent {
public:
    ExecutionAgent(SpscRingBuffer<ExecutionSignal, 256>& in_buffer, 
                   std::atomic<int>& exec_counter,
                   std::atomic<float>& latest_margin);
    void start();
    void stop();

private:
    SpscRingBuffer<ExecutionSignal, 256>& signal_buffer_;
    std::atomic<int>& exec_counter_;
    std::atomic<float>& latest_margin_; 
    std::atomic<bool> running_{false};
};