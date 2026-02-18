#include "orderbook/CSVParser.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <algorithm>

namespace orderbook {

static std::string toUpper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), ::toupper);
    return s;
}

static void printTrades(const std::vector<Trade>& trades) {
    for (const auto& t : trades) {
        std::cout << "  [TRADE] " << t << std::endl;
    }
}

static void printBBO(const Symbol& symbol, const std::optional<BBO>& bbo) {
    if (!bbo.has_value()) {
        std::cout << "  " << symbol << ": (empty book)" << std::endl;
        return;
    }
    const auto& b = bbo.value();
    std::cout << "  " << symbol << " BBO: ";
    if (b.best_bid > 0) {
        std::cout << "$" << b.best_bid / 100 << "."
                  << std::setfill('0') << std::setw(2) << b.best_bid % 100
                  << " x " << b.best_bid_qty;
    } else {
        std::cout << "-- x --";
    }
    std::cout << "  |  ";
    if (b.best_ask > 0) {
        std::cout << "$" << b.best_ask / 100 << "."
                  << std::setfill('0') << std::setw(2) << b.best_ask % 100
                  << " x " << b.best_ask_qty;
    } else {
        std::cout << "-- x --";
    }
    if (b.best_bid > 0 && b.best_ask > 0) {
        Price spread = b.best_ask - b.best_bid;
        std::cout << "  [spread: $" << spread / 100 << "."
                  << std::setfill('0') << std::setw(2) << spread % 100 << "]";
    }
    std::cout << std::endl;
}

void processCSV(MatchingEngine& engine, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return;
    }

    std::string line;
    int lineNum = 0;

    while (std::getline(file, line)) {
        lineNum++;
        if (line.empty() || line[0] == '#') continue;

        std::istringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;
        while (std::getline(ss, token, ',')) {
            tokens.push_back(token);
        }
        if (tokens.empty()) continue;

        std::string action = toUpper(tokens[0]);

        try {
            if (action == "NEW" && tokens.size() >= 6) {
                Side side = (toUpper(tokens[1]) == "BUY") ? Side::Buy : Side::Sell;
                OrderType type = (toUpper(tokens[2]) == "LIMIT") ? OrderType::Limit : OrderType::Market;
                Symbol symbol = tokens[3];
                Price price = std::stoll(tokens[4]);
                Quantity qty = static_cast<Quantity>(std::stoul(tokens[5]));

                auto [id, trades] = engine.addOrder(side, type, symbol, price, qty);
                std::cout << "[ORDER] id=" << id << " "
                          << (side == Side::Buy ? "BUY" : "SELL") << " "
                          << (type == OrderType::Limit ? "LIMIT" : "MARKET") << " "
                          << symbol << " " << qty << "@$"
                          << price / 100 << "." << std::setfill('0') << std::setw(2) << price % 100
                          << std::endl;
                printTrades(trades);

            } else if (action == "CANCEL" && tokens.size() >= 3) {
                Symbol symbol = tokens[1];
                OrderId id = std::stoull(tokens[2]);
                bool success = engine.cancelOrder(symbol, id);
                std::cout << "[CANCEL] Order #" << id << " "
                          << (success ? "cancelled" : "not found") << std::endl;

            } else if (action == "MODIFY" && tokens.size() >= 5) {
                Symbol symbol = tokens[1];
                OrderId id = std::stoull(tokens[2]);
                Price newPrice = std::stoll(tokens[3]);
                Quantity newQty = static_cast<Quantity>(std::stoul(tokens[4]));
                bool success = engine.modifyOrder(symbol, id, newPrice, newQty);
                std::cout << "[MODIFY] Order #" << id << " "
                          << (success ? "modified" : "not found") << std::endl;

            } else {
                std::cerr << "[WARN] Line " << lineNum << ": Invalid format: " << line << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "[ERROR] Line " << lineNum << ": " << e.what()
                      << " — " << line << std::endl;
        }
    }
    std::cout << "\nProcessing complete. " << lineNum << " lines read." << std::endl;
}

void interactiveMode(MatchingEngine& engine) {
    std::cout << "Order Book Engine — Interactive Mode" << std::endl;
    std::cout << "Type 'help' for available commands.\n" << std::endl;

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;

        std::istringstream ss(line);
        std::string cmd;
        ss >> cmd;
        cmd = toUpper(cmd);

        try {
            if (cmd == "BUY" || cmd == "SELL") {
                Side side = (cmd == "BUY") ? Side::Buy : Side::Sell;
                std::string typeStr, symbol;
                ss >> typeStr >> symbol;
                typeStr = toUpper(typeStr);
                OrderType type = (typeStr == "LIMIT") ? OrderType::Limit : OrderType::Market;

                Price price = 0;
                Quantity qty;
                if (type == OrderType::Limit) {
                    double priceDouble;
                    ss >> priceDouble >> qty;
                    price = static_cast<Price>(priceDouble * 100);
                } else {
                    ss >> qty;
                }

                auto [id, trades] = engine.addOrder(side, type, symbol, price, qty);
                std::cout << "  [ORDER] Added " << cmd << " " << typeStr << " "
                          << symbol << " " << qty << "@$"
                          << price / 100 << "." << std::setfill('0') << std::setw(2) << price % 100
                          << " (id=" << id << ")" << std::endl;
                printTrades(trades);

            } else if (cmd == "CANCEL") {
                std::string symbol; OrderId id;
                ss >> symbol >> id;
                bool success = engine.cancelOrder(symbol, id);
                std::cout << "  [CANCEL] Order #" << id << " "
                          << (success ? "cancelled" : "not found") << std::endl;

            } else if (cmd == "MODIFY") {
                std::string symbol; OrderId id; double priceDouble; Quantity qty;
                ss >> symbol >> id >> priceDouble >> qty;
                Price price = static_cast<Price>(priceDouble * 100);
                bool success = engine.modifyOrder(symbol, id, price, qty);
                std::cout << "  [MODIFY] Order #" << id << " "
                          << (success ? "modified" : "not found") << std::endl;

            } else if (cmd == "BOOK") {
                std::string symbol; ss >> symbol;
                engine.printBook(symbol);

            } else if (cmd == "BBO") {
                std::string symbol; ss >> symbol;
                printBBO(symbol, engine.getBBO(symbol));

            } else if (cmd == "BOOKS") {
                engine.printAllBooks();

            } else if (cmd == "LOAD") {
                std::string filename; ss >> filename;
                processCSV(engine, filename);

            } else if (cmd == "HELP") {
                std::cout << "  Commands:\n"
                          << "    buy limit SYMBOL PRICE QTY\n"
                          << "    sell limit SYMBOL PRICE QTY\n"
                          << "    buy market SYMBOL QTY\n"
                          << "    sell market SYMBOL QTY\n"
                          << "    cancel SYMBOL ORDER_ID\n"
                          << "    modify SYMBOL ID PRICE QTY\n"
                          << "    book SYMBOL\n"
                          << "    bbo SYMBOL\n"
                          << "    books\n"
                          << "    load FILENAME\n"
                          << "    help\n"
                          << "    quit" << std::endl;

            } else if (cmd == "QUIT" || cmd == "EXIT") {
                std::cout << "Goodbye!" << std::endl;
                break;

            } else {
                std::cout << "  Unknown command. Type 'help'." << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "  [ERROR] " << e.what() << std::endl;
        }
    }
}

} // namespace orderbook