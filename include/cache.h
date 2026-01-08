#ifndef CACHE_H
#define CACHE_H

#include <bits/stdc++.h>
using namespace std;

struct cacheline {
    bool valid;
    unsigned long long tag;
    int lastaccesstime; 
};

struct cacheset {
    vector<cacheline> lines;
};

class cachelvl {
private:
    string name;       
    size_t size;            
    size_t blocksize;       
    int associativity;      
    
    int numsets;
    int numidxbits;
    int numoffsetbits;

    vector<cacheset> sets;
    cachelvl* nxtlvl;  
    
    // stats for the level
    int hits;
    int misses;
    int globaltime; 

public:
    cachelvl(string n, size_t s, size_t b, int assoc, cachelvl* next = nullptr);
    
    void read(unsigned long long address);
    
    void printStats();
};

#endif