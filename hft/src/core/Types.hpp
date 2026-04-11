#pragma once
#include <cstdint>

// 64-byte aligned to fit exactly in one L1 cache line
struct alignas(64) OrderBookUpdate {
    uint32_t symbol_id;        // 4 bytes
    float bids[3];             // 12 bytes
    float bid_sizes[3];        // 12 bytes
    float asks[3];             // 12 bytes
    float ask_sizes[3];        // 12 bytes
    uint32_t timestamp_ns;     // 4 bytes
    uint32_t padding;          // 4 bytes (Explicit padding to hit 64)
};

struct ExecutionSignal {
    uint32_t symbol_id_1;
    uint32_t symbol_id_2;
    uint32_t symbol_id_3;
    float expected_profit_margin;
};