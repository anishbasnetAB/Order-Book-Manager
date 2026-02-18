#pragma once
#include "OrderBook.hpp"
#include <unordered_map>
#include <functional>

namespace orderbook {

using TradeCallback = std::function<void(const Trade&)>;

// Top-level class. One OrderBook per symbol. Assigns unique IDs.
class MatchingEngine {
private:
    std::unordered_map<Symbol, OrderBook> books_;
    OrderId next_id_ = 1;
    TradeCallback trade_callback_;

public:
    std::pair<OrderId, std::vector<Trade>> addOrder(
        Side side, OrderType type, const Symbol& symbol,
        Price price, Quantity quantity);
    bool cancelOrder(const Symbol& symbol, OrderId id);
    bool modifyOrder(const Symbol& symbol, OrderId id, Price newPrice, Quantity newQty);
    std::optional<BBO> getBBO(const Symbol& symbol) const;
    void printBook(const Symbol& symbol, int depth = 5) const;
    void printAllBooks(int depth = 5) const;
    void setTradeCallback(TradeCallback cb);
};

} // namespace orderbook