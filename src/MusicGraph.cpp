#include "MusicGraph.h"

// =============================================================================
// PRIVATE HELPER METHODS
// =============================================================================

int MusicGraph::getSongIndex(const string& id) const {
    for (size_t i = 0; i < songsList.size(); ++i) {
        if (songsList[i].id == id) return i;
    }
    return -1;
}

bool MusicGraph::isVisited(const string& id, const vector<string>& visitedList) const {
    for (const string& visitedId : visitedList)
        if (visitedId == id) return true;
    return false;
}


// =============================================================================
// PUBLIC METHODS
// =============================================================================

void MusicGraph::addSong(const string& id, const string& title, const string& artist, const string& genre) {
    // TODO: Add a new song to the system and add its ID as a vertex in the graph
    if (getSongIndex(id) != -1) return;

    SongEntry newSong;
    newSong.id = id;
    
    newSong.data.id = id;
    newSong.data.title = title;
    newSong.data.artist = artist;
    newSong.data.genre = genre;

    songsList.push_back(newSong);
    addVertex(id); 
}

void MusicGraph::printSongInfo(const string& id) const {
    // TODO: Print the song information in the required format
    int idx = getSongIndex(id);
    if (idx != -1) {
        const Song& song = songsList[idx].data;
        cout << "[" << id << "] " << song.title << " - " << song.artist << "\n";
    } else {
        cout << "Song not found!\n";
    }
}

// =============================================================================
// REQUIREMENT 1: Recommend related songs (BFS)
// =============================================================================
void MusicGraph::recommendRelatedSongs(const string& startId) const {
    if (!hasVertex(startId)) return;

    cout << "\n[1] SUGGEST RELATED SONGS FOR: ";
    printSongInfo(startId);
    cout << "-------------------------------------------------\n";

    vector<string> visited;
    vector<string> queue;
    size_t head = 0;

    visited.push_back(startId);
    queue.push_back(startId);

    while (head < queue.size()) {
        string current = queue[head++];
        if (current != startId) {
            cout << "-> ";
            printSongInfo(current);
        }

        for (const Graph<string>::Edge& edge : getNeighbors(current)) {
            if (!isVisited(edge.target, visited)) {
                visited.push_back(edge.target);
                queue.push_back(edge.target);
            }
        }
    }
}

// =============================================================================
// REQUIREMENT 2: Create playlist by clusters (Connected Components using BFS)
// =============================================================================
void MusicGraph::generatePlaylistsByClusters() const {

    // TODO: Find connected components and print each cluster as a playlist
    cout << "\n[2] CREATE PLAYLIST BY CLUSTERS (CONNECTED COMPONENTS)\n";
    cout << "-------------------------------------------------\n";

    vector<string> vertices = getVertices();
    vector<string> globalVisited;
    int playlistCount = 1;

    for (const string& songId : vertices) {
        if (!isVisited(songId, globalVisited)) {
            cout << "=== Playlist " << playlistCount++ << " ===\n";

            vector<string> queue;
            size_t head = 0;

            globalVisited.push_back(songId);
            queue.push_back(songId);

            while (head < queue.size()) {
                string current = queue[head++];

                cout << "  * ";
                printSongInfo(current);

                for (const Graph<string>::Edge& edge : getNeighbors(current)) {
                    if (!isVisited(edge.target, globalVisited)) {
                        globalVisited.push_back(edge.target);
                        queue.push_back(edge.target);
                    }
                }

                for (const string& other : vertices) {
                    for (const Graph<string>::Edge& edge : getNeighbors(other)) {
                        if (edge.target == current && !isVisited(other, globalVisited)) {
                            globalVisited.push_back(other);
                            queue.push_back(other);
                        }
                    }
                }
            }
        }
    }
}

