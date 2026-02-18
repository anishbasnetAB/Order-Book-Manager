#include <gtest/gtest.h>
#include "orderbook/Order.hpp"

using namespace orderbook;

TEST(OrderTest, Creation) {
    Order o{1, "AAPL", Side::Buy, OrderType::Limit, 15050, 100, 100, now_ns()};
    EXPECT_EQ(o.id, 1);
    EXPECT_EQ(o.symbol, "AAPL");
    EXPECT_EQ(o.side, Side::Buy);
    EXPECT_EQ(o.type, OrderType::Limit);
    EXPECT_EQ(o.price, 15050);
    EXPECT_EQ(o.quantity, 100);
    EXPECT_EQ(o.remaining, 100);
}

TEST(OrderTest, NotFilled) {
    Order o{1, "AAPL", Side::Buy, OrderType::Limit, 15050, 100, 50, now_ns()};
    EXPECT_FALSE(o.isFilled());
}

TEST(OrderTest, Filled) {
    Order o{1, "AAPL", Side::Buy, OrderType::Limit, 15050, 100, 0, now_ns()};
    EXPECT_TRUE(o.isFilled());
}

TEST(OrderTest, TimestampOrdering) {
    uint64_t t1 = now_ns();
    uint64_t t2 = now_ns();
    EXPECT_GE(t2, t1);
}

TEST(OrderTest, PrintDoesNotCrash) {
    Order o{1, "AAPL", Side::Buy, OrderType::Limit, 15050, 100, 100, now_ns()};
    std::ostringstream ss;
    ss << o;
    EXPECT_FALSE(ss.str().empty());
}

TEST(OrderTest, PrintFormat) {
    Order o{42, "GOOG", Side::Sell, OrderType::Market, 0, 50, 50, 0};
    std::ostringstream ss;
    ss << o;
    std::string output = ss.str();
    EXPECT_NE(output.find("SELL"), std::string::npos);
    EXPECT_NE(output.find("MARKET"), std::string::npos);
    EXPECT_NE(output.find("GOOG"), std::string::npos);
}