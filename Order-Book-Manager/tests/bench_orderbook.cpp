#include "orderbook/MatchingEngine.hpp"
#include <iostream>
#include <chrono>
#include <iomanip>

using namespace orderbook;

template<typename Func>
void benchmark(const std::string& name, int iterations, Func fn) {
    for (int i = 0; i < 100; i++) fn(); // warmup

    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; i++) fn();
    auto end = std::chrono::high_resolution_clock::now();

    auto total_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
    double avg_ns = static_cast<double>(total_ns) / iterations;

    std::cout << std::left << std::setw(45) << name
              << std::right << std::setw(10) << std::fixed << std::setprecision(0)
              << avg_ns << " ns" << std::endl;
}

int main() {
    std::cout << "=== Order Book Engine — Benchmarks ===" << std::endl;

    benchmark("Add limit order (empty book)", 1000000, []() {
        OrderBook book;
        book.addOrder(Order{1, "AAPL", Side::Buy, OrderType::Limit, 15000, 100, 100, 0});
    });

    // Populated book
    OrderBook populated;
    for (int i = 0; i < 10000; i++) {
        Price price = 14000 + (i % 200) * 10;
        Side side = (i % 2 == 0) ? Side::Buy : Side::Sell;
        populated.addOrder(Order{static_cast<OrderId>(i + 1), "AAPL", side,
                                 OrderType::Limit, price, 100, 100, 0});
    }
    OrderId id = 20000;
    benchmark("Add limit order (10K in book)", 100000, [&]() {
        populated.addOrder(Order{id++, "AAPL", Side::Buy, OrderType::Limit, 13000, 100, 100, 0});
    });

    benchmark("Match (single level)", 100000, []() {
        OrderBook book;
        book.addOrder(Order{1, "AAPL", Side::Sell, OrderType::Limit, 15000, 100, 100, 0});
        book.addOrder(Order{2, "AAPL", Side::Buy, OrderType::Limit, 15000, 100, 100, 0});
    });

    benchmark("Match (sweep 10 levels)", 100000, []() {
        OrderBook book;
        for (int i = 0; i < 10; i++)
            book.addOrder(Order{static_cast<OrderId>(i + 1), "AAPL", Side::Sell,
                               OrderType::Limit, 15000 + i * 100, 100, 100, 0});
        book.addOrder(Order{100, "AAPL", Side::Buy, OrderType::Limit, 15900, 1000, 1000, 0});
    });

    benchmark("getBBO (1K book)", 1000000, [&]() {
        populated.getBBO();
    });

    // Throughput
    std::cout << "\n--- Throughput ---" << std::endl;
    MatchingEngine engine;
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 1000000; i++) {
        Price price = 14000 + (i % 200) * 10;
        Side side = (i % 2 == 0) ? Side::Buy : Side::Sell;
        engine.addOrder(side, OrderType::Limit, "AAPL", price, 100);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "1M orders in " << ms << " ms ("
              << std::fixed << std::setprecision(0) << 1000000.0 / ms * 1000
              << " orders/sec)" << std::endl;

    return 0;
}
