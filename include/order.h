#pragma once
#include <cstdint>

enum class Side{
    BUY,
    SELL
};

enum class OrderType{LIMIT,MARKET,CANCEL};

struct alignas(64) Order{
    uint64_t id ;
    uint64_t timestamp;
    double price;
    int qty;
    Side side;
    OrderType type;
    Order* next= nullptr;
    Order* prev = nullptr;

};  

