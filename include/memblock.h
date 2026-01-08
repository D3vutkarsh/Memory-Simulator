#ifndef MEMORY_BLOCK_H
#define MEMORY_BLOCK_H

#include <bits/stdc++.h>
using namespace std; 

struct memblock {
    size_t id;          
    size_t startaddress;   
    size_t size;        
    bool isfree;        
    memblock* next;  

    memblock(size_t i, size_t addr, size_t s, bool free = true)
        : id(i), startaddress(addr), size(s), isfree(free), next(nullptr) {}
};

#endif