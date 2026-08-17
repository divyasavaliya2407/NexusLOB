#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include "order.h"

template<typename T,size_t N >
class RingBuffer{
public:
    RingBuffer():head(0),tail(0){}; 
    bool push(const T& o){
        size_t current_tail = tail.load(std::memory_order_relaxed);
        size_t next_tail = (current_tail+1) %N;

        if(next_tail == head.load(std::memory_order_acquire)) return false;

        buffer[current_tail] = o;
        tail.store(next_tail,std::memory_order_release);
        return true;

    }

    bool pop(T&o){
        size_t current_head = head.load(std::memory_order_acquire);
        if(current_head == tail.load(std::memory_order_acquire)) return false;

        o= buffer[current_head];
        head.store((current_head+1)%N ,std::memory_order_release)   ;
        return true;
    }

    bool empty() {
        return head.load(std::memory_order_acquire) ==
               tail.load(std::memory_order_acquire);
    }

    bool full() {   
        size_t next_tail = (tail.load(std::memory_order_acquire) + 1) % N;
        return next_tail == head.load(std::memory_order_acquire);
    }
private: 
    alignas(64) std::atomic<size_t> head;
    alignas(64) std::atomic <size_t> tail;
    std::array<T,N> buffer;
};