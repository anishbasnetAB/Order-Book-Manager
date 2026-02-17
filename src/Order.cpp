#include "./include/orderbook/Order.hpp"

namespace orderbook {

    std::ostream& operator<<(std::ostream& os, const Order& order)
    {
        os<<"[";
        os<<(order.side== Side::Buy?"Buy":"Sell");
        os<<" ";
        os<<(order.orderType==OrderType::Limit?"Limit":"Market");
        os << " " << order.symbol;
        os << " " << order.remaining << "@$";
        os << order.price / 100 << "." << order.price % 100;
        os << " id=" << order.id;
        os << "]";
        return os;
    }
}

