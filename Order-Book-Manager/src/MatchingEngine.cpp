#include "orderbook/MatchingEngine.hpp"
#include <iostream>
#include <iomanip>

namespace orderbook {

std::pair<OrderId, std::vector<Trade>> MatchingEngine::addOrder(
    Side side, OrderType type, const Symbol& symbol,
    Price price, Quantity quantity)
{
    OrderId id = next_id_++;
    Order order{id, symbol, side, type, price, quantity, quantity, now_ns()};

    // Auto-create book for new symbols
    books_.emplace(symbol, OrderBook{});
    auto trades = books_.at(symbol).addOrder(order);

    if (trade_callback_) {
        for (const auto& trade : trades) {
            trade_callback_(trade);
        }
    }

    return {id, trades};
}

bool MatchingEngine::cancelOrder(const Symbol& symbol, OrderId id) {
    auto it = books_.find(symbol);
    if (it == books_.end()) return false;
    return it->second.cancelOrder(id);
}

bool MatchingEngine::modifyOrder(const Symbol& symbol, OrderId id,
                                  Price newPrice, Quantity newQty) {
    auto it = books_.find(symbol);
    if (it == books_.end()) return false;
    return it->second.modifyOrder(id, newPrice, newQty);
}

std::optional<BBO> MatchingEngine::getBBO(const Symbol& symbol) const {
    auto it = books_.find(symbol);
    if (it == books_.end()) return std::nullopt;
    return it->second.getBBO();
}

void MatchingEngine::printBook(const Symbol& symbol, int depth) const {
    auto it = books_.find(symbol);
    if (it == books_.end()) {
        std::cout << "No order book for " << symbol << std::endl;
        return;
    }
    std::cout << "===== " << symbol << " ORDER BOOK =====" << std::endl;
    it->second.printBook(depth);
}

void MatchingEngine::printAllBooks(int depth) const {
    if (books_.empty()) {
        std::cout << "No order books." << std::endl;
        return;
    }
    for (const auto& [symbol, book] : books_) {
        std::cout << "\n===== " << symbol << " ORDER BOOK =====" << std::endl;
        book.printBook(depth);
    }
}

void MatchingEngine::setTradeCallback(TradeCallback cb) {
    trade_callback_ = std::move(cb);
}

} // namespace orderbook