#pragma once
#include "Types.hpp"

namespace orderbook {

struct Trade {
    OrderId  buy_order_id;
    OrderId  sell_order_id;
    Price    price;
    Quantity quantity;
    uint64_t timestamp;
};

}