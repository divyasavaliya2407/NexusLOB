#include <iostream>
#include "matching_engine.h"
#include "order_pool.h"
int main() {

    OrderPool pool;

std::cout << "Pool available before: " << pool.available() << "\n";  // 10000

Order* o = pool.allocate();
o->id    = 1;
o->price = 505.0;
o->qty   = 100;
o->side  = Side::BUY;
o->type  = OrderType::LIMIT;

std::cout << "Pool available after alloc: " << pool.available() << "\n";  // 9999

pool.deallocate(o);
std::cout << "Pool available after free: " << pool.available() << "\n";   // 10000
    }