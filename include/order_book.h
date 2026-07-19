#pragma once
#include "price_level.h"
#include <map>
class OrderBook{
public:
    void insert(Order &o);
    void remove(uint64_t order_id); 
    double best_bid();
    double best_ask(); 
    void print_book();
    void cancel(uint64_t id);
    size_t order_count() {return id_map.size(); }
    uint64_t first_in_queue(double price , Side side);
    Order* best_bid_head();
    Order* best_ask_head();    
private:
    PriceLevel level;
    std::unordered_map <uint64_t,Order*> id_map;
    
};
