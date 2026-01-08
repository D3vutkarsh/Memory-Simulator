#include "../../include/memmgr.h"
#include <iostream>
using namespace std;

memmgr::memmgr(size_t size) 
    : total_memsize(size), strategy(alloc_strat::FIRST_FIT), nxtblockid(1),total_allocs(0), fail_allocs(0) {
    
    head = new memblock(0, 0, size, true); 
}

memmgr::~memmgr() {
    memblock* curr = head;
    while (curr) {
        memblock* next = curr->next;
        delete curr;
        curr = next;
    }
}

void memmgr::set_strategy(alloc_strat s) {
    strategy = s;
}

memblock* memmgr::my_malloc(size_t size) {
    total_allocs++;

    memblock* curr = head;
    memblock* target = nullptr;

    if (strategy == alloc_strat::FIRST_FIT) {
        while (curr) {
            if (curr->isfree && curr->size >= size) {
                target = curr;
                break; 
            }
            curr = curr->next;
        }
    }
    else if (strategy == alloc_strat::BEST_FIT) {
        size_t smallestdiff = (size_t)-1;
        
        while (curr) {
            if (curr->isfree && curr->size >= size) {
                size_t diff = curr->size - size;
                if (diff < smallestdiff) {
                    smallestdiff = diff;
                    target = curr;
                }
            }
            curr = curr->next;
        }
    }
    else if (strategy == alloc_strat::WORST_FIT) {
        size_t largestdiff = 0;

        while (curr) {
            if (curr->isfree && curr->size >= size) {
                size_t diff = curr->size - size;
                if (target == nullptr || diff > largestdiff) {
                    largestdiff = diff;
                    target = curr;
                }
            }
            curr = curr->next;
        }
    }

    if (!target) {
        fail_allocs++;
        cout << "Error: Not enough memory to allocate " << size << " units.\n";
        return nullptr;
    }
    if (target->size > size) {
        size_t rem_size = target->size - size;
        size_t new_address = target->startaddress + size;

        memblock* new_free_block = new memblock(0, new_address, rem_size, true);

        new_free_block->next = target->next;
        target->next = new_free_block;
    }

    target->id = nxtblockid++; 
    target->size = size; 
    target->isfree = false;     

    cout << "Allocated block id " << target->id << " at address " << target->startaddress << "\n";
    return target;
}

void memmgr::dumpmemory() {
    cout << "\n--- Memory Dump ---\n";
    memblock* curr = head;
    while (curr) {
        cout << "[" << curr->startaddress << " - " 
                  << (curr->startaddress + curr->size - 1) << "] " 
                  << (curr->isfree ? "FREE" : "USED")
                  << " (ID: " << curr->id << ", Size: " << curr->size << ")\n";
        curr = curr->next;
    }
    cout << "-------------------\n";
}

void memmgr::coalesce() {
    memblock* curr = head;

    while (curr && curr->next) {
        if (curr->isfree && curr->next->isfree) {
            memblock* temp = curr->next;
            
            curr->size += temp->size;
            curr->next = temp->next;
            
            delete temp;
        } 
        else {
            curr = curr->next;
        }
    }
}

void memmgr::my_free(size_t blockid) {
    memblock* curr = head;
    bool found = false;

    while (curr) {
        if (!curr->isfree && curr->id == blockid) {
            curr->isfree = true;
            found = true;
            cout << "Block " << blockid << " freed.\n";
            break;
        }
        curr = curr->next;
    }

    if (!found) {
        cout << "Error: Invalid Free Request (ID " << blockid << " not found or already free).\n";
        return;
    }

    coalesce();
}

void memmgr::showstats() {
    size_t total_used = 0;
    size_t total_free = 0;
    size_t largest_freeblock = 0;
    size_t free_blockcnt = 0;

    memblock* curr = head;
    while (curr) {
        if (curr->isfree) {
            total_free += curr->size;
            free_blockcnt++;
            if (curr->size > largest_freeblock) {
                largest_freeblock = curr->size;
            }
        } else {
            total_used += curr->size;
        }
        curr = curr->next;
    }

    cout << "\n--- Memory Statistics ---\n";
    cout << "Total Memory: " << total_memsize << "\n";
    cout << "Used Memory:  " << total_used << "\n";
    cout << "Free Memory:  " << total_free << "\n";
    cout << "Free Blocks:  " << free_blockcnt << "\n";
    
    double fragmentation = 0.0;
    if (total_free > 0) {
        fragmentation = 1.0 - ((double)largest_freeblock / total_free);
    }
    cout << "External Fragmentation: " << (fragmentation * 100) << "%\n";
    
    cout << "Total Allocation Requests: " << total_allocs << "\n";
    cout << "Failed Requests: " << fail_allocs << "\n";

    if (total_allocs > 0) {
        double successRate = 100.0 * (double)(total_allocs - fail_allocs) / total_allocs;
        cout << "Success Rate: " << successRate << "%\n";
    }

    cout << "-------------------------\n";


}