#include "../../include/cache.h"
#include <bits/stdc++.h>
using namespace std;

cachelvl::cachelvl(string n, size_t s, size_t b, int assoc, cachelvl* next)
    : name(n), size(s), blocksize(b), associativity(assoc), nxtlvl(next), hits(0), misses(0), globaltime(0) {
    
    numsets = size / (blocksize * associativity);
    numoffsetbits = log2(blocksize);
    numidxbits = log2(numsets);

    sets.resize(numsets);
    for (int i = 0; i < numsets; i++) {
        sets[i].lines.resize(associativity);
        for (int j = 0; j < associativity; j++) {
            sets[i].lines[j].valid = false;
        }
    }
}

void cachelvl::read(unsigned long long address) {
    globaltime++;

    unsigned long long idx_mask = ((1 << numidxbits) - 1) << numoffsetbits;

    unsigned long long set_idx = (address & idx_mask) >> numoffsetbits;
    unsigned long long tag = address >> (numoffsetbits + numidxbits);

    bool hit = false;
    int emptyslot = -1;
    int lru_idx = 0;
    int min_time = INT_MAX; 

    for (int i = 0; i < associativity; i++) {
        cacheline& line = sets[set_idx].lines[i];

        if (line.valid && line.tag == tag) {
            hit = true;
            line.lastaccesstime = globaltime;
            break;
        }

        if (!line.valid && emptyslot == -1) {
            emptyslot = i;
        }
        if (line.lastaccesstime < min_time) {
            min_time = line.lastaccesstime;
            lru_idx = i;
        }
    }

    if (hit) {
        hits++;
        cout << "[" << name << "] HIT at Address " << hex << address << dec << "\n";
    } else {
        misses++;
        cout << "[" << name << "] MISS at Address " << hex << address << dec << "\n";

        if (nxtlvl) {
            nxtlvl->read(address);
        } else {
            cout << "    -> Fetching from Main Memory...\n";
        }

        int idx = (emptyslot != -1) ? emptyslot : lru_idx;
        
        sets[set_idx].lines[idx].valid = true;
        sets[set_idx].lines[idx].tag = tag;
        sets[set_idx].lines[idx].lastaccesstime = globaltime;
    }
}

void cachelvl::printStats() {
    cout << "--- " << name << " Stats ---\n";
    cout << "Hits: " << hits << "\n";
    cout << "Misses: " << misses << "\n";
    double ratio = (hits + misses) > 0 ? (double)hits / (hits + misses) : 0.0;
    cout << "Hit Ratio: " << ratio * 100 << "%\n";
}