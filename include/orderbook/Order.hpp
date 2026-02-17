#pragma once
#include "./Types.hpp"
#include <chrono>
#include <iostream>


namespace orderbook{

    inline uint64_t now_ns() {  // to get timestamp
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::high_resolution_clock::now().time_since_epoch()
    ).count();
    }

    struct Order{  //custom order 
        OrderId id;
        Symbol symbol;
        Side side;
        OrderType orderType;
        Price price;
        Quantity quantity;
        Quantity remaining;
        uint64_t timestamp;

        bool isFilled() const {return remaining ==0;} //to check all order fullfiled or not

    };

    std::ostream& operator<<(std::ostream& os, const Order& order);
    //compiler does not know how to print custom Order so we teach here
}
