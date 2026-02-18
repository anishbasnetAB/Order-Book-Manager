#include "orderbook/PriceLevel.hpp"
#include <cassert>
#include <iostream>

int main() {
    using namespace orderbook;

    PriceLevel level(15000);

    level.addOrder(Order{1, "AAPL", Side::Buy, OrderType::Limit, 15000, 100, 100, now_ns()});
    level.addOrder(Order{2, "AAPL", Side::Buy, OrderType::Limit, 15000, 50, 50, now_ns()});

    assert(level.totalQuantity() == 150);
    assert(level.front().id == 1);
    assert(level.orderCount() == 2);

    level.removeOrder(1);
    assert(level.front().id == 2);
    assert(level.totalQuantity() == 50);

    level.popFront();
    assert(level.empty());

    std::cout << "Day 1 complete!" << std::endl;
    return 0;
}