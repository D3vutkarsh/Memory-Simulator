#include "../include/memmgr.h"
#include "../include/Cache.h"
#include "../include/vm.h"
#include <bits/stdc++.h>
using namespace std;

int main() {
    size_t mem_size = 1024;
    size_t pgsize = 64; 
    
    memmgr memsys(mem_size); 
    cachelvl l2("L2", 1024, 32, 4, nullptr);
    cachelvl l1("L1", 256, 32, 2, &l2);
    vm mmu(pgsize, mem_size); 

    cout << "\n== Memory Simulator Commands ==\n";
    cout << "  clear           : clear previous\n";
    cout << "  malloc <size>   : Allocate memory\n";
    cout << "  free <id>       : Free memory\n";
    cout << "  dump            : Visualize memory\n";
    cout << "  vread <addr>    : Read Virtual Address (MMU + Cache Test)\n";
    cout << "  stats           : Show stats\n";
    cout << "  exit            : Quit\n";

    string command;
    while (true) {
        cout << "Enter command: ";
        cin >> command;

        if (command == "exit") break;
        else if (command=="clear"){
            system("cls");
        }

        else if (command == "malloc") {
            size_t size;
            cin >> size;
            memsys.my_malloc(size); 
        }
        else if (command == "free") {
            size_t id;
            cin >> id;
            memsys.my_free(id); 
        }
        else if (command == "dump") {
            memsys.dumpmemory(); 
        }

        else if (command == "vread") {
            long long vAddr;
            cin >>hex >> vAddr >> dec;
            
           
            long long pAddr = mmu.translate(vAddr);
            
            cout << "      (Physical Address: 0x" <<hex << pAddr << dec << ")\n";
            l1.read(pAddr);
        }
        else if (command == "stats") {
            cout << "\n[Allocator Stats]";
            memsys.showstats();
            cout << "\n[MMU Stats]\n";
            mmu.printStats();
            cout << "\n[Cache Stats]\n";
            l1.printStats();
            l2.printStats();
        }
        else {
            cout << "Unknown command.\n";
            cin.clear();
            string temp;
            getline(cin, temp);
        }
    }
    return 0;
}

