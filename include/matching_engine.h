#pragma once
#include "order_book.h"
#include "order_pool.h"
struct Fill{
    uint64_t buy_order_id;
    uint64_t sell_order_id;
    double price;
    int qty;

};

class MatchingEngine{
public:
    void process(uint64_t id, uint64_t timestamp, double price,
                 int qty, Side side, OrderType type);
    void execute_market_order(Order *o);
    
    void print_fills();
    std::vector<Fill>& get_fills() { return fills;}

    OrderBook get_book(){
        return book;    
    }

private:
    OrderPool pool;
    OrderBook book; 
    void match();
    std::vector <Fill> fills;
};

