#include "orderbook/OrderBook.hpp"
#include <iostream>

int main() {
    using namespace orderbook;

    OrderBook book;

    book.addOrder(Order{1, "AAPL", Side::Sell, OrderType::Limit, 15200, 100, 100, now_ns()});
    book.addOrder(Order{2, "AAPL", Side::Sell, OrderType::Limit, 15100, 50, 50, now_ns()});
    book.addOrder(Order{3, "AAPL", Side::Buy, OrderType::Limit, 14900, 80, 80, now_ns()});

    std::cout << "Before matching:\n";
    book.printBook();

    auto trades = book.addOrder(Order{4, "AAPL", Side::Buy, OrderType::Limit, 15150, 120, 120, now_ns()});

    for (auto& t : trades) {
        std::cout << "TRADE: " << t.quantity << " @ $"
                  << t.price / 100 << "." << t.price % 100 << "\n";
    }

    std::cout << "\nAfter matching:\n";
    book.printBook();

    return 0;
}