# BotKify – Music Recommendation System Using Graphs

## Project Overview

**BotKify** is a simulated music recommendation system implemented in **C++**.  
The project demonstrates how **graph-based data structures** and classical graph algorithms can be applied to model relationships between songs and support intelligent music recommendation features.

The system represents each song as a **vertex** and each transition or similarity relationship as a **weighted edge**. By organizing music data as a graph, BotKify can recommend related songs, generate playlist clusters, find smooth transitions between tracks, identify hub songs, and detect cyclic playback patterns.

This project was developed as part of a Data Structures and Algorithms assignment to strengthen practical understanding of graph representation, traversal algorithms, shortest-path computation, and modular C++ programming.

---

## Key Features

### Music Library Management
- Add songs to the music graph
- Store song metadata including ID, title, artist, and genre
- Add weighted relationships between songs
- Support both directed and bidirectional song connections

### Recommendation and Playlist Generation
- Recommend related songs from a selected starting song
- Group connected songs into playlist clusters
- Handle isolated songs as independent playlists

### Graph-Based Analysis
- Find the smoothest transition path between two songs
- Identify the most popular network hub song
- Detect music loops caused by cycles in the graph

---

## Data Structures and Algorithms

The project integrates several graph algorithms to support recommendation and playlist analysis.

| Component | Technique |
|----------|-----------|
| Music Network Representation | Weighted Directed Graph |
| Graph Storage | Adjacency List |
| Related Song Recommendation | Breadth-First Search |
| Playlist Clustering | Connected Components |
| Smooth Song Transition | Dijkstra's Algorithm |
| Hub Song Detection | In-degree Counting |
| Music Loop Detection | Depth-First Search |

These techniques allow the system to model music relationships in a structured way while keeping the implementation modular and extensible.

---

## Music Graph Data Structure

The music library is represented as a **weighted directed graph**.

```text
        1.5
   S01 ─────► S02
    ▲         │
    │         │ 3.0
    │         ▼
   S05 ◄──── S04 ◄────► S03
        1.0        2.0

   S06 is an isolated song.
```

Each vertex represents a song:

```cpp
struct Song {
    string id;
    string title;
    string artist;
    string genre;
};
```

Each edge represents a music transition or similarity relationship:

```cpp
struct Edge {
    T target;
    double weight;
};
```

The graph is stored using an adjacency list:

```cpp
vector<AdjacencyNode> adjList;
```

This design supports:

- efficient traversal of neighboring songs
- weighted transition analysis
- flexible directed and bidirectional relationships
- isolated vertices for independent songs

---

## Recommendation Flow

```text
Start Song
   ↓
Check Existing Vertex
   ↓
Run Breadth-First Search
   ↓
Visit Connected Songs
   ↓
Print Related Song Recommendations
```

The recommendation feature uses **BFS** to explore songs reachable from the starting track. Songs are recommended in traversal order, which reflects their graph distance from the starting song.

---

## Playlist Clustering Flow

```text
Traverse All Songs
   ↓
Find Unvisited Song
   ↓
Run BFS for Connected Component
   ↓
Create Playlist Cluster
   ↓
Repeat Until All Songs Are Processed
```

For playlist clustering, the graph is treated as **undirected**.  
This means songs connected by either outgoing or incoming edges are grouped into the same playlist cluster.

---

## Smooth Transition Flow

```text
Start Song + Target Song
   ↓
Initialize Distance Array
   ↓
Run Dijkstra's Algorithm
   ↓
Trace Previous Vertices
   ↓
Print Smoothest Playback Order
```

Dijkstra's algorithm is used to find the path with the minimum total transition cost between two songs.

Example result:

```text
S01 → S05 → S04 → S03
Total Deviation Cost: 5.5
```

---

## Example Usage

Example graph operations:

```cpp
MusicGraph botkify;

botkify.addSong("S01", "Chung Ta Cua Tuong Lai", "Son Tung M-TP", "Pop");
botkify.addSong("S02", "Muon Roi Ma Sao Con", "Son Tung M-TP", "Pop");

botkify.addEdge("S01", "S02", 1.5, true);

botkify.recommendRelatedSongs("S01");
botkify.findSmoothTransition("S01", "S02");
botkify.detectMusicLoop();
```

Example output:

```text
[1] SUGGEST RELATED SONGS FOR: [S01] Chung Ta Cua Tuong Lai - Son Tung M-TP
-------------------------------------------------
-> [S02] Muon Roi Ma Sao Con - Son Tung M-TP
```

---

## Project Structure

