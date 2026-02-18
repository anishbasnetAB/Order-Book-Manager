#pragma once
#include "PriceLevel.hpp"
#include "Trade.hpp"
#include <map>
#include <unordered_map>
#include <vector>
#include <optional>

namespace orderbook {

struct BBO {
    Price    best_bid = 0;
    Quantity best_bid_qty = 0;
    Price    best_ask = 0;
    Quantity best_ask_qty = 0;
};

class OrderBook {
private:
    std::map<Price, PriceLevel, std::greater<Price>> bids_;
    std::map<Price, PriceLevel> asks_;
    std::unordered_map<OrderId, Order*> order_lookup_;

public:
    std::vector<Trade> addOrder(Order order);
    bool cancelOrder(OrderId id);
    std::optional<BBO> getBBO() const;
    void printBook(int depth = 5) const;
};

}