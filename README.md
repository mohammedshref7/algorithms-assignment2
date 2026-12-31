# Campus Paths - Assignment 2 (Algorithms)

Prim (minimum spanning tree) and Dijkstra (shortest path) on the campus graph.

## Team
- Mohamed Sharif

## Compiler and versions
- g++ 16.2.0 (MinGW-W64 x86_64-ucrt-posix-seh, WinLibs), C++17
- doctest 2.5.0
- Tested on Windows (PowerShell)

## Build (tested)
```
g++ -std=c++17 -Wall -Wextra main.cpp Algorithms.cpp -o campus.exe
g++ -std=c++17 -Wall -Wextra tests.cpp Algorithms.cpp -o tests.exe
```

## Run (tested, Windows PowerShell)
```
Get-Content testdata\sample.in | .\campus.exe
.\tests.exe
```

## Run (Linux / macOS / Windows Command Prompt)
```
./campus < testdata/sample.in
./tests
```

## Test results
- `campus.exe` output matches `sample.out`, `single.out` and `disconnected.out`
- `tests.exe`: 18 test cases passed, 0 failed

## Files
- `Graph.h` - the given structs (Edge, Graph, MSTResult, PathResult)
- `Algorithms.h` - function signatures
- `Algorithms.cpp` - Prim, Dijkstra and the adjacency list builder
- `main.cpp` - reads the input, calls the two functions, prints the output
- `tests.cpp` - doctest tests + independent exhaustive checker for small graphs
- `doctest.h` - doctest single header (external dependency, MIT license)
- `testdata/` - input/output examples (sample, single building, disconnected)

## Notes
- The graph is stored as adjacency lists (each undirected edge is stored in both directions).
- Both algorithms use `std::priority_queue` with lazy deletion: old entries are skipped when popped.
- If there are several optimal answers, the program prints one of them.