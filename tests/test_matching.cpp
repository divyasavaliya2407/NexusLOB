#include <cassert>
#include <iostream>
#include "matching_engine.h"

void test_limit_full_fill(){
    MatchingEngine engine;
    Order o1{1, 1000, 505.0, 100, Side::BUY,  OrderType::LIMIT};
    Order o2{2, 1001, 505.0, 100, Side::SELL, OrderType::LIMIT};
    engine.process(o1);
    engine.process(o2);
    
    assert(engine.get_fills().size() == 1);
    assert(engine.get_fills()[0].qty == 100);
    std::cout<<"PASS: test_limit_full_fill\n";
}

void test_limit_partial_fill(){
    MatchingEngine engine;
    Order o1{1, 1000, 505.0, 100, Side::BUY,  OrderType::LIMIT};
    Order o2{2, 1001, 505.0, 60, Side::SELL, OrderType::LIMIT};
    engine.process(o1);
    engine.process(o2);
    assert(engine.get_fills().size() == 1);
    assert(engine.get_fills()[0].qty == 60);
    assert(engine.get_book().best_bid() == 505.0);
    std::cout<<"PASS: test_limit_partial_fill\n";
}

void test_market_full_fill() {
    MatchingEngine engine;
    Order o1{1, 1000, 505.0, 100, Side::SELL, OrderType::LIMIT};
    Order o2{2, 1001,   0.0, 100, Side::BUY,  OrderType::MARKET};
    engine.process(o1);
    engine.process(o2);
    assert(engine.get_fills().size() == 1);
    assert(engine.get_fills()[0].qty == 100);
    std::cout << "PASS: test_market_full_fill\n";
}

void test_market_exhausts_book() {
    MatchingEngine engine;
    Order o1{1, 1000, 505.0,  60, Side::SELL, OrderType::LIMIT};
    Order o2{2, 1001,   0.0, 100, Side::BUY,  OrderType::MARKET};
    engine.process(o1);
    engine.process(o2);
    assert(engine.get_fills().size() == 1);
    assert(engine.get_fills()[0].qty == 60);
    
    assert(engine.get_book().best_ask() == -1);
    std::cout << "PASS: test_market_exhausts_book\n";
}   

int main() {
    test_limit_full_fill();
    test_limit_partial_fill();
    test_market_full_fill();
    test_market_exhausts_book();
    std::cout << "\nAll matching tests passed.\n";
    return 0;
}