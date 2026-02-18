#include <gtest/gtest.h>
#include "orderbook/MatchingEngine.hpp"

using namespace orderbook;

TEST(MatchingEngineTest, UniqueIDs) {
    MatchingEngine engine;
    auto [id1, t1] = engine.addOrder(Side::Buy, OrderType::Limit, "AAPL", 15000, 100);
    auto [id2, t2] = engine.addOrder(Side::Sell, OrderType::Limit, "GOOG", 280000, 50);
    EXPECT_EQ(id1, 1);
    EXPECT_EQ(id2, 2);
}

TEST(MatchingEngineTest, MultiSymbolIsolation) {
    MatchingEngine engine;
    engine.addOrder(Side::Sell, OrderType::Limit, "AAPL", 15000, 100);
    engine.addOrder(Side::Sell, OrderType::Limit, "GOOG", 280000, 50);
    auto [id, trades] = engine.addOrder(Side::Buy, OrderType::Limit, "AAPL", 15000, 60);
    EXPECT_EQ(trades.size(), 1);
    auto goog_bbo = engine.getBBO("GOOG");
    EXPECT_EQ(goog_bbo->best_ask, 280000);
}

TEST(MatchingEngineTest, AutoCreateBooks) {
    MatchingEngine engine;
    engine.addOrder(Side::Buy, OrderType::Limit, "TSLA", 25000, 100);
    EXPECT_EQ(engine.getBBO("TSLA")->best_bid, 25000);
}

TEST(MatchingEngineTest, BBONonExistent) {
    MatchingEngine engine;
    EXPECT_FALSE(engine.getBBO("FAKE").has_value());
}

TEST(MatchingEngineTest, CancelBySymbol) {
    MatchingEngine engine;
    auto [id1, t1] = engine.addOrder(Side::Buy, OrderType::Limit, "AAPL", 15000, 100);
    engine.addOrder(Side::Buy, OrderType::Limit, "GOOG", 280000, 50);
    EXPECT_TRUE(engine.cancelOrder("AAPL", id1));
    EXPECT_FALSE(engine.getBBO("AAPL").has_value());
    EXPECT_TRUE(engine.getBBO("GOOG").has_value());
}

TEST(MatchingEngineTest, CancelWrongSymbol) {
    MatchingEngine engine;
    auto [id, t] = engine.addOrder(Side::Buy, OrderType::Limit, "AAPL", 15000, 100);
    EXPECT_FALSE(engine.cancelOrder("GOOG", id));
}

TEST(MatchingEngineTest, TradeCallback) {
    MatchingEngine engine;
    int tradeCount = 0;
    engine.setTradeCallback([&tradeCount](const Trade&) { tradeCount++; });
    engine.addOrder(Side::Sell, OrderType::Limit, "AAPL", 15000, 100);
    engine.addOrder(Side::Buy, OrderType::Limit, "AAPL", 15000, 60);
    EXPECT_EQ(tradeCount, 1);
}

TEST(MatchingEngineTest, MarketOrder) {
    MatchingEngine engine;
    engine.addOrder(Side::Sell, OrderType::Limit, "AAPL", 15000, 100);
    auto [id, trades] = engine.addOrder(Side::Buy, OrderType::Market, "AAPL", 0, 50);
    EXPECT_EQ(trades.size(), 1);
}

TEST(MatchingEngineTest, FullIntegration) {
    MatchingEngine engine;
    engine.addOrder(Side::Sell, OrderType::Limit, "AAPL", 15200, 100);
    engine.addOrder(Side::Sell, OrderType::Limit, "AAPL", 15100, 50);
    engine.addOrder(Side::Buy, OrderType::Limit, "AAPL", 14900, 80);
    engine.addOrder(Side::Sell, OrderType::Limit, "GOOG", 280000, 40);
    engine.addOrder(Side::Buy, OrderType::Limit, "GOOG", 278000, 60);

    auto [id, trades] = engine.addOrder(Side::Buy, OrderType::Limit, "AAPL", 15150, 70);
    EXPECT_EQ(trades.size(), 1);
    EXPECT_EQ(trades[0].quantity, 50);
    EXPECT_EQ(engine.getBBO("AAPL")->best_ask, 15200);
    EXPECT_EQ(engine.getBBO("GOOG")->best_ask, 280000);
}