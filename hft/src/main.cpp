#include "core/SpscRingBuffer.hpp"
#include "agents/MarketDataAgent.hpp"
#include "agents/ExecutionAgent.hpp"
#include "strategy/ArbEngine.hpp"
#include "visualization/Visualizer.hpp"
#include <thread>
#include <iostream>
#include <windows.h>
#include <atomic>

void pin_thread_to_core(std::thread& th, int core_id) {
    HANDLE thread_handle = th.native_handle();
    DWORD_PTR mask = (static_cast<DWORD_PTR>(1) << core_id); 
    SetThreadAffinityMask(thread_handle, mask);
}

int main() {
    SpscRingBuffer<OrderBookUpdate, 1024> market_to_arb_queue;
    SpscRingBuffer<ExecutionSignal, 256> arb_to_exec_queue;
    
    // The upgraded memory bridge
    std::atomic<int> total_executions{0};
    std::atomic<float> latest_margin{0.0f};

    MarketDataAgent md_agent(market_to_arb_queue);
    ArbEngine arb_engine(market_to_arb_queue, arb_to_exec_queue);
    ExecutionAgent exec_agent(arb_to_exec_queue, total_executions, latest_margin);
    Visualizer visualizer(total_executions, latest_margin);

    std::thread md_thread(&MarketDataAgent::start, &md_agent);
    std::thread arb_thread(&ArbEngine::start, &arb_engine);
    std::thread exec_thread(&ExecutionAgent::start, &exec_agent);

    pin_thread_to_core(md_thread, 1);
    pin_thread_to_core(arb_thread, 2);
    pin_thread_to_core(exec_thread, 3);

    visualizer.run();

    std::cout << "\nSIGTERM received. Spinning down memory arteries...\n";
    md_agent.stop();
    arb_engine.stop();
    exec_agent.stop();

    md_thread.join();
    arb_thread.join();
    exec_thread.join();
    
    std::cout << "Engine offline. Goodbye.\n";
    return 0;
}