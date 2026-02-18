#pragma once
#include "./Order.hpp"
#include <list>

namespace orderbook {

    class PriceLevel
    {
        private:
            Price price_;
            std::list<Order> orders_;
            Quantity total_quantity_=0;
        
        public:
            PriceLevel(Price price);

            void addOrder(Order order);
            Order& back(); 
            Order& front();

            bool removeOrder(OrderId id);

            void popFront();

            Price price() const;

            Quantity totalQuantity() const;

            size_t orderCount() const;

            bool empty() const;

    };
}