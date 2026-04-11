#include "Visualizer.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <windows.h>
#include <iomanip> // For formatting currency

Visualizer::Visualizer(std::atomic<int>& arb_count, std::atomic<float>& latest_margin) 
    : arb_count_(arb_count), latest_margin_(latest_margin) {}

void clear_screen() {
    std::cout << "\033[2J\033[1;1H";
}

void Visualizer::run() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);

    float base_capital = 10000.0f; // $10k standard trade block

    while (!(GetAsyncKeyState(VK_ESCAPE) & 0x8000)) {
        clear_screen();
        
        int current_arbs = arb_count_.load(std::memory_order_relaxed);
        float current_margin = latest_margin_.load(std::memory_order_relaxed);
        
        // Calculate raw profit: ($10k * 1.0001) - $10k
        float raw_profit = (base_capital * current_margin) - base_capital;
        if (current_arbs == 0) raw_profit = 0.0f; // Prevent weird displays before first trade

        std::cout << "=================================================\n";
        std::cout << " // SKYWALKER MULTI-AGENT ARBITRAGE ENGINE // \n";
        std::cout << "=================================================\n";
        std::cout << " [OS: NATIVE WINDOWS]     [THREADS: PINNED]      \n";
        std::cout << "-------------------------------------------------\n\n";
        
        std::cout << "                 [ BTC ]                         \n";
        std::cout << "                 /     \\                        \n";
        std::cout << "        [LEG 1] /       \\ [LEG 2]              \n";
        std::cout << "               /         \\                     \n";
        std::cout << "            [ USD ]-------[ ETH ]                \n";
        std::cout << "                   [LEG 3]                       \n\n";
        
        std::cout << "-------------------------------------------------\n";
        std::cout << " > EXECUTIONS FIRED: " << current_arbs << " \n";
        
        // Format the floats for readability
        std::cout << std::fixed << std::setprecision(5);
        std::cout << " > LAST ARB MARGIN:  " << current_margin << " \n";
        
        std::cout << std::fixed << std::setprecision(2);
        std::cout << " > EST. PROFIT/TRADE: $" << raw_profit << " (10k Base)\n";
        std::cout << "-------------------------------------------------\n\n";
        
        std::cout << " [Press ESC to initiate clean shutdown...] \n";

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}