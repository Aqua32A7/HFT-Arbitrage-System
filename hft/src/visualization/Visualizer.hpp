#pragma once
#include <atomic>

class Visualizer {
public:
    Visualizer(std::atomic<int>& arb_count, std::atomic<float>& latest_margin);
    void run();
private:
    std::atomic<int>& arb_count_;
    std::atomic<float>& latest_margin_;
};