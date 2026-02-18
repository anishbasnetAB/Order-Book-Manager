#include <gtest/gtest.h>
#include "orderbook/OrderBook.hpp"

using namespace orderbook;

static Order makeBuy(OrderId id, Price price, Quantity qty) {
    return Order{id, "AAPL", Side::Buy, OrderType::Limit, price, qty, qty, now_ns()};
}
static Order makeSell(OrderId id, Price price, Quantity qty) {
    return Order{id, "AAPL", Side::Sell, OrderType::Limit, price, qty, qty, now_ns()};
}
static Order makeMarketBuy(OrderId id, Quantity qty) {
    return Order{id, "AAPL", Side::Buy, OrderType::Market, 0, qty, qty, now_ns()};
}
static Order makeMarketSell(OrderId id, Quantity qty) {
    return Order{id, "AAPL", Side::Sell, OrderType::Market, 0, qty, qty, now_ns()};
}

TEST(OrderBookTest, LimitBuyRests) {
    OrderBook book;
    auto trades = book.addOrder(makeBuy(1, 15000, 100));
    EXPECT_TRUE(trades.empty());
    auto bbo = book.getBBO();
    EXPECT_EQ(bbo->best_bid, 15000);
}

TEST(OrderBookTest, LimitSellRests) {
    OrderBook book;
    auto trades = book.addOrder(makeSell(1, 15100, 50));
    EXPECT_TRUE(trades.empty());
    EXPECT_EQ(book.getBBO()->best_ask, 15100);
}

TEST(OrderBookTest, NoMatchSpread) {
    OrderBook book;
    book.addOrder(makeBuy(1, 14900, 100));
    book.addOrder(makeSell(2, 15100, 50));
    auto bbo = book.getBBO();
    EXPECT_EQ(bbo->best_bid, 14900);
    EXPECT_EQ(bbo->best_ask, 15100);
}

TEST(OrderBookTest, ExactMatch) {
    OrderBook book;
    book.addOrder(makeSell(1, 15000, 100));
    auto trades = book.addOrder(makeBuy(2, 15000, 100));
    ASSERT_EQ(trades.size(), 1);
    EXPECT_EQ(trades[0].quantity, 100);
    EXPECT_EQ(trades[0].price, 15000);
    EXPECT_FALSE(book.getBBO().has_value());
}

TEST(OrderBookTest, BuyMatchesBestAsk) {
    OrderBook book;
    book.addOrder(makeSell(1, 15000, 100));
    auto trades = book.addOrder(makeBuy(2, 15200, 100));
    EXPECT_EQ(trades[0].price, 15000); // resting price
}

TEST(OrderBookTest, PartialFillBuy) {
    OrderBook book;
    book.addOrder(makeSell(1, 15000, 50));
    auto trades = book.addOrder(makeBuy(2, 15000, 100));
    EXPECT_EQ(trades[0].quantity, 50);
    EXPECT_EQ(book.getBBO()->best_bid, 15000);
    EXPECT_EQ(book.getBBO()->best_bid_qty, 50);
}

TEST(OrderBookTest, PartialFillSell) {
    OrderBook book;
    book.addOrder(makeBuy(1, 15000, 100));
    auto trades = book.addOrder(makeSell(2, 15000, 150));
    EXPECT_EQ(trades[0].quantity, 100);
    EXPECT_EQ(book.getBBO()->best_ask_qty, 50);
}

TEST(OrderBookTest, MultiLevelSweep) {
    OrderBook book;
    book.addOrder(makeSell(1, 15000, 50));
    book.addOrder(makeSell(2, 15100, 50));
    book.addOrder(makeSell(3, 15200, 50));
    auto trades = book.addOrder(makeBuy(4, 15200, 120));
    ASSERT_EQ(trades.size(), 3);
    EXPECT_EQ(trades[0].price, 15000);
    EXPECT_EQ(trades[1].price, 15100);
    EXPECT_EQ(trades[2].price, 15200);
}

TEST(OrderBookTest, MarketBuyFills) {
    OrderBook book;
    book.addOrder(makeSell(1, 15000, 100));
    auto trades = book.addOrder(makeMarketBuy(2, 50));
    EXPECT_EQ(trades[0].quantity, 50);
}

TEST(OrderBookTest, MarketBuyNoLiquidity) {
    OrderBook book;
    auto trades = book.addOrder(makeMarketBuy(1, 100));
    EXPECT_TRUE(trades.empty());
    EXPECT_FALSE(book.getBBO().has_value());
}

TEST(OrderBookTest, MarketSellFills) {
    OrderBook book;
    book.addOrder(makeBuy(1, 15000, 100));
    auto trades = book.addOrder(makeMarketSell(2, 60));
    EXPECT_EQ(trades[0].quantity, 60);
}

TEST(OrderBookTest, MarketOrderNeverRests) {
    OrderBook book;
    book.addOrder(makeSell(1, 15000, 30));
    book.addOrder(makeMarketBuy(2, 100));
    EXPECT_FALSE(book.getBBO().has_value());
}

TEST(OrderBookTest, CancelExisting) {
    OrderBook book;
    book.addOrder(makeBuy(1, 15000, 100));
    EXPECT_TRUE(book.cancelOrder(1));
    EXPECT_FALSE(book.getBBO().has_value());
}

TEST(OrderBookTest, CancelNonExistent) {
    OrderBook book;
    EXPECT_FALSE(book.cancelOrder(999));
}

TEST(OrderBookTest, CancelAlreadyCancelled) {
    OrderBook book;
    book.addOrder(makeBuy(1, 15000, 100));
    EXPECT_TRUE(book.cancelOrder(1));
    EXPECT_FALSE(book.cancelOrder(1));
}

TEST(OrderBookTest, CancelUpdatesBook) {
    OrderBook book;
    book.addOrder(makeBuy(1, 15000, 100));
    book.addOrder(makeBuy(2, 14900, 50));
    book.cancelOrder(1);
    EXPECT_EQ(book.getBBO()->best_bid, 14900);
}

TEST(OrderBookTest, BBOEmptyBook) {
    OrderBook book;
    EXPECT_FALSE(book.getBBO().has_value());
}

TEST(OrderBookTest, BBOUpdatesAfterTrade) {
    OrderBook book;
    book.addOrder(makeSell(1, 15000, 100));
    book.addOrder(makeSell(2, 15100, 50));
    book.addOrder(makeBuy(3, 15000, 100));
    EXPECT_EQ(book.getBBO()->best_ask, 15100);
}

TEST(OrderBookTest, FullScenario) {
    OrderBook book;
    book.addOrder(makeSell(1, 15400, 100));
    book.addOrder(makeSell(2, 15300, 80));
    book.addOrder(makeSell(3, 15200, 50));
    book.addOrder(makeSell(4, 15100, 200));
    book.addOrder(makeBuy(5, 14900, 150));
    book.addOrder(makeBuy(6, 14800, 100));

    auto trades = book.addOrder(makeBuy(7, 15250, 300));
    EXPECT_EQ(trades.size(), 2);

    auto trades2 = book.addOrder(makeMarketSell(8, 100));
    EXPECT_FALSE(trades2.empty());

    book.cancelOrder(6);
    EXPECT_TRUE(book.getBBO().has_value());
}