#include "order_pool.h"
#include <stdexcept>

OrderPool::OrderPool() : pool(POOL_SIZE)    {
    for(int i=0;i<POOL_SIZE;i++){
        free_list.push_back(&pool[i]);
    }
}

Order* OrderPool::allocate(){
    if(free_list.empty()){
        throw std::runtime_error("OrderPool exhausted - no free slots avaliable");
    }
    Order* slot = free_list.back();
    free_list.pop_back();
    return slot;
}

void OrderPool ::deallocate(Order* o){
    if(o == nullptr) return;
    o->id        = 0;
    o->timestamp = 0;
    o->price     = 0.0;
    o->qty       = 0;
    o->prev      = nullptr;
    o->next      = nullptr;

    free_list.push_back(o);
}