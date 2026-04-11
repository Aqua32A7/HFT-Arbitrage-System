# ⚡ Skywalker Multi-Agent HFT Arbitrage Engine

> A microsecond-latency, zero-allocation C++ trading daemon engineered natively for Windows.

![C++](https://img.shields.io/badge/C++-20-blue.svg)
![Build](https://img.shields.io/badge/build-CMake-green.svg)
![Platform](https://img.shields.io/badge/platform-Windows-lightgrey.svg)
![Architecture](https://img.shields.io/badge/architecture-Lock--Free-red.svg)

=================================================
 // VELTRICS MULTI-AGENT ARBITRAGE ENGINE // 
=================================================
 [OS: NATIVE WINDOWS]     [THREADS: PINNED]      
-------------------------------------------------

                 [ BTC ]                         
                 /     \                        
        [LEG 1] /       \ [LEG 2]              
               /         \                     
            [ USD ]-------[ ETH ]                
                   [LEG 3]                       

=================================================

## Overview

Standard algorithmic trading bots suffer from latency bloat. They ingest data, acquire mutex locks, query databases, and consult standard schedulers before executing a trade. In High-Frequency Trading (HFT), microseconds of latency result in collapsed spreads and missed opportunities.

The **Veltrics HFT Engine** is a dedicated Triangular Arbitrage daemon built to bypass standard computational bottlenecks. Engineered natively for Windows, this system evaluates cross-asset market inefficiencies and triggers execution signals before the wider market can correct.

## Architectural Flexes

To achieve sub-microsecond latencies on a preemptively scheduled operating system like Windows, this engine enforces strict, systems-level paradigms:

1. **Zero-Allocation Pipeline:** Memory allocation (`new`/`malloc`) requires locking the heap, causing unpredictable latency spikes. This engine pre-allocates 100% of its required memory at startup. Once the execution loop ignites, it operates entirely free of heap allocations and garbage collection.
2. **Lock-Free Concurrency:** Standard multi-threading uses `std::mutex` to prevent thread collisions, forcing threads to wait at OS-level "red lights." This engine implements custom **Single-Producer Single-Consumer (SPSC) Ring Buffers** using C++20 `std::atomic` operations with strict memory ordering (`acquire`/`release`). Threads share memory by passing data down lock-free pipelines at the speed of the CPU L1 cache.
3. **Core Affinity (Thread Pinning):** The Windows OS scheduler constantly pauses programs to share CPU time via context switching. This engine utilizes the native Windows API (`SetThreadAffinityMask`) to physically pin specialized agents to specific hardware cores. The OS is blocked from interrupting our critical path, keeping the CPU cache permanently warm.

## Agent Ecosystem & Pipeline

The system is decoupled into highly specialized, asynchronous agents:

* `MarketDataAgent` **(The Eyes):** Ingests Level 2 order book updates and normalizes them into strict 64-byte aligned structs to fit perfectly within standard CPU cache lines, eliminating false sharing across cores.
* `ArbEngine` **(The Brain):** Constantly polls the memory arteries, running synthetic triangular math: `Net Rate = (1.0 / Leg_1_Ask) * Leg_2_Bid * Leg_3_Bid * (1.0 - Fee_Rate)^3`.
* `ExecutionAgent` **(The Trigger):** Listens for positive net-rate signals and instantly formats the execution block. Features a lock-free atomic bridge to push state data out of the critical path.
* `Visualizer` **(The Telemetry):** A headless, lightweight ANSI terminal dashboard providing real-time execution tracking and margin estimation without stealing CPU cycles from the trading logic.

## Project Structure

```text
hft_arb_engine/
├── CMakeLists.txt
├── README.md
└── src/
    ├── core/
    │   ├── SpscRingBuffer.hpp      # Lock-free atomic queue
    │   └── Types.hpp               # Cache-aligned data structs
    ├── agents/
    │   ├── MarketDataAgent.hpp
    │   ├── MarketDataAgent.cpp     # Ingestion & normalization
    │   ├── ExecutionAgent.hpp
    │   └── ExecutionAgent.cpp      # Order triggering & atomic bridging
    ├── strategy/
    │   ├── ArbEngine.hpp
    │   └── ArbEngine.cpp           # CPU-bound triangular math
    ├── visualization/
    │   ├── Visualizer.hpp
    │   └── Visualizer.cpp          # ANSI terminal dashboard
    └── main.cpp                    # Thread spawning & OS pinning

Prerequisites & Build Instructions
This project requires a Windows environment equipped for native C++ compilation.

CMake (Version 3.18 or higher)

MSVC Compiler (Available via Visual Studio with the "Desktop development with C++" workload installed)

Compilation
Open your PowerShell terminal and execute the following:

# 1. Clone the repository
git clone [https://github.com/yourusername/hft_arb_engine.git](https://github.com/yourusername/hft_arb_engine.git)
cd hft_arb_engine

# 2. Create the build directory
mkdir build
cd build

# 3. Configure the native Windows compiler
cmake ..

# 4. Compile the highly optimized Release build
cmake --build . --config Release

Execution
To run the engine and launch the telemetry dashboard:

.\Release\hft_engine.exe

Note: Because this is a high-performance daemon with unthrottled thread pinning, expect CPU utilization on the pinned cores to reach 100%. Press ESC to initiate a clean SIGTERM shutdown of the memory arteries.

Roadmap & Future Iterations
[ ] Deterministic CSV Replay: Replace the synthetic data pump with a microsecond-accurate historical replay agent to backtest strategies against real market events (e.g., Flash Crashes).

[ ] Hardware Acceleration (CUDA): Re-integrate parallel GPU execution for evaluating thousands of cross-exchange triangles simultaneously.

[ ] WSL/Linux Port: Adapt the SetThreadAffinityMask logic back to pthread_setaffinity_np for deployment on customized Linux kernels.

Author
Savinaya K S and Sumanth Halyal
Systems Engineering | High-Performance Computing

Disclaimer: This software is for educational and hackathon demonstration purposes only. It is not financial advice. Do not connect this to a live brokerage API without extensive risk management systems in place.
