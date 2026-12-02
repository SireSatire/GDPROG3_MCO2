GDDASGO, Term 1 AY 2026-2027

Group Members

|      Name               |     Section   |
|-------------------------|---------------|
| Louis Aquile C. Relleve |      S20A     |
| Marcus Aurelius Fajardo |      S20A     |

Description

The C++ program below creates a randomized Slay the Spire map as a directed graph consisting of 8 floors and 12 columns, and finds four paths from the first floor to the eighth floor using DFS and BFS:

1. Path with most Treasure nodes.
2. Path with most Mystery nodes.
3. Path with fewest Enemy nodes (safest).
4. Path with most Enemy nodes (deadliest).

Node types at each position are printed, as well as the adjacency list and the adjacency matrix. The DFS/BFS execution time for finding each of the four paths is also included.

The extra credit part (edge weights and the shortest path) is left undone.

Files

|     File | Contents |
|----------|----------|
| `MCO2.cpp` | `main()`, builds the map and runs everything |
| `Map.h` / `Map.cpp` | Map generation, adjacency list and matrix, printing, DFS and BFS |
| `Node.h` / `Node.cpp` | The `Node` class (ID and type of a node) |
| `MCO2.h` | Project header |
| `CMakeLists.txt` | CMake build file |

The size of the map is the size of `grid` in `Map.h`. The other settings (nodes per floor, maximum edge span) are constants at the top of the generator section in `Map.cpp`.

How to Run

With g++ (needs C++14 or newer), in the project folder:


g++ -std=c++17 MCO2.cpp Map.cpp Node.cpp -o mco2
./mco2


On Windows PowerShell the second line is `.\mco2.exe`.

In Visual Studio, open the folder as a CMake project, build it (Ctrl+Shift+B), then run `MCO2.exe` (Ctrl+F5).

The program does not ask for any input. The map is random and is different on every run.

Expected Output

1. Map: node IDs according to their location (`x` – there is no node).
2. Node type according to their location: tables of size floors x columns (E – enemy, ? – mystery, T – treasure, R – rest, $ – merchant, . – no node). Floor 1 is the bottom one.
3. Adjacency list: list of the node and then the nodes connected to it.
4. Adjacency matrix: rows – from, columns – to, 1 if there is an edge.
5. Routes: for every one of the four tasks, the route obtained through DFS and BFS, number of nodes in this route and the agreement on the route.
6. Runtime table: the average runtime in milliseconds (on 100 tests) of DFS and BFS for every route and number of completed routes explored.

In the routes positions are indicated as `FxCy` (floor x, column y). The number of nodes includes both the first and last nodes. In case there is more than one route with the same number of nodes, the route with lower node IDs is chosen and therefore DFS and BFS give the same route.
Member Contributions

|           Member        |          Contribution           |
|-------------------------|---------------------------------|
| Louis Aquile C. Relleve | DFS and BFS search algorithms. Also helped on all the other files. |
| Marcus Aurelius Fajardo | Map generation algorithm. Created Node.h. Also helped on all the other files.|