// =============================================================================
// REQUIREMENT 3: Smooth song transition (Dijkstra's Algorithm)
// =============================================================================
void MusicGraph::findSmoothTransition(const string& startId, const string& endId) const {
    int n = adjList.size();
    int startIdx = getVertexIndex(startId);
    int endIdx = getVertexIndex(endId);

    cout << "\n[3] SMOOTHEST TRANSITION (DIJKSTRA)\n";

     cout << "From: ";
    if (startIdx != -1) {
        printSongInfo(startId);
    } else {
        cout << "\n"; 
    }

    cout << "To: ";
    if (endIdx != -1) {
        printSongInfo(endId);
    } else {
        cout << "\n"; 
    }

    cout << "-------------------------------------------------\n";

    if (startIdx == -1 || endIdx == -1) {
        cout << "Error: Song not found!\n";
        return;
    }


    const double INF = 9999999.0;
    vector<double> dist(n, INF);
    vector<int> prev(n, -1);
    vector<bool> visited(n, false);

    dist[startIdx] = 0.0;

    for (int i = 0; i < n; i++) {
        int u = -1;
        double best = INF;
        for (int j = 0; j < n; j++)
            if (!visited[j] && dist[j] < best) { u = j; best = dist[j]; }

        if (u == -1) break;
        visited[u] = true;

        for (const Graph<string>::Edge& edge : getNeighbors(getVertices()[u])) {
            int v = getVertexIndex(edge.target);
            if (v != -1 && !visited[v] && dist[u] + edge.weight < dist[v]) {
                dist[v] = dist[u] + edge.weight;
                prev[v] = u;
            }
        }
    }

    if (dist[endIdx] == INF) { cout << "No transition path between these two songs.\n"; return; }

    cout << "-> Total Deviation (Cost): " << dist[endIdx] << "\n-> Playback Order:\n";
    vector<string> path;
    for (int v = endIdx; v != -1; v = prev[v]) path.push_back(getVertices()[v]);
    reverseVector(path);
    for (size_t i = 0; i < path.size(); ++i) { cout << "   " << i+1 << ". "; printSongInfo(path[i]); }
}


// =============================================================================
// REQUIREMENT 4: Find the network hub song (In-degree Calculation)
// =============================================================================
void MusicGraph::findMostPopularSong() const {

    if (adjList.empty()) {
        return; 
    }

    cout << "\n[4] FIND NETWORK HUB SONG (IN-DEGREE)\n";
    cout << "-------------------------------------------------\n";

    int n = adjList.size();
    vector<int> inDegree(n,0);
    for (const string& id : getVertices())
        for (const Graph<string>::Edge& e : getNeighbors(id))
            inDegree[getVertexIndex(e.target)]++;

    int maxIdx = 0;
    for (size_t i = 1; i < inDegree.size(); ++i) {
        if (inDegree[i] > inDegree[maxIdx]) maxIdx = i;
    }
    
    cout << "-> Network Hub Song:\n";
    cout << "   ";
    printSongInfo(getVertices()[maxIdx]);
    cout << "   (In-degree: " << inDegree[maxIdx] << ")\n";
}

// =============================================================================
// REQUIREMENT 5: Detect music loop (DFS Cycle Detection)
// =============================================================================

// DFS helper for detecting loops
bool MusicGraph::dfsCycleHelper(int idx, vector<bool>& visited, vector<bool>& recursionStack, 
                                vector<int>& parent, int& cycleStart, int& cycleEnd) const {
    visited[idx] = true;
    recursionStack[idx] = true;

    for (const auto& edge : getNeighbors(getVertices()[idx])) {
        int neighborIdx = getVertexIndex(edge.target);
        if (neighborIdx == -1) continue;

        if (!visited[neighborIdx]) {
            parent[neighborIdx] = idx;
            if (dfsCycleHelper(neighborIdx, visited, recursionStack, parent, cycleStart, cycleEnd)) 
                return true;
        } else if (recursionStack[neighborIdx]) {
            cycleStart = neighborIdx; 
            cycleEnd = idx;           
            return true;
        }
    }

    recursionStack[idx] = false;
    return false;
}
void MusicGraph::detectMusicLoop() const {
    // TODO: Initialize required arrays and start DFS to detect a music loop
    cout << "\n[5] DETECT MUSIC LOOP (DFS CYCLE DETECTION)\n";
    cout << "-------------------------------------------------\n";

    int n = adjList.size();
    vector<bool> visited(n, false);
    vector<bool> recursionStack(n, false);
    vector<int> parent(n, -1);
    int cycleStart = -1, cycleEnd = -1;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            if (dfsCycleHelper(i, visited, recursionStack, parent, cycleStart, cycleEnd)) {
                cout << "-> Music loop detected!\n-> Loop:\n";

                vector<string> loop;
                vector<string> allVertices = getVertices();
                
                int curr = cycleEnd;
                while (curr != cycleStart && curr != -1) {
                    loop.push_back(allVertices[curr]);
                    curr = parent[curr];
                }
                loop.push_back(allVertices[cycleStart]); 
                
                reverseVector(loop);
                
                loop.push_back(allVertices[cycleStart]);

                for (const string& id : loop) {
                    cout << "   ";
                    printSongInfo(id);
                }
                return;
            }
        }
    }
    cout << "No music loop detected.\n";
}