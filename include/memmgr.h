#ifndef MEMORY_MANAGER_H
#define MEMORY_MANAGER_H

#include "memblock.h"
#include <bits/stdc++.h>
using namespace std;
enum class alloc_strat {
    FIRST_FIT,
    BEST_FIT,
    WORST_FIT
};

class memmgr {
private:
    int total_allocs;
    int fail_allocs;

    size_t total_memsize;
    memblock* head;          
    alloc_strat strategy;
    size_t nxtblockid;         

    void coalesce();

public:
    memmgr(size_t size);
    
    ~memmgr();

    void set_strategy(alloc_strat s);

    memblock* my_malloc(size_t size);

    void my_free(size_t blockid);

    void dumpmemory();
    void showstats();
};

#endif