#include "orderbook/Order.hpp"
#include <iomanip>

namespace orderbook {

std::ostream& operator<<(std::ostream& os, const Order& order) {
    os << "[";
    os << (order.side == Side::Buy ? "BUY" : "SELL");
    os << " ";
    os << (order.type == OrderType::Limit ? "LIMIT" : "MARKET");
    os << " " << order.symbol;
    os << " " << order.remaining << "@$";
    os << order.price / 100 << "."
       << std::setfill('0') << std::setw(2) << order.price % 100;
    os << " id=" << order.id;
    os << "]";
    return os;
}

} // namespace orderbook