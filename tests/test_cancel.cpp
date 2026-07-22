#include <cassert>
#include <iostream>
#include "matching_engine.h"

// Test 1 — cancel resting order
void test_cancel_resting() {
    MatchingEngine engine;
    
    
    engine.process(1, 1000, 505.0, 100, Side::BUY, OrderType::LIMIT);
    
    assert(engine.get_book().best_bid() == 505.0);

    engine.process(1, 0, 0.0, 0, Side::BUY, OrderType::CANCEL);
    assert(engine.get_book().best_bid() == -1.0);
    assert(engine.get_book().order_count() == 0);
    std::cout << "PASS: test_cancel_resting\n";
}

// Test 2 — cancel non existent order
void test_cancel_nonexistent() {
    MatchingEngine engine;
    
    engine.process(99, 0, 0.0, 0, Side::BUY, OrderType::CANCEL);  // should not crash
    assert(engine.get_book().order_count() == 0);
    std::cout << "PASS: test_cancel_nonexistent\n";
}

// Test 3 — cancel middle order in queue
void test_cancel_mid_queue() {
    MatchingEngine engine;
    

    engine.process(1, 1000, 505.0, 100, Side::BUY, OrderType::LIMIT);
    engine.process(2, 1001, 505.0, 200, Side::BUY, OrderType::LIMIT);
    engine.process(3, 1002, 505.0,  50, Side::BUY, OrderType::LIMIT);
    engine.process(2, 0, 0.0, 0, Side::BUY, OrderType::CANCEL); 

    assert(engine.get_book().order_count() == 2);
    assert(engine.get_book().best_bid() == 505.0);
    std::cout << "PASS: test_cancel_mid_queue\n";
}

// Test 4 — cancel then match remaining
void test_cancel_then_match() {
    MatchingEngine engine;

    engine.process(1, 1000, 505.0, 100, Side::BUY,  OrderType::LIMIT);
    engine.process(2, 1001, 505.0,  60, Side::BUY,  OrderType::LIMIT);
    engine.process(1, 0, 0.0, 0, Side::BUY, OrderType::CANCEL);  // cancel o1, only o2 remains
    engine.process(3, 1002, 505.0,  60, Side::SELL, OrderType::LIMIT);      // should match against o2 only

    assert(engine.get_fills().size() == 1);
    assert(engine.get_fills()[0].buy_order_id == 2);  // o2, not o1
    assert(engine.get_fills()[0].qty == 60);
    std::cout << "PASS: test_cancel_then_match\n";
}

int main() {
    test_cancel_resting();
    test_cancel_nonexistent();
    test_cancel_mid_queue();
    test_cancel_then_match();
    std::cout << "\nAll cancel tests passed.\n";
    return 0;
}