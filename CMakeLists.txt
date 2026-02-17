cmake_minimum_required(VERSION 3.16)

project(OrderBook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(orderbook_lib STATIC
    src/MatchingEngine.cpp
    src/Order.cpp
    src/OrderBook.cpp
    src/PriceLevel.cpp
)

target_include_directories(orderbook_lib PUBLIC ${CMAKE_SOURCE_DIR}/include)

add_executable(myapp src/main.cpp)

target_link_libraries(myapp PRIVATE orderbook_lib)


# 4 source files → compile → orderbook_lib (toolbox of compiled code)
#                                   ↓
# main.cpp → compile → main.o + orderbook_lib → LINK → myapp (runnable binary)