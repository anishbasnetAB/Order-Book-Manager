#pragma once
#include "Types.hpp"
#include <iostream>
#include <iomanip>

namespace orderbook {

// Created when a buy and sell order match
struct Trade {
    OrderId  buy_order_id;
    OrderId  sell_order_id;
    Price    price;          // always the resting order's price
    Quantity quantity;
    uint64_t timestamp;
};

inline std::ostream& operator<<(std::ostream& os, const Trade& trade) {
    os << "TRADE: " << trade.quantity << " @ $"
       << trade.price / 100 << "."
       << std::setfill('0') << std::setw(2) << trade.price % 100
       << " (buy=#" << trade.buy_order_id
       << " sell=#" << trade.sell_order_id << ")";
    return os;
}

} // namespace orderbook