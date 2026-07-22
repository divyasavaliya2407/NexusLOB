#pragma once 

#include <array>
#include <vector>
#include <cstddef>
#include "order.h"

static const size_t POOL_SIZE = 10000;

class OrderPool{
public:
    OrderPool();
    Order* allocate();
    void deallocate(Order *o);
    size_t available() {
            return free_list.size();
    }

private: 
std::array<Order,POOL_SIZE> pool; //Order array[10000]
std::vector<Order*> free_list;
};