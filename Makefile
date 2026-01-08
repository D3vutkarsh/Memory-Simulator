CXX = g++
CXXFLAGS = -Iinclude -Wall -std=c++17

# source list 
SRCS = src/main.cpp \
       src/allocator/MemoryManager.cpp \
       src/cache/Cache.cpp \
       src/virtual_memory/VirtualMemory.cpp

# Object files list
OBJS = build/main.o \
       build/allocator/MemoryManager.o \
       build/cache/Cache.o \
       build/virtual_memory/VirtualMemory.o

# Target
memsim.exe: prepare $(OBJS)
	$(CXX) $(CXXFLAGS) -o memsim.exe $(OBJS)
	@echo Build complete. Run memsim.exe to start.

# Compile Rules
build/main.o: src/main.cpp
	$(CXX) $(CXXFLAGS) -c src/main.cpp -o build/main.o

build/allocator/MemoryManager.o: src/allocator/MemoryManager.cpp
	$(CXX) $(CXXFLAGS) -c src/allocator/MemoryManager.cpp -o build/allocator/MemoryManager.o

build/cache/Cache.o: src/cache/Cache.cpp
	$(CXX) $(CXXFLAGS) -c src/cache/Cache.cpp -o build/cache/Cache.o

build/virtual_memory/VirtualMemory.o: src/virtual_memory/VirtualMemory.cpp
	$(CXX) $(CXXFLAGS) -c src/virtual_memory/VirtualMemory.cpp -o build/virtual_memory/VirtualMemory.o

prepare:
	@if not exist build mkdir build
	@if not exist build\allocator mkdir build\allocator
	@if not exist build\cache mkdir build\cache
	@if not exist build\virtual_memory mkdir build\virtual_memory

clean:
	@if exist build rmdir /s /q build
	@if exist memsim.exe del memsim.exe
	@echo Cleaned.