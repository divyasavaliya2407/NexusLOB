#include<iostream>
#include <iomanip>
#include "matching_engine.h"
#include <x86intrin.h>
MatchingEngine::MatchingEngine() : fill_log("fills.bin",std::ios::binary){}

void MatchingEngine::process(uint64_t id, uint64_t timestamp, double price,
                 int qty, Side side, OrderType type){

    if(type == OrderType::CANCEL){
        book.cancel(id);
        return;
    }          
    
    uint64_t start = __rdtsc();

    Order* o = pool.allocate();
    o->id        = id;
    o->timestamp = timestamp;
    o->price     = price;
    o->qty       = qty;
    o->side      = side;
    o->type      = type;
    o->prev      = nullptr;
    o->next      = nullptr;

    if(type == OrderType::MARKET){
        execute_market_order(o);
        pool.deallocate(o);
    }
    
    else{
        book.insert(*o);
        match();
    }
    uint64_t end = __rdtsc();
    uint64_t latency = end - start;
    latency_log.push_back(latency);
}

void MatchingEngine::match (){
    while(true){
        double bb = book.best_bid();
        double ba = book.best_ask();
        if(bb<0 or ba<0 or ba>bb ) break;
        
        Order* buy = book.best_bid_head();
        Order* sell = book.best_ask_head();
        
        if(!buy || !sell) break;

        int trade_qty = std::min(buy->qty,sell->qty);
        double trade_price = sell->price;

        Fill f;
        f.buy_order_id = buy->id;
        f.sell_order_id = sell->id;
        f.price = trade_price;
        f.qty = trade_qty;
        fills.push_back(f);

        // std::cout<< "[Fill] Buy#" << buy->id <<" "<<"Sell#" << sell->id << " | ";
        // std::cout << "Price: "<<trade_price <<" | " ;
        // std::cout<< "Qty: " <<trade_qty;
        // std::cout<<std::endl;

        fill_log.write(reinterpret_cast<const char*> (&f),sizeof(Fill));

        buy->qty -= trade_qty;  
        sell->qty -= trade_qty; 

        if(buy->qty == 0) book.remove(buy->id);
        if(sell->qty == 0) book.remove(sell->id);

    }
}   

void MatchingEngine::print_fills()  {
    std::cout << "\n=== FILLS ===\n";
    int i = 1;
    for (const Fill& f : fills) {
        std::cout << "Fill " << i++
                  << ": Buy#"   << f.buy_order_id
                  << " vs Sell#" << f.sell_order_id
                  << " @ "      << std::fixed << std::setprecision(2) << f.price
                  << " qty:"    << f.qty << "\n";
    }
}



void MatchingEngine::execute_market_order(Order* o){
    if(o->side == Side::BUY ){
        while(o->qty != 0){
            Order* sell = book.best_ask_head();

            if(!sell) break;

            double trade_price = sell->price;
            int trade_qty =std::min(sell->qty,o->qty);
            
            

            Fill f;
            f.buy_order_id = o->id;
            f.sell_order_id = sell->id;
            f.price = trade_price;
            f.qty = trade_qty;

            fills.push_back(f);
            // std::cout<< "[Fill] Buy#" << o->id <<" "<<"Sell#" << sell->id << " | ";
            // std::cout << "Price: "<<trade_price <<" | " ;
            // std::cout<< "Qty: " <<trade_qty;
            // std::cout<<std::endl;

            fill_log.write(reinterpret_cast<const char*>(&f), sizeof(Fill));

            o->qty -= trade_qty;
            sell->qty -= trade_qty;

            if(sell->qty == 0) {
                book.remove(sell->id);
                pool.deallocate(sell);
            }
            
        }

    }

    if(o->side == Side::SELL ){
        while(o->qty != 0){
            Order* buy = book.best_bid_head();

            if(!buy) break;

            double trade_price = buy->price;
            int trade_qty =std::min(buy->qty,o->qty);

            

            Fill f;
            f.buy_order_id = buy->id;
            f.sell_order_id = o->id;
            f.price = trade_price;
            f.qty = trade_qty;

            fills.push_back(f);
            // std::cout<< "[Fill] Buy#" << buy->id <<" "<<"Sell#" << o->id << " | ";
            // std::cout << "Price: "<<trade_price <<" | " ;
            // std::cout<< "Qty: " <<trade_qty;
            // std::cout<<std::endl;

            fill_log.write(reinterpret_cast<const char*>(&f), sizeof(Fill));
            o->qty -= trade_qty;
            buy->qty -= trade_qty;

            if(buy->qty == 0) {
                book.remove(buy->id);
                pool.deallocate(buy);   
            }
            
        }

    }
}