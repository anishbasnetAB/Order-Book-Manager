#include <gtest/gtest.h>
#include "orderbook/PriceLevel.hpp"

using namespace orderbook;

static Order makeOrder(OrderId id, Quantity qty) {
    return Order{id, "AAPL", Side::Buy, OrderType::Limit, 15000, qty, qty, now_ns()};
}

TEST(PriceLevelTest, EmptyOnCreation) {
    PriceLevel level(15000);
    EXPECT_TRUE(level.empty());
    EXPECT_EQ(level.orderCount(), 0);
    EXPECT_EQ(level.totalQuantity(), 0);
}

TEST(PriceLevelTest, AddOrder) {
    PriceLevel level(15000);
    level.addOrder(makeOrder(1, 100));
    EXPECT_EQ(level.orderCount(), 1);
    EXPECT_EQ(level.totalQuantity(), 100);
}

TEST(PriceLevelTest, FIFOOrdering) {
    PriceLevel level(15000);
    level.addOrder(makeOrder(1, 100));
    level.addOrder(makeOrder(2, 50));
    EXPECT_EQ(level.front().id, 1);
}

TEST(PriceLevelTest, RemoveFromMiddle) {
    PriceLevel level(15000);
    level.addOrder(makeOrder(1, 100));
    level.addOrder(makeOrder(2, 50));
    level.addOrder(makeOrder(3, 80));
    EXPECT_TRUE(level.removeOrder(2));
    EXPECT_EQ(level.orderCount(), 2);
    EXPECT_EQ(level.totalQuantity(), 180);
}

TEST(PriceLevelTest, RemoveNonExistent) {
    PriceLevel level(15000);
    level.addOrder(makeOrder(1, 100));
    EXPECT_FALSE(level.removeOrder(999));
}

TEST(PriceLevelTest, PopFront) {
    PriceLevel level(15000);
    level.addOrder(makeOrder(1, 100));
    level.addOrder(makeOrder(2, 50));
    level.popFront();
    EXPECT_EQ(level.front().id, 2);
    EXPECT_EQ(level.totalQuantity(), 50);
}

TEST(PriceLevelTest, RemoveAllOrders) {
    PriceLevel level(15000);
    level.addOrder(makeOrder(1, 100));
    level.addOrder(makeOrder(2, 50));
    level.removeOrder(1);
    level.removeOrder(2);
    EXPECT_TRUE(level.empty());
    EXPECT_EQ(level.totalQuantity(), 0);
}

TEST(PriceLevelTest, PopFrontEmpty) {
    PriceLevel level(15000);
    level.popFront();
    EXPECT_TRUE(level.empty());
}

TEST(PriceLevelTest, BackReturnsLast) {
    PriceLevel level(15000);
    level.addOrder(makeOrder(1, 100));
    level.addOrder(makeOrder(2, 50));
    EXPECT_EQ(level.back().id, 2);
}