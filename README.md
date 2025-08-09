# CNetConcurrencyAndCFlask

## Project Overview
This project implements three major modules in C:
1. **Network Servers (Part 4a)** — Single-threaded, `select()`, and `epoll()`-based TCP servers responding with "World" to "Hello" requests, including performance/load testing.
2. **Concurrency & Thread Pools (Part 4b)** — Experiments comparing processes vs threads, fixing race conditions with mutexes, scaling workloads, building a task queue, and implementing a thread-pool-based server.
3. **CFlask HTTP Micro-Framework (Part 4c)** — A minimal Flask-like web framework in C using `libHTTP`, supporting URL routing, query string and POST body parsing, nested routes, and benchmarking.

---

## Directory Layout
```
/part4a        # Network programming (single-thread, select, epoll servers)
/part4b        # Pthreads concurrency, thread pool servers
/part4c        # CFlask HTTP framework
```

---

## Build Instructions

### Requirements
- GCC / Clang
- POSIX environment (Linux recommended)
- `make` build system
- `libHTTP` installed for Part 4c

### General Build
From the project root:
```bash
make clean
make
```

---

## Running the Modules

### Part 4a — Network Servers
```bash
# Single-threaded server
./server1 <port>

# Select-based server
./server2 <port>

# Epoll-based server
./server3 <port>

# kserver variants (kernel queue backlog experiments)
./kserver1 <port>
./kserver2 <port>
./kserver3 <port>

# Example client
./client <host> <port>
```
To run load tests, execute multiple clients in parallel or use provided stress-test scripts.

---

### Part 4b — Concurrency & Thread Pools
```bash
# Process vs thread deposit scaling
./deposit_process
./deposit_thread

# Race condition demo and fix
./addmillion
./addmillion10

# Task queue + thread pool
./threadpool <num_threads>

# Thread-pool server
./server_threadpool <port> <num_threads>
```

---

### Part 4c — CFlask HTTP Framework
```bash
# Run CFlask server
./cflask_server <port>

# Example routes:
# /hello              -> returns "Hello, World!"
# /arithmetic/square  -> parses ?n=5 and returns square
# /echo               -> echoes POST body
```
Edit the route definitions in the CFlask source to add new endpoints.

---

## Load Testing
You can use `ab` (ApacheBench) or any HTTP benchmarking tool for CFlask:
```bash
ab -n 1000 -c 50 http://127.0.0.1:8080/hello
```
For TCP servers, use `netcat`, `telnet`, or custom clients to simulate load.

---

## Summary of Features
- **Part 4a:** Event-driven and blocking I/O servers, performance comparison.
- **Part 4b:** Thread synchronization, scaling, and efficient connection handling.
- **Part 4c:** Lightweight HTTP framework in C with route mapping and parameter parsing.
- **All parts:** Focus on performance measurement and concurrency handling.

---

## Author Notes
This repository is designed as a complete demonstration of low-level networking, concurrent programming, and minimal web server frameworks in C. The techniques here are relevant for high-performance backend systems.
