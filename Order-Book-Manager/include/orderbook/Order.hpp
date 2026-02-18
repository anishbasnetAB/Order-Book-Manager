#pragma once
#include "Types.hpp"
#include <chrono>
#include <iostream>

namespace orderbook {

// Returns current time in nanoseconds (for timestamps)
inline uint64_t now_ns() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::high_resolution_clock::now().time_since_epoch()
    ).count();
}

// One order submitted to the exchange
struct Order {
    OrderId   id;          // unique receipt number
    Symbol    symbol;      // which stock
    Side      side;        // Buy or Sell
    OrderType type;        // Limit or Market
    Price     price;       // in cents (0 for market orders)
    Quantity  quantity;    // original amount (never changes)
    Quantity  remaining;   // unfilled shares (decremented by matching)
    uint64_t  timestamp;   // when placed (nanoseconds)

    bool isFilled() const { return remaining == 0; }
};

// Teaches C++ how to print an Order with std::cout << order
std::ostream& operator<<(std::ostream& os, const Order& order);

} // namespace orderbook