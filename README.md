# Quicksort vs BFPRT — K-th Element Selection Benchmark

**Authors:** Zain Tamer, Zain El-Abdin Awad

## Abstract
This repository contains the C++ benchmark used to compare two approaches for the K-th element selection problem:

1. Full-array sorting with **Quicksort** (custom implementation, pivot = first element).  
2. The **BFPRT (Blum–Floyd–Pratt–Rivest–Tarjan)** median-of-medians selection algorithm.

The experiment measures CPU time (nanoseconds) across repeated runs and reports the average time per iteration. Default setup: **1,000,000 random integers**, **k = 15**, **100 iterations** per method.

---

## Features
- Generate a random array of `N = 1,000,000` integers (values in `[0, 1,999,999]`).
- Compare two selection methods (Quicksort & BFPRT).
- Time measured using Windows `GetProcessTimes()` and reported in **nanoseconds** (average per iteration).
- Multi-threaded execution of each method (each method runs in its own thread, sequentially joined).

---

## Requirements
- **Windows** (code uses `<windows.h>` and `SetThreadPriority` / `GetProcessTimes`)  
- C++ compiler with C++17 support (tested with `g++` / MinGW and MSVC)  
- `pthread` support if using MinGW-w64 (for `std::thread` it is typically provided by the toolchain)

> **Note:** This implementation is Windows-specific due to the use of `GetProcessTimes()` and `SetThreadPriority()`.

---

## Files
- `selection_benchmark.cpp` — main implementation (the script you provided).
- `README.md` — this file.

---

## Build & Run

### Using g++ (MinGW / MSYS2)
Open a Windows shell (MSYS2 or MinGW) and run:
```bash
g++ -std=c++17 -O2 -march=native -pthread -o selection_benchmark selection_benchmark.cpp
./selection_benchmark.exe
