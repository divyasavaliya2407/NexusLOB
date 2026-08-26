# NexusLOB — Multithreaded Limit Order Book Matching Engine

## 1. Overview

NexusLOB is a C++ limit order book matching engine that processes real
market data through a lock-free, multithreaded pipeline. The project
mirrors the core infrastructure used inside HFT and market-making firms 
a price-time priority matching engine, a pre-allocated memory pool, and a
lock-free producer-consumer pipeline connecting ingestion, matching, and
analytics stages.

## 2. Architecture

### 2.1 System Pipeline

```
Ingestion Thread → Input Ring Buffer → Matching Thread → Output Ring Buffer → Analytics Thread
```
 
The **ingestion thread** reads raw trade data from a CSV file, parses each
row into an `Order`, and pushes it into a lock-free single-producer
single-consumer (SPSC) ring buffer.

The **matching thread** pops orders
from that buffer, runs them through the core matching engine (limit
matching, market order execution, and cancellation), and pushes any
resulting `Fill` events into a second output ring buffer. 

The **analytics thread** consumes fills from that buffer and computes running statistics —
fill count and average fill value — without ever touching the live order
book directly, keeping the matching thread fully isolated from I/O and
reporting work.

This separation means the matching thread — the part of the system where
latency actually matters — never blocks on file I/O, console output, or
statistics computation. All of that happens on other threads, in parallel.

### 2.2 Core Data Structures

- **Price levels**: Bids and asks are stored in `std::map<double,
  Level>` — a red-black tree that keeps price levels sorted automatically
  (bids descending, asks ascending), giving O(log n) insert and O(1) access
  to the best price via `begin()`.

- **Time priority**: Within a single price level, orders are linked using
  an **intrusive doubly linked list** — the `next`/`prev` pointers live
  directly inside the `Order` struct rather than in a separate container
  like `std::deque`. This makes cancelling an order in the middle of a
  queue an O(1) pointer relink instead of an O(n) scan, which is critical
  once order cancellation volume gets high.

- **Order lookup**: A `std::unordered_map<uint64_t, Order*>` maps order
  IDs directly to their memory location, giving O(1) cancel lookup instead
  of searching the book.

- **Memory management**: All order memory comes from a pre-allocated
  `OrderPool` — a fixed pool of 2,000,000 `Order` slots allocated once at
  startup. Incoming orders are handed a slot via `allocate()` and slots are
  returned via `deallocate()` when an order is fully filled or cancelled.
  This avoids calling `new`/`delete` on the hot path entirely, which would
  otherwise introduce unpredictable heap allocator latency into every
  single order.

### 2.3 Concurrency Design

The ring buffer connecting each pair of threads is a **lock-free SPSC
(single-producer single-consumer) buffer** built on `std::atomic<size_t>`
head and tail indices — no mutex is ever acquired on the critical path.

Two details matter here:

- **`alignas(64)` on head and tail** — without this, both atomics would
  likely share a single 64-byte CPU cache line. Every time the producer
  thread updates `tail`, the consumer's cached copy of that cache line
  would be invalidated even though `head` itself never changed — a
  phenomenon called **false sharing**. Padding each atomic to its own
  cache line eliminates this cross-thread cache contention.

- **`memory_order_acquire` / `memory_order_release`** — the producer
  writes the order into the buffer slot first, then stores the new `tail`
  value with `release` semantics. The consumer loads `tail` with
  `acquire` semantics before reading the slot. This ordering guarantees
  the consumer never observes the updated index before the actual data
  write has completed, without needing a full sequentially-consistent
  fence on every operation.

### 2.4 Design Decisions & Tradeoffs

- **`std::map` vs. flat array for price levels** — `std::map` was chosen
  for correctness and simplicity first. At the order rates tested here it
  performs well, but a flat, pre-sized array indexed by tick size would
  likely outperform it at much higher throughput by avoiding red-black
  tree rebalancing entirely. Left as documented future work rather than
  premature optimization.

- **Stack overflow on the object pool** — the `OrderPool` was initially
  implemented with `std::array<Order, POOL_SIZE>` as a member, which
  places the entire pool's memory on the stack. At 2,000,000 slots
  (~128MB, since each `Order` is cache-line aligned to 64 bytes), this
  overflowed the default 8MB thread stack and caused an immediate
  segmentation fault. The fix was switching to a heap-allocated
  `std::vector<Order>`, sized once in the constructor — the object itself
  stays small on the stack while its backing storage lives on the heap.

- **Binary logging over console output** — fills were initially printed
  via `std::cout` directly from the matching thread. Once the analytics
  thread was introduced and both threads wrote to the same console
  concurrently, output became interleaved and unreadable — a visible
  symptom of unsynchronized shared I/O. Fills are now written as raw
  bytes to a binary log file (`fills.bin`), removing both the string
  formatting overhead and the cross-thread console contention from the
  matching thread's critical path.

## 3. Benchmarking

### 3.1 Test Setup

- **Dataset**: Real Binance BTCUSDT trade data (January 1, 2024), sourced
  from Binance's public historical data archive
- **Orders processed**: 50,000 (subset of the full day's trade file)
- **Hardware**: CPU observed to scale dynamically between roughly 800 MHz
  and 5.5 GHz during testing (turbo boost active, ~20% average utilization
  reported by the OS during the run)

### 3.2 Results

| Metric | Value |
|---|---|
| Orders processed | 50,000 |
| Fills executed | 11,565 |
| Orders resting in book (unmatched) | 38,300 |
| Avg latency — unoptimized build | ~36,335 CPU cycles/order |
| Avg latency — `-O3 -march=native -flto` | 2,727.53 ns/order |

### 3.3 Analysis

Per-order latency was measured directly in CPU cycles using the hardware
Time Stamp Counter (`__rdtsc()`), wrapped around the entire `process()`
call for every order — covering pool allocation, book insertion, and
matching. Applying `-O3 -march=native -flto` produced a substantial
measured improvement over the baseline build.

Each flag contributes differently:

- **`-O3`** enables aggressive optimizations including loop unrolling,
  function inlining (e.g. `best_bid()` and `best_ask()` calls collapsing
  directly into their caller), and elimination of redundant computation.
- **`-march=native`** compiles specifically for the host CPU's instruction
  set rather than a generic baseline, allowing the compiler to use wider
  vector instructions available on this hardware.
- **`-flto`** (Link-Time Optimization) defers final optimization to link
  time, letting the compiler inline and optimize across `.cpp` file
  boundaries — for example, functions in `order_book.cpp` can be inlined
  directly into `matching_engine.cpp` even though they compile separately.

One caveat is worth stating plainly: this machine's CPU frequency scaled
dynamically throughout testing rather than running pinned at a fixed
clock speed. Reported nanosecond figures should be read as representative
under normal turbo-boost conditions rather than a hardware-invariant
absolute — a more rigorous benchmark would pin CPU frequency (e.g. via
`cpupower frequency-set`) before measuring.

## 4. What I'd Do Next

- Benchmark a flat, pre-sized array against `std::map` for price levels at
  significantly higher order volumes to quantify the crossover point
- Pin CPU frequency during benchmarking to remove turbo-boost variance
  from latency measurements
- Generate a flamegraph via `perf` to identify the actual hottest function
  in the matching path rather than inferring it from architecture alone
- Add thread affinity (`pthread_setaffinity_np`) to pin the matching
  thread to a dedicated physical core, isolating it from OS scheduler
  interference
- Extend the parser to full LOBSTER-format order book data (adds,
  cancels, and executions as separate event types) rather than trade-only
  data

## 5. Repository

https://github.com/divyasavaliya2407/NexusLOB