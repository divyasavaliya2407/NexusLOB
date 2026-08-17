cmake_minimum_required(VERSION 3.16)

project(NexusLob)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=native -flto" CACHE STRING "" FORCE)
include_directories(include)

add_executable(lob
    src/main.cpp
    src/price_level.cpp
    src/order_book.cpp
    src/matching_engine.cpp
    src/order_pool.cpp
    
)   

add_executable(test
    src/price_level.cpp
    src/order_book.cpp
    src/matching_engine.cpp 
    src/order_pool.cpp
    tests/test_matching.cpp
)