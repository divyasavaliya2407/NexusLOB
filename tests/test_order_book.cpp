#include <cassert>
#include <iostream>
#include "order_book.h"

void test_best_bid_ask() {
    OrderBook book;
    Order o1{1, 1000, 502.0, 100, Side::BUY,  OrderType::LIMIT};
    Order o2{2, 1001, 505.0,  60, Side::SELL, OrderType::LIMIT};
    book.insert(o1);
    book.insert(o2);
    assert(book.best_bid() == 502.0);
    assert(book.best_ask() == 505.0);
    std::cout << "PASS: test_best_bid_ask\n";
}

void test_empty_book() {
    OrderBook book;
    assert(book.best_bid() == -1.0);
    assert(book.best_ask() == -1.0);
    std::cout << "PASS: test_empty_book\n";
}

void test_idmap(){
    OrderBook book;
    Order o1{1, 1000, 502.0, 100, Side::BUY,  OrderType::LIMIT};
    Order o2{2, 1001, 500.0, 200, Side::BUY,  OrderType::LIMIT};
    Order o3{3, 1002, 505.0,  60, Side::SELL, OrderType::LIMIT};
    Order o4{4, 1003, 507.0,  90, Side::SELL, OrderType::LIMIT};

    book.insert(o1);
    book.insert(o2);
    book.insert(o3);
    book.insert(o4);
    assert(book.order_count() == 4);
    std::cout << "PASS: test_idmap\n";
}

void test_timepriority(){
    OrderBook book;
    Order o1{1, 1000, 502.0, 100, Side::BUY,  OrderType::LIMIT};
    Order o2{2, 1001, 500.0, 200, Side::SELL, OrderType::LIMIT};
    Order o3{3, 1002, 502.0,  60, Side::BUY,  OrderType::LIMIT};
    Order o4{4, 1003, 500.0,  90, Side::SELL, OrderType::LIMIT};

    book.insert(o1);
    book.insert(o2);
    book.insert(o3);
    book.insert(o4);
    
    assert(book.first_in_queue(502.0,Side::BUY) == 1);
    std::cout << "PASS: test_timepriority\n";
}
void test_singleside(){
    OrderBook book;
    Order o1{1, 1000, 502.0, 100, Side::BUY,  OrderType::LIMIT};
    book.insert(o1);

    assert(book.best_ask()== -1);
    std::cout << "PASS: test_singleside\n";
}

void test_linkedlistintegrity(){
    OrderBook book;
    Order o1{1, 1000, 502.0, 100, Side::BUY,  OrderType::LIMIT};
    Order o2{2, 1001, 502.0, 200, Side::BUY,  OrderType::LIMIT};
    Order o3{3, 1002, 502.0,  60, Side::BUY,  OrderType::LIMIT};

    book.insert(o1);
    book.insert(o2);
    book.insert(o3);

    assert(o3.prev == &o2);
    assert(o2.prev == &o1);
    assert(o1.prev == nullptr);
    assert(o1.next == &o2);
    assert(o2.next == &o3);
    assert(o3.next == nullptr);
    std::cout << "PASS: linked list integrity\n";
}

int main() {
    test_best_bid_ask();
    test_empty_book();
    test_idmap();
    test_timepriority();
    test_singleside();
    test_linkedlistintegrity();
    std::cout << "\nAll tests passed.\n";
    return 0;
}