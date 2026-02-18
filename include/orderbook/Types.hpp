#pragma once
#include <cstdint>
#include <string>

namespace orderbook{ //namespace for custom variable names

    using OrderId = std::uint64_t;  //giving nickname to existing type
    using Price = std::int64_t;    // so that we don't have to type computer types 
    using Symbol = std::string;     // all the type
    using Quantity = std::uint32_t;  //its more convinent and easy to remember

    using Timestamp = std::uint64_t;
    enum class Side {Buy,Sell};   //defining fixed set of choices

    enum class OrderType {Limit, Market};
}