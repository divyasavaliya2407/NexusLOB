#include<iostream>
#include <iomanip>  
#include "price_level.h"
#include "order_book.h"

// TODO Day 16: replace &o with pool.allocate(o)
// Current implementation stores pointer to caller's stack variable
// This will break when orders are created inside loops or threads
// Object pool will give orders stable memory addresses

void OrderBook::insert(Order &o){

    level.add_order(o);
    id_map[o.id] = &o;
}

void OrderBook::remove(uint64_t order_id){
    auto it = id_map.find(order_id);
    if(it==id_map.end()) return;
    level.remove_order(order_id);
    id_map.erase(order_id);
    
}

double OrderBook::best_ask(){
    return level.best_ask();

}

double OrderBook::best_bid(){
    return level.best_bid();

}

void OrderBook::print_book(){
    return level.print_book();  
    std::cout << "Total orders tracked: " <<id_map.size()   << "\n";
}

uint64_t OrderBook:: first_in_queue(double price , Side side){
    return level.first_in_queue(price,side);
}

Order* OrderBook::best_bid_head(){
    return level.best_bid_order();
}

Order* OrderBook::best_ask_head(){
    return level.best_ask_order();
}

void OrderBook::cancel(uint64_t id){
    auto it = id_map.find(id);
    if(it == id_map.end()){
        std::cout << "[CANCEL REJECT] Order#" << id << " not found\n";
        return;
    }

    level.remove_order(id);
    id_map.erase(it);
    std::cout << "[CANCEL] Order#" << id << " removed\n";
}