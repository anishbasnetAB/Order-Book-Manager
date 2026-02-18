#pragma once
#include <cstdint>
#include <string>

namespace orderbook {

// Price in cents. $150.50 = 15050. Integer to avoid floating-point errors.
using Price = std::int64_t;

// Number of shares
using Quantity = std::uint32_t;

// Unique ID per order
using OrderId = std::uint64_t;

// Stock ticker: "AAPL", "GOOG"
using Symbol = std::string;

// Buy or Sell
enum class Side { Buy, Sell };

// Limit = specific price. Market = any price, fill immediately.
enum class OrderType { Limit, Market };

} // namespace orderbook