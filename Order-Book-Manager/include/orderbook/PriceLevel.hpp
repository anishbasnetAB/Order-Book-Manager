#pragma once
#include "Order.hpp"
#include <list>

namespace orderbook {

// Holds all orders at ONE specific price in FIFO order.
// Uses std::list for O(1) middle removal (cancellations).
// Caches total_quantity_ so we don't loop to sum every time.
class PriceLevel {
private:
    Price price_;
    std::list<Order> orders_;
    Quantity total_quantity_ = 0;

public:
    PriceLevel(Price price);

    void addOrder(Order order);
    Order& front();
    Order& back();
    bool removeOrder(OrderId id);
    void popFront();

    Price price() const;
    Quantity totalQuantity() const;
    size_t orderCount() const;
    bool empty() const;
};

} // namespace orderbook