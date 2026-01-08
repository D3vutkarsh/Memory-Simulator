#ifndef VIRTUAL_MEMORY_H
#define VIRTUAL_MEMORY_H

#include <bits/stdc++.h>
using namespace std;

struct pg_table_entry {
    int framenum;
    bool valid;
};

class vm {
private:
    size_t pgsize;
    size_t num_frames;
    
    map<int, pg_table_entry> pg_table;

    deque<int> fifoQueue; 
    
    vector<bool> free_frames;

    // stats for the page
    int pgfaults;
    int pghits;

public:
    vm(size_t pg_sz, size_t physical_memsize);

    // virtual address -> physical address
    long long translate(long long virtualAddr);

    void printStats();
};

#endif