#include "orderbook/OrderBook.hpp"
#include <iostream>
#include <iomanip>
#include <algorithm>

namespace orderbook {

std::vector<Trade> OrderBook::addOrder(Order order) {
    std::vector<Trade> trades;

    if (order.side == Side::Buy) {
        // Match against asks: while we have remaining AND asks exist AND price is acceptable
        while (order.remaining > 0 && !asks_.empty()) {
            if (order.type == OrderType::Limit && asks_.begin()->first > order.price) {
                break; // cheapest seller wants more than we'll pay
            }

            auto& level = asks_.begin()->second;
            Order& resting = level.front();

            Quantity trade_qty = std::min(order.remaining, resting.remaining);
            order.remaining -= trade_qty;
            resting.remaining -= trade_qty;

            // Trade price = resting order's price (buyer gets better deal)
            trades.push_back(Trade{order.id, resting.id, resting.price, trade_qty, now_ns()});

            if (resting.isFilled()) {
                order_lookup_.erase(resting.id);
                level.popFront();
            }
            if (level.empty()) {
                asks_.erase(asks_.begin());
            }
        }

        // Rest unfilled portion (market orders never rest)
        if (order.remaining > 0 && order.type == OrderType::Limit) {
            bids_.emplace(order.price, PriceLevel(order.price));
            auto& level = bids_.at(order.price);
            level.addOrder(order);
            order_lookup_[order.id] = &level.back();
        }

    } else {
        // Match against bids
        while (order.remaining > 0 && !bids_.empty()) {
            if (order.type == OrderType::Limit && bids_.begin()->first < order.price) {
                break; // highest buyer won't pay enough
            }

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

        if (order.remaining > 0 && order.type == OrderType::Limit) {
            asks_.emplace(order.price, PriceLevel(order.price));
            auto& level = asks_.at(order.price);
            level.addOrder(order);
            order_lookup_[order.id] = &level.back();
        }
    }

    return trades;
}

bool OrderBook::cancelOrder(OrderId id) {
    auto it = order_lookup_.find(id);
    if (it == order_lookup_.end()) return false;

    Order* order = it->second;
    Side side = order->side;
    Price price = order->price;

    if (side == Side::Buy) {
        auto level_it = bids_.find(price);
        if (level_it != bids_.end()) {
            level_it->second.removeOrder(id);
            if (level_it->second.empty()) bids_.erase(level_it);
        }
    } else {
        auto level_it = asks_.find(price);
        if (level_it != asks_.end()) {
            level_it->second.removeOrder(id);
            if (level_it->second.empty()) asks_.erase(level_it);
        }
    }

    order_lookup_.erase(it);
    return true;
}

bool OrderBook::modifyOrder(OrderId id, Price newPrice, Quantity newQty) {
    auto it = order_lookup_.find(id);
    if (it == order_lookup_.end()) return false;

    Order* order = it->second;
    Quantity filled = order->quantity - order->remaining;

    if (newQty <= filled) {
        cancelOrder(id);
        return true;
    }

    // Quantity decrease at same price: keep priority
    if (newPrice == order->price && newQty < order->quantity) {
        order->remaining = newQty - filled;
        order->quantity = newQty;
        return true;
    }

    // Price change or qty increase: cancel and re-add (loses priority)
    Symbol symbol = order->symbol;
    Side side = order->side;
    OrderType type = order->type;

    cancelOrder(id);

    Quantity new_remaining = newQty - filled;
    Order newOrder{id, symbol, side, type, newPrice, newQty, new_remaining, now_ns()};
    addOrder(newOrder);
    return true;
}

std::optional<BBO> OrderBook::getBBO() const {
    if (bids_.empty() && asks_.empty()) return std::nullopt;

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
    std::cout << "========== ORDER BOOK ==========" << std::endl;

    // Collect asks (sorted lowest first, display highest on top)
    std::vector<std::pair<Price, Quantity>> ask_levels;
    int count = 0;
    for (auto& [price, level] : asks_) {
        if (count >= depth) break;
        ask_levels.push_back({price, level.totalQuantity()});
        count++;
    }

    std::cout << "  ASKS:" << std::endl;
    for (int i = ask_levels.size() - 1; i >= 0; i--) {
        std::cout << "    $" << ask_levels[i].first / 100 << "."
                  << std::setfill('0') << std::setw(2) << ask_levels[i].first % 100
                  << " x " << ask_levels[i].second << std::endl;
    }

    std::cout << "  ---------- spread ----------" << std::endl;

    std::cout << "  BIDS:" << std::endl;
    count = 0;
    for (auto& [price, level] : bids_) {
        if (count >= depth) break;
        std::cout << "    $" << price / 100 << "."
                  << std::setfill('0') << std::setw(2) << price % 100
                  << " x " << level.totalQuantity() << std::endl;
        count++;
    }

    std::cout << "================================" << std::endl;
}

} // namespace orderbook