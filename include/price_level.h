#pragma once
#include <map>
#include <deque>    
#include "order.h"
#include <functional>
#include<cstddef>

struct Level {
    Order* head  = nullptr;  
    Order* tail  = nullptr;  
    int    count = 0;
};

class PriceLevel{

public :
    void add_order(Order &o);
    void remove_order(uint64_t id);
    double best_bid();
    double best_ask();
    void print_book();
    uint64_t first_in_queue(double price , Side side);
    Order* best_bid_order();
    Order* best_ask_order();
private:
    std::map<double,Level,std::greater<double>> bids;
    std::map<double,Level> asks;

    
};


