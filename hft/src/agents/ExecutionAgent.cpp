#include "ExecutionAgent.hpp"

ExecutionAgent::ExecutionAgent(SpscRingBuffer<ExecutionSignal, 256>& in_buffer, 
                               std::atomic<int>& exec_counter,
                               std::atomic<float>& latest_margin) 
    : signal_buffer_(in_buffer), exec_counter_(exec_counter), latest_margin_(latest_margin) {}

void ExecutionAgent::start() {
    running_ = true;
    ExecutionSignal signal;

    while (running_.load(std::memory_order_acquire)) {
        if (signal_buffer_.pop(signal)) {
            exec_counter_.fetch_add(1, std::memory_order_relaxed);
            // Store the exact margin lock-free
            latest_margin_.store(signal.expected_profit_margin, std::memory_order_relaxed);
        }
    }
}

void ExecutionAgent::stop() {
    running_.store(false, std::memory_order_release);
}