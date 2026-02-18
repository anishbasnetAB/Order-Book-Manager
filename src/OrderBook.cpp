#include "orderbook/OrderBook.hpp"
#include <iostream>
#include <algorithm>
#include <vector>

namespace orderbook {

std::vector<Trade> OrderBook::addOrder(Order order) {
    std::vector<Trade> trades;

    if (order.side == Side::Buy) {
        while (order.remaining > 0 && !asks_.empty() && asks_.begin()->first <= order.price) {
            auto& level = asks_.begin()->second;
            Order& resting = level.front();

            Quantity trade_qty = std::min(order.remaining, resting.remaining);

            order.remaining -= trade_qty;
            resting.remaining -= trade_qty;

            trades.push_back(Trade{order.id, resting.id, resting.price, trade_qty, now_ns()});

            if (resting.isFilled()) {
                order_lookup_.erase(resting.id);
                level.popFront();
            }

            if (level.empty()) {
                asks_.erase(asks_.begin());
            }
        }

        if (order.remaining > 0) {
            bids_.emplace(order.price, PriceLevel(order.price));
            auto& level = bids_.at(order.price);
            level.addOrder(order);
            order_lookup_[order.id] = &level.back();
        }

    } else {
        while (order.remaining > 0 && !bids_.empty() && bids_.begin()->first >= order.price) {
            auto& level = bids_.begin()->second;
            Order& resting = level.front();

            Quantity trade_qty = std::min(order.remaining, resting.remaining);

            order.remaining -= trade_qty;
            resting.remaining -= trade_qty;

            trades.push_back(Trade{resting.id, order.id, resting.price, trade_qty, now_ns()});

            if (resting.isFilled()) {
                order_lookup_.erase(resting.id);
                level.popFront();
            }

            if (level.empty()) {
                bids_.erase(bids_.begin());
            }
        }

        if (order.remaining > 0) {
            asks_.emplace(order.price, PriceLevel(order.price));
            auto& level = asks_.at(order.price);
            level.addOrder(order);
            order_lookup_[order.id] = &level.back();
        }
    }

    return trades;
}

bool OrderBook::cancelOrder(OrderId id) {
    return false; // placeholder — Day 3
}

std::optional<BBO> OrderBook::getBBO() const {
    if (bids_.empty() && asks_.empty()) {
        return std::nullopt;
    }

    BBO bbo;

    if (!bids_.empty()) {
        bbo.best_bid = bids_.begin()->first;
        bbo.best_bid_qty = bids_.begin()->second.totalQuantity();
    }

    if (!asks_.empty()) {
        bbo.best_ask = asks_.begin()->first;
        bbo.best_ask_qty = asks_.begin()->second.totalQuantity();
    }

    return bbo;
}

void OrderBook::printBook(int depth) const {
    std::cout << "========== ORDER BOOK ==========\n";

    std::vector<std::pair<Price, Quantity>> ask_levels;
    int count = 0;
    for (auto& [price, level] : asks_) {
        if (count >= depth) break;
        ask_levels.push_back({price, level.totalQuantity()});
        count++;
    }

    std::cout << "  ASKS:\n";
    for (int i = ask_levels.size() - 1; i >= 0; i--) {
        std::cout << "    $" << ask_levels[i].first / 100
                  << "." << ask_levels[i].first % 100
                  << " x " << ask_levels[i].second << "\n";
    }

    std::cout << "  ---------- spread ----------\n";

    std::cout << "  BIDS:\n";
    count = 0;
    for (auto& [price, level] : bids_) {
        if (count >= depth) break;
        std::cout << "    $" << price / 100
                  << "." << price % 100
                  << " x " << level.totalQuantity() << "\n";
        count++;
    }

    std::cout << "================================\n";
}

}