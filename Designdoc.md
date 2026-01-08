# Memory Management Simulator - Design Document

## 1. Overview
This project simulates an Operating System's memory management subsystem. It allows users to allocate physical memory using various strategies, simulate a multilevel CPU cache hierarchy, and translate virtual addresses using paging.

## 2. Architecture
The system is modular, consisting of three main components:
1.  **Memory Allocator:** Manages a contiguous block of physical RAM.
2.  **Cache Simulator:** Simulates L1 and L2 caches with LRU replacement.
3.  **Virtual Memory Unit (MMU):** Manages Page Tables and handles Page Faults.

## 3. Implementation Details

### A. Memory Allocation
- **Structure:** Uses a Linked List of `MemoryBlock` structures. Each block tracks its ID, size, status (Free/Used), and starting address.
- **Algorithms:**
    - *First Fit:* Scans for the first sufficient hole.
    - *Best Fit:* Scans the entire list for the smallest sufficient hole.
    - *Worst Fit:* Scans for the largest hole.
- **Coalescing:** When `free()` is called, the allocator checks immediate neighbors. If they are free, they are merged into a single larger block to reduce external fragmentation.

### B. Cache System
- **Hierarchy:** `L1 Cache` (connected to CPU) -> `L2 Cache` -> `Main Memory`.
- **Addressing:** Bitwise operations extract the **Tag**, **Index**, and **Offset** from the physical address.
- **Replacement Policy:** **LRU** (Least Recently Used). We maintain a logical `globalTime` clock. Every access updates the line's timestamp. On eviction, the line with the lowest timestamp is replaced.

### C. Virtual Memory
- **Paging:** The MMU translates Virtual Addresses (VA) to Physical Addresses (PA).
- **Page Table:** A `map` stores valid frame mappings.
- **Page Fault Handling:** If a page is not found:
    1.  The system checks for a free frame.
    2.  If memory is full, it uses **FIFO** (First-In-First-Out) to evict the oldest loaded page.
    3.  The new page is loaded into the freed frame.

### D. Architecture Diagram
       +-----------------+
       |  CLI / User     |
       +-----------------+
               |
               v
       +-----------------+       +--------------------------+
       | Virtual Memory  | ----> |      Page Table (Map)    |
       |     (MMU)       |       +--------------------------+
       +-----------------+
               | (Translates VA -> PA)
               v
       +-----------------+       +--------------------------+
       |    L1 Cache     | <---> |      L2 Cache            |
       +-----------------+       +--------------------------+
               |                       |
               v                       v
       +----------------------------------------------------+
       |              Physical Memory (RAM)                 |
       |      (Managed by Allocator - First/Best Fit)       |
       +----------------------------------------------------+

## 4. Building and Running
The project uses a standard Makefile.
- **Build:** Run `mingw32-make`.
- **Run:** `.\memsim.exe`
- **Clean:** `mingw32-make clean`

## 5. Usage
The CLI supports the following commands:
- `clear`: clears previous.
- `malloc <size>`: Allocate memory.
- `free <id>`: Free memory .
- `dump`: Visualize physical memory and blocks.
- `read <addr>`: Read physical address (bypassing MMU).
- `vread <addr>`: Read virtual address (goes through MMU -> Cache).
- `stats`: Show Fragmentation, Cache Hits, and Page Faults.

## 6. Limitations
- Internal fragmentation is not tracked because the allocator splits blocks to the exact requested size, effectively keeping internal fragmentation at zero.