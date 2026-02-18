#pragma once
#include "MatchingEngine.hpp"
#include <string>

namespace orderbook {

void processCSV(MatchingEngine& engine, const std::string& filename);
void interactiveMode(MatchingEngine& engine);

} // namespace orderbook