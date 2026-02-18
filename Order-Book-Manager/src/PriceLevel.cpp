#include "orderbook/PriceLevel.hpp"

namespace orderbook {

PriceLevel::PriceLevel(Price price) : price_(price) {}

void PriceLevel::addOrder(Order order) {
    total_quantity_ += order.remaining;
    orders_.push_back(order);
}

Order& PriceLevel::front() {
    return orders_.front();
}

Order& PriceLevel::back() {
    return orders_.back();
}

// Walk the list, find matching ID, subtract from total, erase, return true.
// If not found, return false.
bool PriceLevel::removeOrder(OrderId id) {
    for (auto it = orders_.begin(); it != orders_.end(); ++it) {
        if (it->id == id) {
            total_quantity_ -= it->remaining;
            orders_.erase(it);
            return true;
        }
    }
    return false;
}

void PriceLevel::popFront() {
    if (!orders_.empty()) {
        total_quantity_ -= orders_.front().remaining;
        orders_.pop_front();
    }
}

Price PriceLevel::price() const { return price_; }
Quantity PriceLevel::totalQuantity() const { return total_quantity_; }
size_t PriceLevel::orderCount() const { return orders_.size(); }
bool PriceLevel::empty() const { return orders_.empty(); }

} // namespace orderbook