# Order Book Manager

A high-performance C++ engine that matches stock buy and sell orders by **price-time priority**, producing trades — the core algorithm that powers every stock exchange.

## What It Does

- Accepts incoming buy (bid) and sell (ask) orders
- Matches orders using **price-time priority** (best price first, then earliest submission time)
- Generates trade records when a match is found
- Parses order data from CSV files

## Tech Stack

- **Language:** C++17
- **Build System:** CMake + Make
- **Data Input:** CSV parser

## How to Build

```bash
cmake -B build
cmake --build build
./build/order_book
```

## Concepts Demonstrated

- Data structures: `std::map`, `std::queue`, priority queues
- Financial systems: order matching, trade execution
- File I/O: CSV parsing
- Systems programming in C++

## Why This Project

The order book is the fundamental data structure at the heart of every stock exchange and trading platform. Building one from scratch demonstrates a solid understanding of both data structures and real-world financial systems.

## Author

[Anish Basnet](https://github.com/anishbasnetAB)
