#include <iostream>
#include "matching_engine.h"

int main() {
    MatchingEngine engine;

    engine.process(1, 1000, 510.0, 100, Side::BUY,  OrderType::LIMIT);
    engine.process(2, 1001, 505.0,  60, Side::SELL, OrderType::LIMIT);
    engine.process(3, 1002, 507.0,  40, Side::SELL, OrderType::LIMIT);

    engine.print_fills();
    return 0;
}