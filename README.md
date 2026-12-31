# Campus Paths - Assignment 2 (Algorithms)

Prim (minimum spanning tree) and Dijkstra (shortest path) on an undirected, weighted campus graph.

## Team
- Mohamed Sharif

## Compiler and versions
Verified on Windows (PowerShell):
- g++ 16.2.0 (MinGW-W64 x86_64-ucrt-posix-seh, WinLibs), C++17
- doctest 2.5.0 (included as `doctest.h`; no separate installation required)

The Linux and macOS commands below are provided for convenience; they are not claimed as tested on those systems.

## Prerequisites
A C++17 compiler:
- **Windows:** g++ from MinGW-w64 / WinLibs; add the compiler's `bin` directory to `PATH`.
- **macOS:** Xcode Command Line Tools (`xcode-select --install`).
- **Linux (Debian/Ubuntu):** g++ (`sudo apt install g++`).

Check the compiler with `g++ --version`.

## Step 1 - Open a terminal in the project directory

Open the terminal in the directory containing `main.cpp`, `Algorithms.cpp`, and `testdata/`.

## Step 2 - Build

Windows (PowerShell or Command Prompt):

```powershell
g++ -std=c++17 -Wall -Wextra main.cpp Algorithms.cpp -o campus.exe
g++ -std=c++17 -Wall -Wextra tests.cpp Algorithms.cpp -o tests.exe
```

Linux / macOS:

```sh
g++ -std=c++17 -Wall -Wextra main.cpp Algorithms.cpp -o campus
g++ -std=c++17 -Wall -Wextra tests.cpp Algorithms.cpp -o tests
```

The program and the tests must be built separately. Do not compile `main.cpp` together with `tests.cpp`, since both provide a `main` function.

## Step 3 - Run the program

Windows PowerShell:

```powershell
Get-Content testdata\sample.in | .\campus.exe
```

Windows Command Prompt:

```bat
campus.exe < testdata\sample.in
```

Linux / macOS:

```sh
./campus < testdata/sample.in
```

Expected output for `sample.in`:

```text
MST
5 3
C D 1
A B 2
B C 2
DIJKSTRA
4 2
A C D
```

For the other examples, replace `sample.in` with `single.in` or `disconnected.in`.

## Step 4 - Compare output with the expected file (optional)

Windows PowerShell (no output means the lines match):

```powershell
Compare-Object (Get-Content testdata\sample.in | .\campus.exe) (Get-Content testdata\sample.out)
```

Windows Command Prompt:

```bat
campus.exe < testdata\sample.in > my.out
fc my.out testdata\sample.out
```

Linux / macOS (no output means the files match):

```sh
./campus < testdata/sample.in | diff - testdata/sample.out
```

## Step 5 - Run unit tests

Windows PowerShell:

```powershell
.\tests.exe
```

Windows Command Prompt:

```bat
tests.exe
```

Linux / macOS:

```sh
./tests
```

Expected result: `[doctest] Status: SUCCESS!`

## Test results
Verified on Windows with g++ 16.2.0 and doctest 2.5.0:
- Program output matched `sample.out`, `single.out`, and `disconnected.out`.
- 18 test cases passed; 0 failed.
- 6,777 assertions passed; 0 failed.

Passing tests support the implementation but do not replace the correctness arguments in the individual report.

## Files
- `Graph.h` - required structs: Edge, Graph, MSTResult, PathResult
- `Algorithms.h` - function declarations
- `Algorithms.cpp` - Prim, Dijkstra, and adjacency-list helper
- `main.cpp` - input parsing and formatted output
- `tests.cpp` - doctest tests and independent exhaustive shortest-path checker for small graphs
- `doctest.h` - doctest single-header dependency (MIT license)
- `testdata/` - sample, single-vertex, and disconnected input/output pairs

## Implementation notes
- The graph uses adjacency lists; each undirected edge is represented in both directions.
- Both algorithms use `std::priority_queue` and skip stale entries when popped.
- When several optimal solutions exist, any valid optimal solution may be returned.
