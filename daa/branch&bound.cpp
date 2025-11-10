#include <iostream>
#include <climits> // For INT_MAX

using namespace std;

// --- Set Board Size Here ---
// Using static array, so N must be constant.
#define N 4
// -----------------------------

// Adjacency matrix for the graph (costs)
// 0 means no path (or same city)
// Example for 4 cities:
int adj[N][N] = {
    {0, 10, 15, 20},
    {10, 0, 35, 25},
    {15, 35, 0, 30},
    {20, 25, 30, 0}
};

// --- Global variables to store the best solution ---

// Stores the minimum cost found so far
int min_cost = INT_MAX; 

// visited[i] = true if city 'i' is in the current path
bool visited[N];

// Stores the final, optimal path
int final_path[N + 1]; // +1 to store the return to start

/**
 * The main recursive Backtracking + Bounding function
 *
 * @param curr_city The current city we are at
 * @param level The number of cities visited so far (1, 2, 3...)
 * @param curr_cost The cost of the path so far
 * @param curr_path The path taken so far (e.g., 0 -> 1 -> 3)
 */
void solveTSP(int curr_city, int level, int curr_cost, int curr_path[]) {
    
    // --- Base Case: Visited all cities ---
    if (level == N) {
        // We have visited all N cities. Now, we must
        // check if there is a path back to the start (city 0).
        if (adj[curr_city][0] != 0) {
            
            // Calculate the total cost of this complete tour
            int total_cost = curr_cost + adj[curr_city][0];

            // If this tour is better than our current best, save it
            if (total_cost < min_cost) {
                min_cost = total_cost;
                // Copy the path to final_path
                for (int i = 0; i < N; i++) {
                    final_path[i] = curr_path[i];
                }
                final_path[N] = 0; // Add the return to start
            }
        }
        return; // Backtrack
    }

    // --- Recursive Step: Branching ---
    // Try to go to every *other* unvisited city
    for (int i = 0; i < N; i++) {
        
        // If city 'i' is not visited AND there's a path
        if (!visited[i] && adj[curr_city][i] != 0) {
            
            int new_cost = curr_cost + adj[curr_city][i];

            // --- THE BOUND (PRUNING) STEP ---
            // This is the "Bound" in Branch and Bound.
            // If the cost of this *partial* path is already
            // worse than our best *full* tour, then
            // just skip it. Don't explore this branch.
            if (new_cost >= min_cost) {
                continue; // Prune this path
            }
            
            // --- Make the choice ---
            visited[i] = true;
            curr_path[level] = i; // Add to path

            // --- Recurse ---
            solveTSP(i, level + 1, new_cost, curr_path);

            // --- Backtrack: Undo the choice ---
            // This happens after the recursion returns.
            // We "un-visit" the city to try other paths.
            visited[i] = false;
        }
    }
}

// --- Main Program ---
int main() {
    // We will store the current path in this array
    int curr_path[N + 1];

    // Initialize all cities as not visited
    for (int i = 0; i < N; i++) {
        visited[i] = false;
    }

    // --- Start the tour from city 0 ---
    visited[0] = true;   // Mark start city as visited
    curr_path[0] = 0;    // Add start city to path

    // Start the recursive function.
    // We are at city 0, at level 1 (1 city visited), with 0 cost.
    solveTSP(0, 1, 0, curr_path);

    // --- Print the results ---
    cout << "Optimal Path:" << endl;
    for (int i = 0; i <= N; i++) {
        cout << final_path[i];
        if (i < N) {
            cout << " -> ";
        }
    }
    cout << endl;

    cout << "\nMinimum Tour Cost:" << endl;
    cout << min_cost << endl;

    return 0;
}