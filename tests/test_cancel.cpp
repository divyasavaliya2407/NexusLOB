#include <cassert>
#include <iostream>
#include "matching_engine.h"

// Test 1 — cancel resting order
void test_cancel_resting() {
    MatchingEngine engine;
    Order o1{1, 1000, 505.0, 100, Side::BUY, OrderType::LIMIT};
    Order cancel{1, 0, 0.0, 0, Side::BUY, OrderType::CANCEL};

    engine.process(o1);
    assert(engine.get_book().best_bid() == 505.0);

    engine.process(cancel);
    assert(engine.get_book().best_bid() == -1.0);
    assert(engine.get_book().order_count() == 0);
    std::cout << "PASS: test_cancel_resting\n";
}

// Test 2 — cancel non existent order
void test_cancel_nonexistent() {
    MatchingEngine engine;
    Order cancel{99, 0, 0.0, 0, Side::BUY, OrderType::CANCEL};
    engine.process(cancel);  // should not crash
    assert(engine.get_book().order_count() == 0);
    std::cout << "PASS: test_cancel_nonexistent\n";
}

// Test 3 — cancel middle order in queue
void test_cancel_mid_queue() {
    MatchingEngine engine;
    Order o1{1, 1000, 505.0, 100, Side::BUY, OrderType::LIMIT};
    Order o2{2, 1001, 505.0, 200, Side::BUY, OrderType::LIMIT};
    Order o3{3, 1002, 505.0,  50, Side::BUY, OrderType::LIMIT};
    Order cancel{2, 0, 0.0, 0, Side::BUY, OrderType::CANCEL};

    engine.process(o1);
    engine.process(o2);
    engine.process(o3);
    engine.process(cancel); 

    assert(engine.get_book().order_count() == 2);
    assert(engine.get_book().best_bid() == 505.0);
    std::cout << "PASS: test_cancel_mid_queue\n";
}

// Test 4 — cancel then match remaining
void test_cancel_then_match() {
    MatchingEngine engine;
    Order o1{1, 1000, 505.0, 100, Side::BUY,  OrderType::LIMIT};
    Order o2{2, 1001, 505.0,  60, Side::BUY,  OrderType::LIMIT};
    Order cancel{1, 0, 0.0, 0, Side::BUY, OrderType::CANCEL};
    Order o3{3, 1002, 505.0,  60, Side::SELL, OrderType::LIMIT};

    engine.process(o1);
    engine.process(o2);
    engine.process(cancel);  // cancel o1, only o2 remains
    engine.process(o3);      // should match against o2 only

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