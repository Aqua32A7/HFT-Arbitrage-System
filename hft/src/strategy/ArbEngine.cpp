#include "ArbEngine.hpp"

ArbEngine::ArbEngine(SpscRingBuffer<OrderBookUpdate, 1024>& in, SpscRingBuffer<ExecutionSignal, 256>& out)
    : data_buffer_(in), exec_buffer_(out) {}

void ArbEngine::evaluate_cpu_arb(float ask1, float bid2, float bid3) {
    float fee_rate = 0.0005f;
    float rate = (1.0f / ask1) * bid2 * bid3;
    float net_rate = rate * (1.0f - fee_rate) * (1.0f - fee_rate) * (1.0f - fee_rate);
    
    if (net_rate > 1.0001f) {
        ExecutionSignal sig{1, 2, 3, net_rate};
        exec_buffer_.push(sig);
    }
}

void ArbEngine::start() {
    running_ = true;
    OrderBookUpdate update;

    while (running_.load(std::memory_order_acquire)) {
        if (data_buffer_.pop(update)) {
            // CPU fallback: Evaluate a single synthetic triangle
            evaluate_cpu_arb(update.asks[0], 51000.0f, 1.02f); 
        }
    }
}

void ArbEngine::stop() {
    running_.store(false, std::memory_order_release);
}