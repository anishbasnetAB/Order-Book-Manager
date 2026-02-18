#include "orderbook/CSVParser.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    using namespace orderbook;

    MatchingEngine engine;

    engine.setTradeCallback([](const Trade& trade) {
        std::cout << "  " << trade << std::endl;
    });

    if (argc > 1) {
        std::string filename = argv[1];
        std::cout << "Processing file: " << filename << std::endl;
        std::cout << "================================" << std::endl;
        processCSV(engine, filename);
        std::cout << "\n=== Final Book State ===" << std::endl;
        engine.printAllBooks();
    } else {
        interactiveMode(engine);
    }

    return 0;
}