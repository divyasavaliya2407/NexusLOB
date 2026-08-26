# NexusLOB

A multithreaded C++ limit order book matching engine, built to mirror
core exchange infrastructure — price-time priority matching, lock-free
inter-thread pipelines, and a pre-allocated memory pool.

## Architecture

Ingestion Thread → Input Ring Buffer → Matching Thread → Output Ring Buffer → Analytics Thread

- Price levels: `std::map` sorted bid/ask
- Time priority: intrusive doubly linked list, O(1) cancel
- Order lookup: `unordered_map`, O(1) by id
- Memory: pre-allocated `OrderPool` (2M slots, heap-allocated)
- Concurrency: lock-free SPSC ring buffers, `alignas(64)`, acquire/release semantics

Full details in [writeup/lob_writeup.md](writeup/lob_writeup.md).

## Benchmarks

| Metric | Value |
|---|-