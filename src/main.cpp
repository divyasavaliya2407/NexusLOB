#include <iostream>
#include "matching_engine.h"

int main() {

    MatchingEngine engine;

    Order o1{1, 1000, 510.0, 100, Side::BUY,  OrderType::LIMIT};
    Order o2{2, 1001, 505.0,  60, Side::SELL, OrderType::LIMIT};
    Order o3{3, 1002, 507.0,  40, Side::SELL, OrderType::LIMIT};

    engine.process(o1);
    engine.process(o2);
    engine.process(o3);

    engine.print_fills();

    return 0;
    }