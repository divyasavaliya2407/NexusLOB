#pragma once
#include <fstream>
#include <vector>
#include <cstdint>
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
    MatchingEngine();
    void process(uint64_t id, uint64_t timestamp, double price,
                 int qty, Side side, OrderType type);
    void execute_market_order(Order *o);
    
    void print_fills();
    std::vector<Fill>& get_fills() { return fills;}

    OrderBook get_book(){
        return book;    
    }   
    std::vector<uint64_t>& get_latency_log() { return latency_log; }

private:
    OrderPool pool;
    OrderBook book; 
    void match();
    std::vector <Fill> fills;
    std::ofstream fill_log;
    std::vector <uint64_t>  latency_log;
    
};
            