```text
Botkify-MusicGraph
│
├── src
│   ├── main.h
│   ├── main.cpp
│   ├── MusicGraph.h
│   └── MusicGraph.cpp
│
├── tests
│   ├── doctest.h
│   └── tests.cpp
│
├── docs
│   ├── _252_CO2003__Assigment_3_EN.pdf
│   └── _252_CO2003__Assigment_3_VI.pdf
│
├── main.cpp
├── Makefile
├── .gitignore
└── README.md
```

Notes:

- `main.cpp` in the root directory is used as the **doctest test runner**.
- `src/main.cpp` provides a sample demonstration program.
- `src/MusicGraph.h` and `src/MusicGraph.cpp` contain the main assignment implementation.

---

## How to Compile and Run

### Linux / macOS / WSL

#### Build and run unit tests

```bash
g++ -std=c++17 -Wall -Wextra -I. -Isrc main.cpp src/MusicGraph.cpp tests/*.cpp -o main
./main
```

#### Build and run the demo program

```bash
g++ -std=c++17 -Wall -Wextra -I. -Isrc src/main.cpp src/MusicGraph.cpp -o demo
./demo
```

#### Build with AddressSanitizer

```bash
g++ -std=c++17 -fsanitize=address -fno-omit-frame-pointer -g -O0 -Wall -Wextra -I. -Isrc main.cpp src/MusicGraph.cpp tests/*.cpp -o main
./main
```

### Windows PowerShell

#### Build and run unit tests

```powershell
g++ -std=c++17 -Wall -Wextra -I. -Isrc main.cpp src/MusicGraph.cpp tests/*.cpp -o main.exe
.\main.exe
```

#### Build and run the demo program

```powershell
g++ -std=c++17 -Wall -Wextra -I. -Isrc src/main.cpp src/MusicGraph.cpp -o demo.exe
.\demo.exe
```

On Windows, use `.\main.exe` instead of `./main`.

### Using Makefile

If `make` is available:

```bash
make test
./main
```

Run the demo:

```bash
make demo
./demo
```

Clean generated files:

```bash
make clean
```

---

## Algorithm Complexity

Let:

- `V` be the number of songs
- `E` be the number of graph edges
- `deg(v)` be the number of neighbors of a vertex

| Operation | Technique | Time Complexity |
|----------|-----------|----------------|
| addSong | Vertex insertion with duplicate check | O(V) |
| addEdge | Weighted edge insertion | O(V) |
| recommendRelatedSongs | BFS traversal | O(V + E) conceptually |
| generatePlaylistsByClusters | Connected components | O(V + E) conceptually |
| findSmoothTransition | Dijkstra with linear minimum search | O(V² + E) |
| findMostPopularSong | In-degree counting | O(V + E) |
| detectMusicLoop | DFS cycle detection | O(V + E) |

The implementation uses vectors and linear lookup helpers, so some operations may include additional linear-search overhead in practice.

---

## Implemented Classes

### `Graph<T>`

A generic graph template implemented with an adjacency list.

Main responsibilities:

- add vertices
- add weighted edges
- return neighbors of a vertex
- check whether a vertex exists

### `MusicGraph`

A music-specific graph class that inherits from `Graph<string>`.

Main responsibilities:

- manage song metadata
- recommend related songs using BFS
- generate playlist clusters
- find smooth transitions using Dijkstra's algorithm
- detect hub songs using in-degree counting
- detect music loops using DFS

---

## Testing

This repository includes unit tests using **doctest**.

Run all tests:

```bash
./main
```

Run a specific test case:

```bash
./main --test-case="test_001"
```

On Windows PowerShell:

```powershell
.\main.exe --test-case="test_001"
```

---

## Submission Notes

For the assignment submission, only the following files are required:

```text
MusicGraph.h
MusicGraph.cpp
```

Important constraints:

- `MusicGraph.h` should only include:

```cpp
#include "main.h"
```

- `MusicGraph.cpp` should only include:

```cpp
#include "MusicGraph.h"
```

- Do not modify `main.h` for the official submission environment.

---

## Repository Hygiene

The repository should not include generated executables or local development containers.

Ignored files include:

```text
main
main.exe
demo
demo.exe
*.o
*.out
build/
.devcontainer/
```

This keeps the GitHub repository clean and source-focused.

---

## Learning Outcomes

This project demonstrates:

- Practical implementation of **graph data structures**
- Use of **adjacency lists** for weighted graph representation
- Application of **BFS** for recommendation
- Application of **connected components** for playlist clustering
- Application of **Dijkstra's algorithm** for shortest-path transition
- Application of **DFS** for cycle detection
- Modular **C++ programming** and test-driven development

---

## Author

**Le Hien Vinh**  
Ho Chi Minh City University of Technology
