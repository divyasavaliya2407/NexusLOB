#include<iostream>
#include <iomanip>
#include "price_level.h"
#include <cstddef>



void PriceLevel:: add_order(Order &o){
    
   if(o.side == Side::BUY ){
        Level& ll = bids[o.price];
        if(ll.count == 0){
            
            ll.head = &o;
            ll.count++;
            ll.tail = ll.head;
            
        }

        else{
            
            ll.tail->next = &o;
            o.prev = ll.tail;
            ll.tail = &o;
            ll.count++;
        }   

    }
    else{
        Level& ll = asks[o.price];
        if(ll.count == 0){
            
            ll.head = &o;
            ll.count++;
            ll.tail = ll.head;
        }

        else{
            Order* node = &o;
            ll.tail->next = node;
            node->prev = ll.tail;
            ll.tail = node;
        }

    }
}

void PriceLevel:: remove_order(uint64_t id){
    for(auto it =bids.begin();it!=bids.end();it++){
        Level& ll=it->second;
        Order* cur = ll.head;
        while(cur){
            if(cur->id == id){
                if(cur->prev)cur->prev->next = cur ->next;
                if(cur->next)cur->next->prev = cur ->prev;
                if(cur==ll.head) ll.head=cur->next;
                if(cur==ll.tail) ll.tail=cur->prev;

                ll.count--;
                if(ll.count == 0)bids.erase(it);
                return;
            }
            cur=cur->next;
        }   
    }
    for(auto it =asks.begin();it!=asks.end();it++){
        Level& ll=it->second;
        Order* cur = ll.head;
        while(cur){
            if(cur->id == id){
                if(cur->prev)cur->prev->next = cur ->next;
                if(cur->next)cur->next->prev = cur ->prev;
                if(cur==ll.head) ll.head=cur->next;
                if(cur==ll.tail) ll.tail=cur->prev;

                ll.count--;
                if(ll.count == 0)asks.erase(it);
                return; 
            }
            cur=cur->next;
        }   
    }
}

double PriceLevel:: best_bid(){

    if(bids.empty()) return -1;
    else return bids.begin()-> first;
    
}

double PriceLevel:: best_ask(){
    if(asks.empty()) return -1;
    else return asks.begin() -> first;
}

void PriceLevel::print_book(){
    std::cout << "\n======ASK======\n";
    for(auto it = asks.begin(); it != asks.end();it++){
        std::cout<< "\n" << "Price " <<std::fixed << std::setprecision(2)<< it->first  << " " << "-> ";
        for(auto i = it -> second.head ; i!=nullptr;i=i->next ){
            std::cout << "[Order#" << i->id << " " <<  "qty:" << i->qty << "]";
        }
        std::cout <<std::endl;
    }

    


    std::cout << "\n======BID======\n";
    for(auto it = bids.begin(); it != bids.end();it++){
        std::cout<< "\n" << "Price "<<std::fixed << std::setprecision(2) << it->first  << " " << "-> ";
        for(auto i = it -> second.head ; i!= nullptr;i=i->next ){
            std::cout << "[Order#" << i->id << " " <<  "qty:" << i->qty << "]";
        }
        std::cout <<std::endl;
    }

    std::cout << "\n";
    std::cout << "-------------------------------------------\n";
    double bb=best_bid();
    double ba = best_ask();

    std::cout   << "\nBest Bid : " << (bb< 0 ? "empty" : std::to_string(bb)) << "\n";
    std::cout   << "\nBest Ask : " << (ba< 0 ? "empty" : std::to_string(ba)) << "\n";

    if(ba >0 and bb >0) std::cout << "\nSpread  : " << std::to_string(ba-bb) << "\n";

    std::cout << "\n";
}

uint64_t PriceLevel::first_in_queue(double price,Side side){
    if(side == Side::BUY){
        auto it = bids.find(price);
        if(it != bids.end()){
            return it->second.head->id ;
        }
        else {
            return 0; 
        }
    }
    if(side == Side::SELL){
        auto it = asks.find(price);
        if(it != asks.end()){
            return it->second.head->id ;
        }
        else return 0;
    }
}

Order* PriceLevel::best_bid_order(){
    if(bids.empty()) return NULL;
    return bids.begin()-> second.head;
}

Order* PriceLevel::best_ask_order(){
    if(asks.empty()) return NULL;
    return asks.begin()->second.head;
}