# Concurrent Synchronization Mechanisms Benchmark (HPMR)

This project is a C++ benchmarking suite designed to evaluate the performance of various concurrency control mechanisms in a multi-threaded environment. It was developed as part of an Operating Systems course to deeply understand how different synchronization approaches impact performance, throughput, and CPU utilization when multiple threads contend for shared resources.

## Features

The project implements a shared counter that is concurrently incremented by multiple threads. It compares several synchronization strategies:

*   **Relax Counter:** Unsynchronized baseline (produces incorrect results, used to measure pure overhead).
*   **Mutex Counter:** Uses `std::mutex` to ensure mutual exclusion. A classic lock-based approach.
*   **CAS Counter:** Lock-free counter using `std::atomic::compare_exchange_weak` (Compare-And-Swap).
*   **Backoff CAS Counter:** Lock-free counter with an exponential backoff strategy to reduce contention during high thread concurrency.
*   **FAA Counter:** Lock-free counter using `std::atomic::fetch_add` (Fetch-And-Add) for atomic hardware-level increments.

## How It Works

1.  **Workload:** A total of `1,000,000` increments are divided as evenly as possible among a specified number of worker threads.
2.  **Benchmarking:** The program sweeps through different thread counts (from 1 to `MAX_THREADS`, default 100) and measures the execution time for each synchronization mechanism.
3.  **Data Export:** Results are printed in a CSV format (`Iteration, Counter, Threads, Time, Status`) to standard output, making it easy to pipe into a `.csv` file for data visualization and statistical analysis.
4.  **Validation:** The program checks if the final counter value matches the expected `1,000,000` increments, ensuring data consistency (Status: CORRECT/INCORRECT).

## Compilation and Execution

### Requirements
*   C++ compiler with C++11 support or higher (e.g., `g++` or `clang++`).

### Build
```bash
g++ -O3 -pthread main.cpp -o benchmark
```
*(Note: Use `-O3` for production benchmarking to allow compiler optimizations, and ensure `-pthread` is linked).*

### Run
To run the benchmark and output to console:
```bash
./benchmark
```

To run and save the results to a CSV file:
```bash
./benchmark > results.csv
```

## More infomation
Read `report.pdf` for more infomation.   