#include "../../include/vm.h"
#include<bits/stdc++.h>
using namespace std;

vm::vm(size_t pg_sz, size_t physical_memsize) 
: pgsize(pg_sz), pgfaults(0), pghits(0) {
    
    num_frames = physical_memsize / pgsize;
    free_frames.resize(num_frames, true);
}

long long vm::translate(long long virtualAddr) {
    int pageNo = virtualAddr / pgsize;
    int offset = virtualAddr % pgsize;

    if (pg_table.count(pageNo) && pg_table[pageNo].valid) {
        pghits++;
        int pfn = pg_table[pageNo].framenum;
        cout << "[MMU] Page Hit: page" << pageNo << " -> Frame " << pfn << "\n";
        return (pfn * pgsize) + offset;
    }

    pgfaults++;
    cout << "[MMU] PAGE FAULT: page " << pageNo << " not in memory.\n";

    int allocatedFrame = -1;

    for (size_t i = 0; i < num_frames; i++) {
        if (free_frames[i]) {
            allocatedFrame = i;
            free_frames[i] = false;
            break;
        }
    }

    if (allocatedFrame == -1) {
        int victim = fifoQueue.front();
        fifoQueue.pop_front();

        allocatedFrame = pg_table[victim].framenum;
        pg_table[victim].valid = false; 
        
        cout << "      -> Evicting page " << victim << " from Frame " << allocatedFrame << "\n";
    }

    
    pg_table[pageNo].valid = true;
    pg_table[pageNo].framenum = allocatedFrame;
    fifoQueue.push_back(pageNo);

    cout << "      -> Loaded page " << pageNo << " into Frame " << allocatedFrame << "\n";
    
    return (allocatedFrame * pgsize) + offset;
}

void vm::printStats() {
    cout << "--- Virtual Memory Stats ---\n";
    cout << "Page Hits:   " << pghits << "\n";
    cout << "Page Faults: " << pgfaults << "\n";
}