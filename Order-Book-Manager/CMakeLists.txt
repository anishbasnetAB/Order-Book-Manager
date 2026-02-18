cmake_minimum_required(VERSION 3.16)

project(OrderBook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")

# Library
add_library(orderbook_lib STATIC
    src/Order.cpp
    src/PriceLevel.cpp
    src/OrderBook.cpp
    src/MatchingEngine.cpp
    src/CSVParser.cpp
)
target_include_directories(orderbook_lib PUBLIC ${CMAKE_SOURCE_DIR}/include)

# Main executable
add_executable(order_book_engine src/main.cpp)
target_link_libraries(order_book_engine PRIVATE orderbook_lib)

# Google Test
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.15.2
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(tests
    tests/test_order.cpp
    tests/test_pricelevel.cpp
    tests/test_orderbook.cpp
    tests/test_matching_engine.cpp
)
target_link_libraries(tests PRIVATE orderbook_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(tests)

