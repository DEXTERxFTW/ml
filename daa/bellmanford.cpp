#include <iostream>
#include <climits>   // For INT_MAX (Infinity)

using namespace std;

// A simple structure to represent a weighted edge
struct Edge {
    int src;  // Source vertex
    int dest; // Destination vertex
    int weight; // Weight of the edge
};

/**
 * Implements Bellman-Ford using C-style arrays.
 * V = number of vertices, E = number of edges
 */
void bellmanFord(int V, int E, Edge* edges, int source) {
    
    // 1. Initialize distances array (our DP storage)
    // We must use 'new' to create a dynamic array
    int* dist = new int[V];

    // Set all distances to infinity, except the source
    for (int i = 0; i < V; ++i) {
        dist[i] = INT_MAX;
    }
    dist[source] = 0; // Distance from source to itself is 0

    // 2. The DP "Iterations": Relax all edges V-1 times.
    for (int i = 1; i <= V - 1; ++i) {
        // Loop over every edge
        for (int j = 0; j < E; ++j) {
            int u = edges[j].src;
            int v = edges[j].dest;
            int w = edges[j].weight;

            // Relax the edge:
            // If we found a shorter path to 'u', and 'u' is reachable...
            if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    // 3. Check for negative-weight cycles.
    // Run the relaxation one more time (the V-th time).
    for (int j = 0; j < E; ++j) {
        int u = edges[j].src;
        int v = edges[j].dest;
        int w = edges[j].weight;

        if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
            cout << "Graph contains a negative-weight cycle!" << endl;
            delete[] dist; // Clean up memory before returning
            return;
        }
    }

    // 4. Print the final shortest distances
    cout << "Shortest distances from source vertex " << source << ":" << endl;
    for (int i = 0; i < V; ++i) {
        if (dist[i] == INT_MAX) {
            cout << "Vertex " << i << ": " << "Infinity" << endl;
        } else {
            cout << "Vertex " << i << ": " << dist[i] << endl;
        }
    }

    // 5. Clean up the dynamic memory
    delete[] dist;
}

// --- Main Function & Time Complexity Verification ---

int main() {
    int V = 5; // Number of vertices
    int E = 8; // Number of edges
    int source = 0;

    // Create a dynamic C-style array for the edge list
    Edge* edges = new Edge[E];

    // Manually add all edges to the array
    edges[0].src = 0; edges[0].dest = 1; edges[0].weight = -1;
    
    // Corrected line 85:
    edges[1].src = 0; edges[1].dest = 2; edges[1].weight = 4;
    
    // Corrected line 86:
    edges[2].src = 1; edges[2].dest = 2; edges[2].weight = 3;
    
    // Corrected line 87:
    edges[3].src = 1; edges[3].dest = 3; edges[3].weight = 2;
    
    // Corrected line 88:
    edges[4].src = 1; edges[4].dest = 4; edges[4].weight = 2;
    
    // Corrected line 89:
    edges[5].src = 3; edges[5].dest = 2; edges[5].weight = 5;
    
    // Corrected line 90:
    edges[6].src = 3; edges[6].dest = 1; edges[6].weight = 1;
    
    // Corrected line 91:
    edges[7].src = 4; edges[7].dest = 3; edges[7].weight = -3;

    // Run the algorithm
    bellmanFord(V, E, edges, source);

    // Clean up the edge list memory
    delete[] edges;

    cout << "\n=============================================" << endl;
    cout << "Time Complexity Verification:" << endl;
    cout << "V = Number of Vertices (" << V << ")" << endl;
    cout << "E = Number of Edges (" << E << ")" << endl;
    cout << "1. The outer loop runs (V - 1) times. This is O(V)." << endl;
    cout << "2. The inner loop (relaxation) runs E times (checks every edge). This is O(E)." << endl;
    cout << "3. The check for negative cycles is one more pass, also O(E)." << endl;
    cout << "\nTotal Time = O(V * E) + O(E) = **O(V * E)**" << endl;
    cout << "=============================================" << endl;

    return 0;
}