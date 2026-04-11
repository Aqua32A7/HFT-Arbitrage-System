cmake_minimum_required(VERSION 3.18)
project(hft_arb_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(hft_engine 
    src/main.cpp
    src/agents/MarketDataAgent.cpp
    src/agents/ExecutionAgent.cpp
    src/strategy/ArbEngine.cpp
    src/visualization/Visualizer.cpp
)

target_link_libraries(hft_engine PRIVATE Threads::Threads)